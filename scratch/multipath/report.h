#pragma once

#include "flow-statistics.h"
#include <fstream>
#include <iomanip>
#include <iostream>

namespace multipath
{
using namespace ns3;

inline std::string Ratio(double numerator, double denominator)
{
    if (!denominator) return "N/A";
    std::ostringstream value;
    value << std::setprecision(12) << numerator/denominator;
    return value.str();
}

inline void Write(const Experiment& c, const std::string& name, const std::ostringstream& data)
{
    std::ofstream file(c.output+"/"+name+".csv");
    file << data.str();
    file.close();
    NS_ABORT_MSG_IF(!file, "Cannot write " << name);
}

// A flow contributes once at S, including packets dropped before PhyTxBegin.
inline std::vector<uint64_t>
AssignedBytes(const Experiment& c, const SourceRouting& source, const Window& w,
              const std::string& phase, std::ostringstream& mapping)
{
    const bool all = w.phase == "all";
    std::vector<uint64_t> assigned(c.paths);
    auto record = [&](int i, Flow flow, uint64_t bytes) {
        assigned[flow.path] += bytes;
        if (!all || !source.notified)
            mapping << phase << source.src << "," << source.dst << ",17," << SOURCE_PORT+i
                    << "," << FIRST_PORT+i << "," << flow.path+1 << "," << bytes << "\n";
    };
    for (int i=0; i<c.flows; ++i)
    {
        Flow f = source.before[i];
        if (all || w.phase == "pre") record(i,f,all ? f.bytes : f.bytes-f.gap);
        if (w.phase == "gap") record(i,f,f.gap);
        if (source.notified && (all || w.phase == "post"))
            record(i,source.after[i],source.after[i].bytes);
    }
    return assigned;
}

inline double
LinkUtilization(const Traces& traces, int p, size_t k, const std::string& phase,
                std::ostringstream& links)
{
    const auto& w = traces.windows[k];
    double mlu = 0;
    for (int j=0; j<6; ++j)
    {
        auto& link = traces.links[p][j].samples[k];
        double u = 100.0*link.busy.GetSeconds()/(w.end-w.begin).GetSeconds();
        NS_ABORT_MSG_IF(u > 100.000001, "Link utilization > 100%");
        mlu = std::max(mlu,u);
        links << phase << p+1 << "," << j/2+1 << "," << (j%2 ? "reverse" : "forward")
              << "," << link.bytes << "," << std::setprecision(12) << link.busy.GetSeconds()
              << "," << u << "\n";
    }
    return mlu;
}

inline void Report(const Experiment& c, const SourceRouting& source, const Traces& traces, const Totals& t)
{
    std::ostringstream key;
    key << c.scenario << "," << c.id << "," << c.algorithm << "," << c.seed << "," << c.run
        << "," << c.flows << "," << c.paths << "," << std::setprecision(12) << c.load << ",";
    std::string prefix = key.str();
    const std::string fields = "scenario,config_id,algorithm,seed,run,flows,num_paths,load_mbps,";
    std::ostringstream paths,links,phases,mapping,series,events,summary;
    paths << fields << "phase,path_id,capacity_mbps,delay_ms,bytes,share_pct\n";
    links << fields << "phase,path_id,hop,direction,bytes,busy_s,utilization_pct\n";
    phases << fields << "phase,begin_s,end_s,tx,rx,pdr_pct,jfi,mlu_pct\n";
    mapping << fields << "phase,src,dst,protocol,src_port,dst_port,path_id,bytes\n";
    series << fields << "time_s,rx_bytes,throughput_mbps\n";
    events << fields << "time_s,event\n";
    std::string fairness;
    double maximum = 0;
    for (size_t k = 0; k < traces.windows.size(); ++k)
    {
        const Window& w = traces.windows[k];
        auto phase = prefix + w.phase + ",";
        auto assigned = AssignedBytes(c, source, w, phase, mapping);
        uint64_t total = std::accumulate(assigned.begin(),assigned.end(),uint64_t{});
        double sum = 0, squares = 0, mlu = 0;
        for (int p=0; p<c.paths; ++p)
        {
            double normalized = assigned[p]/c.capacity[p];
            sum += normalized;
            squares += normalized*normalized;
            paths << phase << p+1 << "," << c.capacity[p] << "," << c.delay[p] << ","
                  << assigned[p] << "," << Ratio(100.0*assigned[p],total) << "\n";
            mlu = std::max(mlu, LinkUtilization(traces, p, k, phase, links));
        }
        // After notice P1 is unavailable. For the whole run use the original path set.
        int n = c.paths - (w.phase == "post");
        auto jfi = Ratio(sum*sum,n*squares);
        auto sent = total/IP_BYTES;
        phases << phase << w.begin.GetSeconds() << "," << w.end.GetSeconds() << "," << sent
               << "," << traces.delivered[k] << "," << Ratio(100.0*traces.delivered[k],sent)
               << "," << jfi << "," << std::setprecision(12) << mlu << "\n";
        if (!k)
        {
            NS_ABORT_MSG_IF(sent != t.tx, "Path assignment mismatch");
            fairness = jfi;
            maximum = mlu;
        }
    }
    for (int i=0; i<BINS; ++i)
        series << prefix << i*BIN_MS/1000.0 << "," << traces.received[i] << ","
               << Ratio(8.0*traces.received[i],BIN_MS*1000) << "\n";
    for (auto& [time,name] : traces.events)
        events << prefix << time.GetSeconds() << "," << name << "\n";
    Recovery rt;
    if (source.notified) rt = MeasureRecovery(traces.received);
    summary << fields << "tx,rx,lost,throughput_mbps,delay_ms,pdr_pct,jitter_ms,jfi,mlu_pct,"
            << "baseline_mbps,recovery_ms,recovery_status\n"
            << prefix << t.tx << "," << t.rx << "," << t.lost << ","
            << Ratio(8.0*t.bytes,(STOP-START)*1e6) << "," << Ratio(t.delay.GetSeconds()*1000,t.rx)
            << "," << Ratio(100.0*t.rx,t.tx) << "," << Ratio(t.jitter.GetSeconds()*1000,t.pairs)
            << "," << fairness << "," << std::setprecision(12) << maximum << ","
            << Ratio(rt.baseline,source.notified) << ","
            << (rt.ms < 0 ? "N/A" : std::to_string(rt.ms)) << "," << rt.status << "\n";
    Write(c,"paths",paths);
    Write(c,"links",links);
    Write(c,"phases",phases);
    Write(c,"mapping",mapping);
    Write(c,"timeseries",series);
    Write(c,"events",events);
    Write(c,"summary",summary);
    if (c.showSummary) std::cout << c.output << "\n" << summary.str();
}

} // namespace multipath
