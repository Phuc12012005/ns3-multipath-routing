#pragma once

#include "network.h"
#include "recovery.h"

namespace multipath
{
using namespace ns3;

struct Window
{
    std::string phase;
    Time begin, end;
    bool Contains(Time t) const { return t >= begin && t < end; }
};

struct LinkSample
{
    uint64_t bytes = 0;
    Time busy;
};

struct LinkTrace
{
    DataRate rate;
    bool affected = false;
    uint64_t frames = 0;
    const std::vector<Window>* windows;
    std::vector<LinkSample> samples;

    void Transmit(Ptr<const Packet> frame)
    {
        Time t = Simulator::Now();
        NS_ABORT_MSG_IF(affected && t >= MilliSeconds(FAILURE), "Frame started on failed link");
        ++frames;
        Time finish = t + rate.CalculateBytesTxTime(frame->GetSize());
        for (size_t i = 0; i < windows->size(); ++i)
        {
            auto& w = windows->at(i);
            if (w.Contains(t)) samples[i].bytes += frame->GetSize();
            // Prorate the serialization of frames crossing measurement boundaries.
            auto overlap = std::min(w.end,finish) - std::max(w.begin,t);
            if (overlap.IsStrictlyPositive()) samples[i].busy += overlap;
        }
    }
};

struct Traces
{
    Series received{};
    std::vector<Window> windows{{"all",Seconds(START),Seconds(STOP)}};
    std::vector<std::array<LinkTrace,6>> links;
    std::vector<uint64_t> delivered;
    std::vector<std::pair<Time,std::string>> events;

    void Receive(const Ipv4Header& ip, Ptr<const Packet> packet, uint32_t)
    {
        if (ip.GetProtocol() != 17) return;
        received.at(Simulator::Now().GetMilliSeconds()/BIN_MS) +=
            ip.GetSerializedSize()+packet->GetSize();
        // PDR cohorts follow the send time, even across a phase boundary.
        auto copy = packet->Copy();
        UdpHeader udp;
        SeqTsHeader stamp;
        copy->RemoveHeader(udp);
        copy->PeekHeader(stamp);
        for (size_t i = 0; i < windows.size(); ++i)
            if (windows[i].Contains(stamp.GetTs())) ++delivered[i];
    }

    Traces(const Experiment& c, Network& net) : links(c.paths)
    {
        if (c.scenario == "S4")
            ScheduleFailure(c, net);
        Attach(c, net);
    }

    void ScheduleFailure(const Experiment& c, Network& net)
    {
        windows.push_back({"pre",Seconds(START),MilliSeconds(FAILURE)});
        windows.push_back({"gap",MilliSeconds(FAILURE),MilliSeconds(NOTICE)});
        windows.push_back({"post",MilliSeconds(NOTICE),Seconds(STOP)});
        Simulator::Schedule(MilliSeconds(FAILURE), [this,&net] {
            net.DisableMiddleLink();
            events.emplace_back(Simulator::Now(),"R1-R2_down_both");
        });
        Simulator::Schedule(MilliSeconds(NOTICE), [this,&net,&c] {
            net.source->Configure(c,net.graph,true);
            for (auto f : net.source->after)
                NS_ABORT_MSG_IF(f.path == 0, "P1 still selected after notice");
            events.emplace_back(Simulator::Now(),"S_recomputed");
        });
    }

    void Attach(const Experiment& c, Network& net)
    {
        delivered.resize(windows.size());
        auto dst = net.nodes.Get(net.nodes.GetN()-1)->GetObject<Ipv4L3Protocol>();
        NS_ABORT_MSG_IF(!dst->TraceConnectWithoutContext("LocalDeliver",
                        MakeCallback(&Traces::Receive,this)), "Missing LocalDeliver");
        for (int p = 0; p < c.paths; ++p)
            for (int h = 0; h < 3; ++h)
                for (int dir : {0,1})
                {
                    auto& trace = links[p][2*h+dir];
                    trace.windows = &windows;
                    trace.rate = DataRate(uint64_t(c.capacity[p]*1e6));
                    trace.affected = c.scenario == "S4" && p == 0 && h == 1;
                    trace.samples.resize(windows.size());
                    auto dev = net.branches[p].devices[h].Get(dir);
                    NS_ABORT_MSG_IF(!dev->TraceConnectWithoutContext("PhyTxBegin",
                        MakeCallback(&LinkTrace::Transmit,&trace)), "Missing PhyTxBegin");
                }
    }
};

} // namespace multipath
