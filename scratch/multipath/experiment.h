#pragma once

#include "ns3/core-module.h"
#include <cmath>
#include <filesystem>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace multipath
{
using namespace ns3;

constexpr int FIRST_PORT = 9000;
constexpr int SOURCE_PORT = 49153;
constexpr int PAYLOAD = 1024;
constexpr int IP_BYTES = PAYLOAD + 8 + 20; // UDP and IPv4 headers without options
constexpr int START = 1, STOP = 98, END = 100;
constexpr int FAILURE = 50000, NOTICE = 50100; // milliseconds

struct Experiment
{
    std::string scenario = "check", algorithm, profile = "H2", output;
    int paths = 3, flows = 120;
    uint32_t seed = 0, run = 1;
    double load = -1;
    bool resume = false, showSummary = true;
    std::vector<double> capacity, delay;
    std::string id;

    void Parse(int argc, char** argv)
    {
        CommandLine cli("multipath-routing.cc");
        cli.Usage("Use --scenario=S1, S2, S3 or S4 alone for a complete comparison. "
                  "Specify --algorithm for one run.");
        cli.AddValue("scenario", "check, S1, S2, S3 or S4", scenario);
        cli.AddValue("algorithm", "Single run: Dijkstra, ECMP or WCMP", algorithm);
        cli.AddValue("load", "Total UDP payload Mbps (defaults depend on scenario)", load);
        cli.AddValue("paths", "Branch count for check (1-5) or S2 (2-5)", paths);
        cli.AddValue("profile", "S3: H0 to H4 or H2-delay", profile);
        cli.AddValue("flows", "Number of UDP flows (1-120)", flows);
        cli.AddValue("seed", "Flow hash seed (default: run number)", seed);
        cli.AddValue("run", "Positive replicate ID", run);
        cli.AddValue("output", "New output directory", output);
        cli.AddValue("resume", "Continue an interrupted scenario in its original directory", resume);
        cli.Parse(argc, argv);
        NS_ABORT_MSG_IF(flows < 1 || flows > 120, "Expected 1-120 flows");
        if (scenario == "check" && algorithm.empty()) algorithm = "Dijkstra";
        if (algorithm.empty())
        {
            NS_ABORT_MSG_IF(scenario != "S1" && scenario != "S2" &&
                            scenario != "S3" && scenario != "S4", "Unknown scenario");
            // Even a default value such as --run=1 signals a single-run request.
            for (int i = 1; i < argc; ++i)
            {
                std::string_view arg(argv[i]);
                arg.remove_prefix(arg.starts_with("--") ? 2 : arg.starts_with("-") ? 1 : 0);
                auto key = arg.substr(0, arg.find('='));
                if (key == "load" || key == "paths" || key == "profile" ||
                    key == "seed" || key == "run")
                    throw std::invalid_argument("Specify --algorithm when using --" + std::string(key));
            }
            if (output.empty())
                output = (flows == 120 ? "results/main/" : "results/flows-" +
                          std::to_string(flows) + "/") + scenario;
            return;
        }
        NS_ABORT_MSG_IF(resume, "--resume requires a full scenario");
        Prepare();
    }

    void Prepare()
    {
        NS_ABORT_MSG_IF(algorithm != "Dijkstra" && algorithm != "ECMP" && algorithm != "WCMP",
                        "Unknown algorithm");
        NS_ABORT_MSG_IF(!run || flows < 1 || flows > 120 || paths < 1 || paths > 5,
                        "Invalid run, flows or paths");
        if (!seed) seed = run;
        if (load == -1) load = scenario == "check" || scenario == "S1" ? 5 : 45;
        NS_ABORT_MSG_IF(!(load >= 0.1 && load <= 70), "Expected 0.1 to 70 Mbps");
        NS_ABORT_MSG_IF(scenario != "S3" && profile != "H2", "Use profile only with S3");
        NS_ABORT_MSG_IF(scenario != "S2" && scenario != "check" && paths != 3, "Expected 3 paths");
        NS_ABORT_MSG_IF((scenario == "S2" || scenario == "S3") && load != 45, "Expected 45 Mbps");
        SelectProfile();
    }

    void SelectProfile()
    {
        delay.assign(paths, 5);
        id = "P" + std::to_string(paths);
        if (scenario == "check")
            capacity.assign(paths, 10);
        else if (scenario == "S1")
        {
            NS_ABORT_MSG_IF(std::fmod(load, 5) != 0, "Use 5, 10, ..., 70 Mbps");
            capacity = {10,20,30};
        }
        else if (scenario == "S2")
        {
            NS_ABORT_MSG_IF(paths < 2, "S2 requires 2-5 paths");
            const std::vector<std::vector<double>> sets = {
                {15,45}, {10,20,30}, {7.5,12.5,17.5,22.5}, {6,9,12,15,18}};
            capacity = sets.at(paths-2);
        }
        else if (scenario == "S3")
        {
            const std::map<std::string,std::vector<double>> sets = {
                {"H0",{20,20,20}}, {"H1",{15,20,25}}, {"H2",{10,20,30}},
                {"H3",{5,20,35}}, {"H4",{5,10,45}}, {"H2-delay",{10,20,30}}};
            NS_ABORT_MSG_IF(!sets.count(profile), "Unknown S3 profile");
            capacity = sets.at(profile);
            id = profile;
            if (profile == "H2-delay") delay = {5,10,15};
        }
        else if (scenario == "S4")
        {
            NS_ABORT_MSG_IF(load != 8 && load != 15 && load != 30 && load != 45,
                            "S4 requires 8, 15, 30 or 45 Mbps");
            capacity = {10,10,30};
        }
        else NS_ABORT_MSG("Unknown scenario");
    }

    void CreateOutput()
    {
        if (output.empty())
        {
            std::ostringstream name;
            name << "results/" << scenario << "-" << id << "-" << load << "-" << algorithm
                 << "-f" << flows << "-s" << seed << "-r" << run;
            output = name.str();
        }
        NS_ABORT_MSG_IF(!std::filesystem::create_directories(output), "Choose a new output directory");
    }
};

} // namespace multipath
