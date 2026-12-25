#include "output.h"

#include <fstream>
#include <iomanip>

bool write_results(const std::string& path, const std::vector<Result>& rows) {
    std::ofstream file(path);
    file << std::fixed << std::setprecision(3);
    file << "id,user,accepted,cpu,mem,gpu,worker,queue_ms,"
            "resource_ms,run_ms,total_ms,commit_wait_ms\n";

    for (const Result& r : rows) {
        file << r.job.id << ',' << r.job.user << ',' << r.job.accepted << ','
             << r.job.cpu << ',' << r.job.mem << ',' << r.job.gpu << ','
             << r.worker << ',' << r.queue_ms << ',' << r.resource_ms << ','
             << r.run_ms << ',' << r.total_ms << ',' << r.commit_wait_ms << '\n';
    }
    file.flush();
    return static_cast<bool>(file);
}

bool write_summary(const std::string& path, const Config& config,
                   const RunStats& stats, const std::vector<Result>& rows) {
    int completed = rows.size();
    int accepted = 0;
    double queue_sum = 0, resource_sum = 0, commit_sum = 0;
    for (const Result& r : rows) {
        accepted += r.job.accepted;
        queue_sum += r.queue_ms;
        resource_sum += r.resource_ms;
        commit_sum += r.commit_wait_ms;
    }


    double throughput = 0, mean_queue = 0, mean_resource = 0, mean_commit = 0;
    if (completed > 0) {
        throughput = 1000.0 * completed / stats.elapsed_ms;
        mean_queue = queue_sum / completed;
        mean_resource = resource_sum / completed;
        mean_commit = commit_sum / completed;
    }

    std::ofstream file(path);
    file << std::fixed << std::setprecision(3);
    file << "input,rejected,completed,accepted,bad_reads,reads,"
            "elapsed_ms,full_elapsed_ms,throughput,mean_queue_ms,"
            "mean_resource_ms,mean_commit_wait_ms,workers,queue,"
            "slots,cpu,mem,gpu,mode,board\n";
    file << stats.input << ',' << stats.rejected << ',' << completed << ','
         << accepted << ',' << stats.bad_reads << ',' << stats.reads << ','
         << stats.elapsed_ms << ',' << stats.full_elapsed_ms << ','
         << throughput << ',' << mean_queue << ',' << mean_resource << ','
         << mean_commit << ',' << config.workers << ',' << config.queue << ','
         << config.slots << ',' << config.cpu << ',' << config.mem << ','
         << config.gpu << ',' << config.mode << ',' << config.board << '\n';
    file.flush();
    return static_cast<bool>(file);
}
