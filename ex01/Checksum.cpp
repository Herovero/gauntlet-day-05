#include "Checksum.hpp"
#include <iostream>

unsigned Checksum::of(const std::string& packed) {
    unsigned sum = 0;
    for (char c : packed) {
        sum += static_cast<unsigned>(c);
    }
    
    std::cout << "checksum  -> 0x" << std::hex << std::uppercase << sum << std::dec << std::nouppercase << '\n';
    return sum;
}