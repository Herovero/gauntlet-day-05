#include <iostream>
#include <vector>
#include <memory>
#include "Entity.hpp"
#include "Orc.hpp"
#include "Bat.hpp"
#include "Boss.hpp"
#include "DescribeVisitor.hpp"
#include "TotalHpVisitor.hpp"

int main() {
    std::vector<std::unique_ptr<Entity>> entities;
    
    entities.push_back(std::unique_ptr<Entity>(new Orc()));
    entities.push_back(std::unique_ptr<Entity>(new Bat()));
    entities.push_back(std::unique_ptr<Entity>(new Boss()));

    std::cout << "-- describe --\n";
    DescribeVisitor describe;
    for (auto& e : entities) {
        e->accept(describe);
    }

    std::cout << "-- total hp --\n";
    TotalHpVisitor totalHp;
    for (auto& e : entities) {
        e->accept(totalHp);
    }
    std::cout << totalHp.total << '\n';

    return 0;
}