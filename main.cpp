#include <iostream>
#include <string>
#include <vector>

#include "config.h"
#include "counter.h"
#include "input.h"
#include "judge.h"

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "counter") {
        run_counter();
        return 0;
    }

    Config config;
    if (!parse_args(argc, argv, config)) return 1;

    std::vector<Job> jobs;
    if (!read_jobs(config.input, jobs)) return 1;

    if (!run_judge(config, jobs)) return 1;
    return 0;
}
