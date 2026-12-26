#pragma once

#include "experiment.h"
#include <fstream>
#include <stdexcept>

namespace multipath
{
namespace fs = std::filesystem;

// Each planned run has the same parameters as an explicit single invocation.
inline std::vector<Experiment> PlanScenario(const Experiment& request)
{
    std::vector<Experiment> plan;
    auto addCase = [&](int load, int paths, const std::string& profile = "H2") {
        auto addRun = [&](const std::string& method, uint32_t run) {
            Experiment c = request;
            c.load = load;
            c.paths = paths;
            c.profile = profile;
            c.algorithm = method;
            c.showSummary = false;
            c.seed = c.run = run;
            c.Prepare();
            c.output = c.id + "-" + std::to_string(load) + "Mbps-" + method + "-" +
                       std::to_string(run);
            plan.push_back(c);
        };
        addRun("Dijkstra", 1);
        for (uint32_t run = 1; run <= 20; ++run)
        {
            addRun("ECMP", run);
            addRun("WCMP", run);
        }
    };
    if (request.scenario == "S1")
        for (int load = 5; load <= 70; load += 5) addCase(load, 3);
    else if (request.scenario == "S2")
        for (int paths = 2; paths <= 5; ++paths) addCase(45, paths);
    else if (request.scenario == "S3")
        for (auto profile : {"H0", "H1", "H2", "H3", "H4", "H2-delay"}) addCase(45, 3, profile);
    else if (request.scenario == "S4")
        for (int load : {8, 15, 30, 45}) addCase(load, 3);
    return plan;
}

inline void PrepareDirectory(const Experiment& request, const std::vector<Experiment>& plan)
{
    fs::path root(request.output);
    std::ostringstream manifest;
    manifest << "scenario,config_id,algorithm,seed,run,flows,num_paths,load_mbps,directory\n";
    for (const auto& c : plan)
        manifest << c.scenario << ',' << c.id << ',' << c.algorithm << ',' << c.seed << ','
                 << c.run << ',' << c.flows << ',' << c.paths << ',' << c.load << ",runs/"
                 << c.output << '\n';
    if (request.resume)
    {
        std::ifstream saved(root / "plan.csv");
        std::ostringstream contents;
        contents << saved.rdbuf();
        if (contents.str() != manifest.str() || !fs::is_directory(root / "runs"))
            throw std::runtime_error("Không tìm thấy kế hoạch khớp trong " + request.output);
        if (fs::exists(root / "comparison"))
            throw std::runtime_error("Đã có bảng so sánh trong " + request.output);
        return;
    }
    if (!fs::create_directories(root))
        throw std::runtime_error(request.output +
            " đã tồn tại. Dùng --resume để tiếp tục hoặc --output để chọn thư mục mới.");
    fs::create_directory(root / "runs");
    std::ofstream file(root / "plan.csv");
    file << manifest.str();
    file.close();
    if (!file) throw std::runtime_error("Không ghi được plan.csv");
}

} // namespace multipath
