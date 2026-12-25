#pragma once
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>

#include "input.h"
#include "logger.h"


struct Result {
    Job job;
    int worker;
    double queue_ms;
    double resource_ms;
    double run_ms;
    double total_ms;
    double commit_wait_ms;
};


class Scoreboard {
public:
    Scoreboard(bool use_rw, Logger& logger) : use_rw(use_rw), logger(logger) {}


    void commit(Result result) {
        double request_ms = logger.now();
        lock_write(result.worker);
        result.commit_wait_ms = logger.now() - request_ms;

        rows.push_back(result);
        completed++;
        accepted += result.job.accepted;
        logger.log("commit", result.job.id, result.worker, result.job.accepted);

        unlock_write(result.worker);
    }


    bool read(int read_ms, int reader) {
        lock_read(reader);

        int accepted_rows = 0;
        for (const Result& row : rows) accepted_rows += row.job.accepted;
        bool consistent = (static_cast<int>(rows.size()) == completed
                           && accepted_rows == accepted);


        std::this_thread::sleep_for(std::chrono::milliseconds(read_ms));

        unlock_read(reader);
        return consistent;
    }


    int completed_count() const { return completed; }
    int accepted_count() const { return accepted; }
    const std::vector<Result>& results() const { return rows; }

private:

    void log_state(const char* event, int thread) {
        logger.log(event, -1, thread, active_readers, writing, waiting_writers);
    }

    void lock_read(int reader) {
        if (!use_rw) {
            global_mutex.lock();
            active_readers++;
            log_state("read_enter", reader);
            return;
        }
        std::unique_lock<std::mutex> lock(m);

        cv.wait(lock, [&]() { return !writing && waiting_writers == 0; });
        active_readers++;
        log_state("read_enter", reader);
    }

    void unlock_read(int reader) {
        if (!use_rw) {
            active_readers--;
            log_state("read_exit", reader);
            global_mutex.unlock();
            return;
        }
        std::lock_guard<std::mutex> lock(m);
        active_readers--;
        log_state("read_exit", reader);
        if (active_readers == 0) cv.notify_all();
    }

    void lock_write(int worker) {
        if (!use_rw) {
            global_mutex.lock();
            writing = true;
            log_state("write_enter", worker);
            return;
        }
        std::unique_lock<std::mutex> lock(m);
        waiting_writers++;
        log_state("write_wait", worker);
        cv.wait(lock, [&]() { return !writing && active_readers == 0; });
        waiting_writers--;
        writing = true;
        log_state("write_enter", worker);
    }

    void unlock_write(int worker) {
        if (!use_rw) {
            writing = false;
            log_state("write_exit", worker);
            global_mutex.unlock();
            return;
        }
        std::lock_guard<std::mutex> lock(m);
        writing = false;
        log_state("write_exit", worker);
        cv.notify_all();
    }

    const bool use_rw;


    std::vector<Result> rows;
    int completed = 0;
    int accepted = 0;


    std::mutex global_mutex;


    std::mutex m;
    std::condition_variable cv;


    int active_readers = 0;
    int waiting_writers = 0;
    bool writing = false;

    Logger& logger;
};
