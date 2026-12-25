#include "judge.h"

#include <atomic>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <thread>

#include "bounded_queue.h"
#include "logger.h"
#include "output.h"
#include "resource_manager.h"
#include "scoreboard.h"
#include "slot_pool.h"

const int STOP_ID = -1;

bool run_judge(const Config& config, const std::vector<Job>& jobs) {

    std::error_code error;
    std::filesystem::create_directories(config.out, error);
    if (error) {
        std::cerr << "error: cannot create " << config.out << std::endl;
        return false;
    }

    Logger logger;
    BoundedQueue queue(config.queue, logger);
    SlotPool slots(config.slots, logger);
    ResourceManager resources(config.cpu, config.mem, config.gpu, logger);
    Scoreboard board(config.board == "rw", logger);
    bool use_slots = (config.mode == "slots");

    std::atomic<size_t> next_job = 0;
    std::atomic<bool> stop_readers = false;
    std::atomic<int> rejected = 0;
    std::atomic<int> reads = 0;
    std::atomic<int> bad_reads = 0;

    auto producer = [&](int thread) {
        while (true) {
            size_t i = next_job.fetch_add(1);
            if (i >= jobs.size()) break;

            Job job = jobs[i];
            if (!is_possible(job, config)) {
                logger.log("reject", job.id, thread);
                rejected++;
                continue;
            }
            job.submit_ms = logger.log("submit", job.id, thread);
            queue.push(job, thread);
        }
    };

    auto worker = [&](int thread) {
        while (true) {
            double dequeue_ms;
            Job job = queue.pop(thread, dequeue_ms);
            if (job.id == STOP_ID) break;
            logger.log("request", job.id, thread, job.cpu, job.mem, job.gpu);

            if (use_slots) slots.acquire(job.id, thread);
            else resources.acquire(job, thread);


            double start_ms = logger.log("run_start", job.id, thread);
            std::this_thread::sleep_for(std::chrono::milliseconds(job.duration_ms));
            double end_ms = logger.log("run_end", job.id, thread);


            if (use_slots) slots.release(job.id, thread);
            else resources.release(job, thread);

            Result result = {job, thread,
                             dequeue_ms - job.submit_ms,
                             start_ms - dequeue_ms,
                             end_ms - start_ms,
                             end_ms - job.submit_ms,
                             0};
            board.commit(result);
        }
    };

    auto reader = [&](int thread) {
        while (!stop_readers) {
            if (!board.read(config.read_ms, thread)) bad_reads++;
            reads++;
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    };

    RunStats stats;
    double threads_start = logger.now();

    std::vector<std::thread> readers, workers, producers;
    for (int i = 0; i < config.readers; i++) readers.emplace_back(reader, i);
    for (int i = 0; i < config.workers; i++) workers.emplace_back(worker, i);
    for (int i = 0; i < config.producers; i++) producers.emplace_back(producer, i);


    for (std::thread& t : producers) t.join();


    for (int i = 0; i < config.workers; i++) {
        Job stop = {STOP_ID, 0, 0, 0, 0, 0, 0};
        queue.push(stop, -1);
    }


    for (std::thread& t : workers) t.join();
    stats.elapsed_ms = logger.now() - threads_start;


    stop_readers = true;
    for (std::thread& t : readers) t.join();
    stats.full_elapsed_ms = logger.now() - threads_start;

    stats.input = jobs.size();
    stats.rejected = rejected;
    stats.reads = reads;
    stats.bad_reads = bad_reads;

    bool ok = write_results(config.out + "/results.csv", board.results())
              && write_summary(config.out + "/summary.csv", config, stats, board.results())
              && logger.write(config.out + "/events.csv");
    if (!ok) std::cerr << "error: cannot write output files" << std::endl;
    return ok;
}
