#include "Writer.hpp"
#include <iostream>
#include <fstream>

void Writer::write(const std::string& path, const std::string& packed, unsigned sum) {
    std::cout << "write     -> " << path << " (" << packed.length() << " bytes)\n";
    
    std::ofstream out(path);
    if (out.is_open()) {
        out << packed << sum;
    }
}