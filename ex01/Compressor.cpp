#include "Compressor.hpp"
#include <iostream>

std::string Compressor::compress(const std::string& text) {
    std::string packed = "";
    size_t p1 = text.find("level=");
    size_t p2 = text.find(";hp=");
    
    if (p1 != std::string::npos && p2 != std::string::npos) {
        packed += text.substr(p1 + 6, p2 - (p1 + 6));
        packed += ";";
        packed += text.substr(p2 + 4);
    }
    
    std::cout << "compress  -> " << packed << " (" << text.length() << " -> " << packed.length() << " bytes)\n";
    return packed;
}