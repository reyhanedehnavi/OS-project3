#include <iostream>
#include <string>

#include "counter.h"

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "counter") {
        run_counter();
        return 0;
    }
    std::cerr << "usage: ./minijudge counter" << std::endl;
    return 1;
}
