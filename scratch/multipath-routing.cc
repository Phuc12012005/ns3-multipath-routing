#include "multipath/report.h"
#include "multipath/scenario.h"
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

using namespace ns3;
using namespace multipath;

static void RunOnce(const Experiment& c)
{
    Network net(c);
    Traces traces(c, net);
    net.Traffic(c);
    FlowMonitorHelper helper;
    auto monitor = helper.InstallAll();
    Simulator::Stop(Seconds(END));
    Simulator::Run();
    auto totals = Collect(c, net, traces, helper, monitor);
    Report(c, *net.source, traces, totals);
    Simulator::Destroy();
}

static int RunScenario(const Experiment& request)
{
    const auto plan = PlanScenario(request);
    PrepareDirectory(request, plan);
    fs::path root(request.output);
    size_t done = 0;
    for (auto c : plan)
    {
        const auto folder = root / "runs" / c.output;
        if (request.resume && fs::exists(folder))
        {
            for (auto file : {"summary.csv", "mapping.csv", "paths.csv", "links.csv",
                              "phases.csv", "timeseries.csv", "events.csv", "flows.xml"})
                if (!fs::is_regular_file(folder / file) || !fs::file_size(folder / file))
                    throw std::runtime_error("Thiếu dữ liệu trong " + folder.string());
            ++done;
            continue;
        }
        std::cout << "[" << done+1 << "/" << plan.size() << "] " << c.scenario
                  << " " << c.output << std::endl;
        // Publish the directory only after every file is closed and ns-3 is reset.
        c.output = (root / ".pending-XXXXXX").string();
        if (!::mkdtemp(c.output.data()))
            throw std::runtime_error("Không tạo được thư mục tạm trong " + request.output);
        RunOnce(c);
        fs::rename(c.output, folder);
        ++done;
    }

    std::cout << "Đã lưu " << done << " lượt ở " << (root / "runs")
              << ". Đang đối chiếu và tổng hợp kết quả..." << std::endl;
    // The analyzer reads finished runs only. Pass paths directly, without a shell.
    ::execlp("python3", "python3", "scripts/analyze_results.py",
             "--input", (root / "runs").c_str(), "--output", (root / "comparison").c_str(),
             "--scenario", request.scenario.c_str(), static_cast<char*>(nullptr));
    std::perror("Không mở được python3");
    return EXIT_FAILURE;
}

int main(int argc, char** argv)
{
    try
    {
        Experiment request;
        request.Parse(argc, argv);
        if (request.algorithm.empty()) return RunScenario(request);
        request.CreateOutput();
        RunOnce(request);
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
