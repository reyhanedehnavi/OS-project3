#pragma once
#include <mutex>
#include <queue>
#include <semaphore>

#include "input.h"
#include "logger.h"


class BoundedQueue {
public:
    BoundedQueue(int capacity, Logger& logger)
        : empty_slots(capacity), full_slots(0), logger(logger) {}

    
    void push(const Job& job, int thread) {
        empty_slots.acquire();        
        {
            std::lock_guard<std::mutex> lock(m);
            items.push(job);
            logger.log("enqueue", job.id, thread, items.size());
        }
        full_slots.release();         
    }

    
    
    Job pop(int thread, double& dequeue_ms) {
        full_slots.acquire();         
        Job job;
        {
            std::lock_guard<std::mutex> lock(m);
            job = items.front();
            items.pop();
            dequeue_ms = logger.log("dequeue", job.id, thread, items.size());
        }
        empty_slots.release();        
        return job;
    }

private:
    std::queue<Job> items;
    std::mutex m;                               
    std::counting_semaphore<> empty_slots;      
    std::counting_semaphore<> full_slots;       
    Logger& logger;
};
