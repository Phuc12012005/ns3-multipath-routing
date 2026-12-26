#pragma once

#include "routing.h"
#include "ns3/applications-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/traffic-control-module.h"

namespace multipath
{
using namespace ns3;

struct Branch
{
    NetDeviceContainer devices[3];
    Ipv4InterfaceContainer addresses[3];
};

struct Network
{
    NodeContainer nodes;
    Graph graph;
    std::vector<Branch> branches;
    Ptr<SourceRouting> source = CreateObject<SourceRouting>();

    explicit Network(const Experiment& c) : graph(2+2*c.paths), branches(c.paths)
    {
        int d = graph.size()-1;
        nodes.Create(graph.size());
        InternetStackHelper().Install(nodes);
        PointToPointHelper link;
        link.SetQueue("ns3::DropTailQueue<Packet>", "MaxSize", StringValue("100p"));
        Ipv4AddressHelper ip;
        ip.SetBase("10.0.0.0", "255.255.255.252");
        for (int p = 0; p < c.paths; ++p)
        {
            link.SetDeviceAttribute("DataRate", DataRateValue(DataRate(uint64_t(c.capacity[p]*1e6))));
            link.SetChannelAttribute("Delay", TimeValue(MilliSeconds(c.delay[p])));
            int route[] = {0, 2*p+1, 2*p+2, d};
            for (int h = 0; h < 3; ++h)
            {
                int u = route[h], v = route[h+1];
                graph[u].push_back({v,p,h});
                graph[v].push_back({u,p,h});
                auto& devices = branches[p].devices[h];
                auto& addresses = branches[p].addresses[h];
                devices = link.Install(nodes.Get(u), nodes.Get(v));
                addresses = ip.Assign(devices);
                ip.NewNetwork();
                TrafficControlHelper().Uninstall(devices);
                if (!p && !h) source->src = addresses.GetAddress(0);
                if (!p && h == 2) source->dst = addresses.GetAddress(1);
            }
        }
        InstallRoutes(c);
    }

    void InstallRoutes(const Experiment& c)
    {
        Ipv4StaticRoutingHelper routing;
        for (auto& branch : branches)
        {
            auto route = Create<Ipv4Route>();
            route->SetSource(source->src);
            route->SetDestination(source->dst);
            route->SetGateway(branch.addresses[0].GetAddress(1));
            route->SetOutputDevice(branch.devices[0].Get(0));
            source->routes.push_back(route);
            for (int h : {1,2})
            {
                auto [ipv4,index] = branch.addresses[h].Get(0);
                routing.GetStaticRouting(ipv4)->AddHostRouteTo(source->dst,
                    branch.addresses[h].GetAddress(1),index);
            }
        }
        source->Configure(c,graph,false);
        auto list = DynamicCast<Ipv4ListRouting>(nodes.Get(0)->GetObject<Ipv4>()->GetRoutingProtocol());
        list->AddRoutingProtocol(source,100);
    }

    void DisableMiddleLink()
    {
        auto& branch = branches.front();
        for (int dir : {0,1})
        {
            auto [ipv4,index] = branch.addresses[1].Get(dir);
            ipv4->SetDown(index);
            auto device = DynamicCast<PointToPointNetDevice>(branch.devices[1].Get(dir));
            device->GetQueue()->Flush();
            NS_ABORT_MSG_IF(ipv4->IsUp(index), "Failure not applied");
        }
    }

    void Traffic(const Experiment& c)
    {
        Time interval = Seconds(PAYLOAD*8.0*c.flows/(c.load*1e6));
        for (int i = 0; i < c.flows; ++i)
        {
            uint16_t port = FIRST_PORT+i;
            PacketSinkHelper sink("ns3::UdpSocketFactory", InetSocketAddress(source->dst,port));
            sink.Install(nodes.Get(nodes.GetN()-1)).Start(Seconds(0));
            UdpClientHelper client(source->dst,port);
            client.SetAttribute("Local", AddressValue(InetSocketAddress(source->src,SOURCE_PORT+i)));
            client.SetAttribute("MaxPackets", UintegerValue(UINT32_MAX));
            client.SetAttribute("PacketSize", UintegerValue(PAYLOAD));
            client.SetAttribute("Interval", TimeValue(interval));
            auto app = client.Install(nodes.Get(0));
            app.Start(Seconds(START) + NanoSeconds(interval.GetNanoSeconds()*i/c.flows));
            app.Stop(Seconds(STOP));
        }
    }
};

} // namespace multipath
