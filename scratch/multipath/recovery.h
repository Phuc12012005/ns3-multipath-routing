#pragma once

#include "experiment.h"
#include <array>
#include <numeric>

namespace multipath
{
using namespace ns3;

constexpr int BIN_MS = 100;
constexpr int BINS = END*1000/BIN_MS;
using Series = std::array<uint64_t,BINS>;

struct Recovery
{
    double baseline = 0;
    std::string status = "not_applicable";
    int ms = -1;
};

inline Recovery MeasureRecovery(const Series& bytes)
{
    constexpr int start = FAILURE/BIN_MS;
    constexpr int reference = 10000/BIN_MS;
    auto sum = std::accumulate(bytes.begin()+start-reference, bytes.begin()+start, uint64_t{});
    if (!sum) return {0,"no_baseline",-1};
    double baseline = sum * 8.0 / 10e6;
    int consecutive = 0;
    for (int i = start; i < BINS; ++i)
    {
        consecutive = bytes[i]*reference*10 >= 9*sum ? consecutive+1 : 0;
        if (consecutive == 3)
        {
            int ms = (i-2-start)*BIN_MS;
            return {baseline,ms == 0 ? "uninterrupted" : "recovered",ms};
        }
    }
    return {baseline,"timeout",-1};
}

} // namespace multipath
