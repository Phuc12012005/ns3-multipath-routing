#pragma once

#include "traces.h"
#include "ns3/flow-monitor-module.h"
#include <fstream>
#include <set>

namespace multipath
{
using namespace ns3;

struct Totals
{
    uint64_t tx=0, rx=0, bytes=0, pairs=0, lost=0;
    Time delay, jitter;
};

inline Totals Collect(const Experiment& c, Network& net, const Traces& traces,
               FlowMonitorHelper& helper, Ptr<FlowMonitor> monitor)
{
    monitor->CheckForLostPackets(Seconds(1));
    auto classifier = DynamicCast<Ipv4FlowClassifier>(helper.GetClassifier());
    Totals t;
    std::set<uint16_t> ports;
    for (const auto& [id, stats] : monitor->GetFlowStats())
    {
        auto tuple = classifier->FindFlow(id);
        if (tuple.protocol != 17 || tuple.destinationAddress != net.source->dst ||
            tuple.destinationPort < FIRST_PORT || tuple.destinationPort >= FIRST_PORT+c.flows)
            continue;
        int i = tuple.destinationPort-FIRST_PORT;
        auto expected = net.source->before[i].bytes;
        if (net.source->notified) expected += net.source->after[i].bytes;
        NS_ABORT_MSG_IF(tuple.sourceAddress != net.source->src || tuple.sourcePort != SOURCE_PORT+i ||
                        stats.txBytes != expected, "Flow tuple or bytes mismatch");
        ports.insert(tuple.destinationPort);
        t.tx += stats.txPackets;
        t.rx += stats.rxPackets;
        t.lost += stats.lostPackets;
        t.bytes += stats.rxBytes;
        t.delay += stats.delaySum;
        t.jitter += stats.jitterSum;
        if (stats.rxPackets) t.pairs += stats.rxPackets-1;
    }
    uint64_t lastHop = 0;
    for (int p = 0; p < c.paths; ++p)
    {
        auto& links = traces.links[p];
        lastHop += links[4].frames;
        if (c.scenario != "S4" || p != 0)
            NS_ABORT_MSG_IF(links[0].frames != links[2].frames || links[2].frames != links[4].frames,
                            "Unexpected forwarding loss");
        for (const auto& devices : net.branches[p].devices)
            for (int d : {0,1})
                NS_ABORT_MSG_IF(!DynamicCast<PointToPointNetDevice>(devices.Get(d))->GetQueue()->IsEmpty(),
                                "Queue not drained");
    }
    NS_ABORT_MSG_IF(int(ports.size()) != c.flows || t.rx+t.lost != t.tx ||
                    lastHop != t.rx || t.rx != traces.delivered[0] ||
                    (c.scenario == "S4" && traces.events.size() != 2) ||
                    t.bytes != std::accumulate(traces.received.begin(),traces.received.end(),uint64_t{}),
                    "Inconsistent flow, event or trace totals");
    std::ofstream xml(c.output+"/flows.xml");
    xml << "<?xml version=\"1.0\" ?>\n";
    monitor->SerializeToXmlStream(xml,0,true,true);
    xml.close();
    NS_ABORT_MSG_IF(!xml, "Cannot write flows.xml");
    return t;
}

} // namespace multipath
