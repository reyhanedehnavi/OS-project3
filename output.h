#pragma once
#include <string>
#include <vector>

#include "config.h"
#include "scoreboard.h"


struct RunStats {
    int input = 0;
    int rejected = 0;
    int bad_reads = 0;
    int reads = 0;
    double elapsed_ms = 0;
    double full_elapsed_ms = 0;
};

bool write_results(const std::string& path, const std::vector<Result>& rows);
bool write_summary(const std::string& path, const Config& config,
                   const RunStats& stats, const std::vector<Result>& rows);
