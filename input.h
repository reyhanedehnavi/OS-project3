#pragma once
#include <string>
#include <vector>

#include "config.h"


struct Job {
    int id;
    int user;
    int cpu;
    int mem;
    int gpu;
    int duration_ms;
    int accepted;
    double submit_ms = 0;   
};


bool read_jobs(const std::string& path, std::vector<Job>& jobs);


bool is_possible(const Job& job, const Config& config);
