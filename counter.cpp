#include "counter.h"

#include <atomic>
#include <barrier>
#include <iostream>
#include <mutex>
#include <thread>

const int ITERATIONS = 1000;


int broken_counter() {
    std::atomic<int> counter = 0;
    std::barrier sync(2);

    auto work = [&]() {
        for (int i = 0; i < ITERATIONS; i++) {
            int value = counter.load();
            sync.arrive_and_wait();   
            counter.store(value + 1);
            sync.arrive_and_wait();   
        }
    };

    std::thread t1(work);
    std::thread t2(work);
    t1.join();
    t2.join();
    return counter;
}


int fixed_counter() {
    int counter = 0;
    std::mutex m;

    auto work = [&]() {
        for (int i = 0; i < ITERATIONS; i++) {
            std::lock_guard<std::mutex> lock(m);   
            counter++;
        }                                          
    };

    std::thread t1(work);
    std::thread t2(work);
    t1.join();
    t2.join();
    return counter;
}


int fetch_add_counter() {
    std::atomic<int> counter = 0;

    auto work = [&]() {
        for (int i = 0; i < ITERATIONS; i++) {
            counter.fetch_add(1);
        }
    };

    std::thread t1(work);
    std::thread t2(work);
    t1.join();
    t2.join();
    return counter;
}

void run_counter() {
    int broken = broken_counter();
    int fixed = fixed_counter();
    int atomic_result = fetch_add_counter();

    std::cout << "Expected=" << 2 * ITERATIONS
              << " Broken=" << broken
              << " Fixed=" << fixed
              << " FetchAdd=" << atomic_result << std::endl;
}
