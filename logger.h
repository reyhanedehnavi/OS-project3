#pragma once
#include <chrono>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <string>
#include <vector>


class Logger {
public:
    Logger() : start(std::chrono::steady_clock::now()) {}

    
    double now() const {
        std::chrono::duration<double, std::milli> d = std::chrono::steady_clock::now() - start;
        return d.count();
    }

    
    double log(const char* event, int id, int thread, int a = 0, int b = 0, int c = 0) {
        std::lock_guard<std::mutex> lock(m);
        double time = now();   
        events.push_back({time, event, id, thread, a, b, c});
        return time;
    }

    
    bool write(const std::string& path) const {
        std::ofstream file(path);
        file << std::fixed << std::setprecision(3);
        file << "time_ms,event,id,thread,a,b,c\n";
        for (const Event& e : events) {
            file << e.time << ',' << e.event << ',' << e.id << ',' << e.thread << ','
                 << e.a << ',' << e.b << ',' << e.c << '\n';
        }
        file.flush();   
    return static_cast<bool>(file);
    }

private:
    struct Event {
        double time;
        const char* event;
        int id, thread, a, b, c;
    };

    const std::chrono::steady_clock::time_point start;
    std::vector<Event> events;
    std::mutex m;
};
