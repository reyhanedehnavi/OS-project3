#pragma once
#include <condition_variable>
#include <mutex>

#include "input.h"
#include "logger.h"


class ResourceManager {
public:
    ResourceManager(int cpu, int mem, int gpu, Logger& logger)
        : total_cpu(cpu), total_mem(mem), total_gpu(gpu),
          free_cpu(cpu), free_mem(mem), free_gpu(gpu), logger(logger) {}


    void acquire(const Job& job, int worker) {
        std::unique_lock<std::mutex> lock(m);

        cv.wait(lock, [&]() {
            return job.cpu <= free_cpu && job.mem <= free_mem && job.gpu <= free_gpu;
        });
        free_cpu -= job.cpu;
        free_mem -= job.mem;
        free_gpu -= job.gpu;
        log_usage("resource_acquire", job.id, worker);
    }

    void release(const Job& job, int worker) {
        {
            std::lock_guard<std::mutex> lock(m);
            free_cpu += job.cpu;
            free_mem += job.mem;
            free_gpu += job.gpu;
            log_usage("resource_release", job.id, worker);
        }

        cv.notify_all();
    }

private:

    void log_usage(const char* event, int id, int worker) {
        logger.log(event, id, worker,
                   total_cpu - free_cpu, total_mem - free_mem, total_gpu - free_gpu);
    }

    const int total_cpu, total_mem, total_gpu;
    int free_cpu, free_mem, free_gpu;
    std::mutex m;
    std::condition_variable cv;
    Logger& logger;
};
