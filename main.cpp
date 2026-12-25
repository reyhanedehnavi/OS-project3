#include <iostream>
#include <string>

#include "config.h"
#include "counter.h"

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "counter") {
        run_counter();
        return 0;
    }

    Config config;
    if (!parse_args(argc, argv, config)) return 1;
    return 0;
}
