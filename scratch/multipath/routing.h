#pragma once

#include "experiment.h"
#include "ns3/internet-module.h"
#include <algorithm>
#include <climits>
#include <queue>

namespace multipath
{
using namespace ns3;

struct Edge
{
    int node, path, hop;
};
using Graph = std::vector<std::vector<Edge>>;

// Reverse Dijkstra. Distances to D retain all equal-cost first hops at S.
inline std::vector<int> Shortest(const Graph& graph, bool failed)
{
    using Item = std::pair<int,int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> queue;
    std::vector<int> distance(graph.size(), INT_MAX);
    distance.back() = 0;
    queue.push({0, int(graph.size())-1});
    while (!queue.empty())
    {
        auto [cost,u] = queue.top();
        queue.pop();
        if (cost != distance[u]) continue;
        for (auto edge : graph[u])
        {
            if (failed && edge.path == 0 && edge.hop == 1) continue;
            if (cost + 1 < distance[edge.node])
            {
                distance[edge.node] = cost + 1;
                queue.push({cost+1,edge.node});
            }
        }
    }
    std::vector<int> paths;
    for (auto edge : graph.front())
        if (distance[edge.node] < INT_MAX && distance[edge.node]+1 == distance.front())
            paths.push_back(edge.path);
    NS_ABORT_MSG_IF(paths.empty(), "No route to D");
    std::sort(paths.begin(), paths.end());
    return paths;
}

// SplitMix64 finalizer, applied to fixed-width fields in network tuple order.
inline uint64_t Mix(uint64_t x)
{
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct Flow
{
    int path = -1;
    uint64_t bytes = 0, gap = 0;
};

class SourceRouting : public Ipv4StaticRouting
{
  public:
    Ipv4Address src, dst;
    std::vector<Ptr<Ipv4Route>> routes;
    std::vector<Flow> before, after;
    bool notified = false;

    double HashFraction(uint32_t seed, int i) const
    {
        uint64_t hash = Mix(seed ^ (uint64_t(src.Get()) << 32) ^ dst.Get());
        hash = Mix(hash ^ (uint64_t(SOURCE_PORT+i) << 24) ^ (uint64_t(FIRST_PORT+i) << 8) ^ 17);
        return (hash >> 11) * 0x1.0p-53;
    }

    void Configure(const Experiment& c, const Graph& graph, bool failed)
    {
        notified = failed;
        auto eligible = Shortest(graph, failed);
        auto& table = failed ? after : before;
        table.resize(c.flows);
        double total = 0;
        std::vector<double> cumulative;
        for (int p : eligible)
        {
            // All three links in a branch have this same rate.
            total += c.algorithm == "WCMP" ? c.capacity[p] : 1;
            cumulative.push_back(total);
        }
        for (int i = 0; i < c.flows; ++i)
        {
            size_t index = 0;
            if (c.algorithm != "Dijkstra")
            {
                double u = HashFraction(c.seed, i);
                while (index+1 < eligible.size() && u >= cumulative[index]/total)
                    ++index;
            }
            table[i].path = eligible[index];
        }
    }

    Ptr<Ipv4Route> RouteOutput(Ptr<Packet> packet, const Ipv4Header& ip,
                               Ptr<NetDevice> device, Socket::SocketErrno& error) override
    {
        if (!packet || ip.GetProtocol() != 17 || ip.GetDestination() != dst)
            return Ipv4StaticRouting::RouteOutput(packet,ip,device,error);
        UdpHeader udp;
        packet->PeekHeader(udp);
        int i = udp.GetDestinationPort() - FIRST_PORT;
        NS_ABORT_MSG_IF(ip.GetSource() != src || i < 0 || size_t(i) >= before.size() ||
                        udp.GetSourcePort() != SOURCE_PORT+i, "Unexpected flow tuple");
        Flow& flow = (notified ? after : before)[i];
        auto size = packet->GetSize() + ip.GetSerializedSize();
        flow.bytes += size;
        if (Simulator::Now() >= MilliSeconds(FAILURE) && Simulator::Now() < MilliSeconds(NOTICE))
            flow.gap += size;
        error = Socket::ERROR_NOTERROR;
        return routes.at(flow.path);
    }
};

} // namespace multipath
