#include "config.h"

#include <charconv>
#include <iostream>


static bool to_int(const std::string& text, int& value) {
    const char* end = text.data() + text.size();
    auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc() && result.ptr == end;
}


static bool set_number(const std::string& name, const std::string& text,
                       int min_value, int& target) {
    if (!to_int(text, target) || target < min_value) {
        std::cerr << "error: bad value for " << name << ": " << text << std::endl;
        return false;
    }
    return true;
}

bool parse_args(int argc, char* argv[], Config& config) {
    
    for (int i = 1; i < argc; i += 2) {
        std::string name = argv[i];
        if (i + 1 >= argc) {
            std::cerr << "error: missing value for " << name << std::endl;
            return false;
        }
        std::string value = argv[i + 1];
        bool ok = true;

        if (name == "--input") config.input = value;
        else if (name == "--out") config.out = value;
        else if (name == "--mode") {
            config.mode = value;
            ok = (value == "slots" || value == "multi");
        }
        else if (name == "--board") {
            config.board = value;
            ok = (value == "global" || value == "rw");
        }
        
        else if (name == "--producers") ok = set_number(name, value, 1, config.producers);
        else if (name == "--workers") ok = set_number(name, value, 1, config.workers);
        else if (name == "--queue") ok = set_number(name, value, 1, config.queue);
        else if (name == "--slots") ok = set_number(name, value, 1, config.slots);
        else if (name == "--cpu") ok = set_number(name, value, 1, config.cpu);
        else if (name == "--mem") ok = set_number(name, value, 1, config.mem);
        
        else if (name == "--readers") ok = set_number(name, value, 0, config.readers);
        else if (name == "--read-ms") ok = set_number(name, value, 0, config.read_ms);
        else if (name == "--gpu") ok = set_number(name, value, 0, config.gpu);
        else ok = false;

        if (!ok) {
            std::cerr << "error: bad option: " << name << " " << value << std::endl;
            return false;
        }
    }
    return true;
}
