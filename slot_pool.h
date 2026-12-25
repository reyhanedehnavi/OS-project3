#pragma once
#include <mutex>
#include <semaphore>

#include "logger.h"


class SlotPool {
public:
    SlotPool(int count, Logger& logger) : free_slots(count), logger(logger) {}

    void acquire(int id, int worker) {
        free_slots.acquire();
        std::lock_guard<std::mutex> lock(m);
        active++;
        logger.log("slot_acquire", id, worker, active);
    }

    void release(int id, int worker) {
        {
            std::lock_guard<std::mutex> lock(m);
            active--;
            logger.log("slot_release", id, worker, active);
        }
        free_slots.release();
    }

private:
    std::counting_semaphore<> free_slots;
    std::mutex m;
    int active = 0;
    Logger& logger;
};
