#pragma once
#include <string>

struct Visitor;

class Entity {
public:
    virtual std::string describe() const = 0;
    virtual void accept(Visitor& v) = 0;
    virtual ~Entity() = default;
};