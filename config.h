#pragma once
#include <string>


struct Config {
    std::string input = "workloads/mixed.csv";
    std::string out = "runs/demo";
    std::string mode = "multi";    
    std::string board = "rw";      
    int producers = 4;
    int workers = 8;
    int queue = 4;
    int slots = 3;
    int readers = 3;
    int read_ms = 3;
    int cpu = 8;
    int mem = 16;
    int gpu = 2;
};


bool parse_args(int argc, char* argv[], Config& config);
