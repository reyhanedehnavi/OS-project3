#include "input.h"

#include <charconv>
#include <fstream>
#include <iostream>
#include <set>


static void remove_cr(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}


static bool parse_line(const std::string& line, Job& job) {
    int* fields[7] = {&job.id, &job.user, &job.cpu, &job.mem,
                      &job.gpu, &job.duration_ms, &job.accepted};
    const char* p = line.data();
    const char* end = p + line.size();

    for (int i = 0; i < 7; i++) {
        auto result = std::from_chars(p, end, *fields[i]);
        if (result.ec != std::errc()) return false;
        p = result.ptr;

        if (i < 6) {
            if (p == end || *p != ',') return false;
            p++;   
        }
    }
    return p == end;   
}

bool read_jobs(const std::string& path, std::vector<Job>& jobs) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "error: cannot open " << path << std::endl;
        return false;
    }

    std::string line;
    std::getline(file, line);
    remove_cr(line);
    if (line != "id,user,cpu,mem,gpu,duration_ms,accepted") {
        std::cerr << "error: bad header" << std::endl;
        return false;
    }

    std::set<int> ids;
    int line_number = 1;
    while (std::getline(file, line)) {
        line_number++;
        remove_cr(line);

        Job job;
        bool ok = parse_line(line, job)
                  && job.id > 0 && job.user > 0
                  && job.cpu >= 0 && job.mem >= 0 && job.gpu >= 0
                  && job.duration_ms >= 0
                  && (job.accepted == 0 || job.accepted == 1);
        if (!ok) {
            std::cerr << "error: bad values in line " << line_number << std::endl;
            return false;
        }
        if (!ids.insert(job.id).second) {
            std::cerr << "error: duplicate id " << job.id << std::endl;
            return false;
        }
        jobs.push_back(job);
    }
    return true;
}

bool is_possible(const Job& job, const Config& config) {
    return job.cpu <= config.cpu
           && job.mem <= config.mem
           && job.gpu <= config.gpu;
}
