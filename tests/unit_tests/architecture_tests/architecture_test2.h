#include <cmath>
#include <cstdlib>
#include <random>

#include "Architecture/Architecture.h"

namespace Architecture2 {

class Dependency : public Kepler3D::Requirement {
public:
    static const Dependency Section1;
    static const Dependency Section2;
    static const Dependency Section3;
};

const Dependency Dependency::Section1;
const Dependency Dependency::Section2;
const Dependency Dependency::Section3;

#pragma GCC push_options
#pragma GCC optimize("O0")

std::random_device rd;  //Will be used to obtain a seed for the random number engine
std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()

void randomWork() {
    std::uniform_int_distribution<> dis(5000, 100000);
    volatile Kepler3D::u32 whatever = dis(gen);
    for (Kepler3D::u32 i = 0; i < whatever; i++) {
        volatile Kepler3D::f32 hello = 6.f * (Kepler3D::f32)i + std::sqrt((Kepler3D::f32)i * 10.f);
        volatile Kepler3D::f64 blowjob = 78.f * std::cos(i / 200.f);
    }
}

#pragma GCC pop_options

class Command1;
class Command2;
class Command3;

static SpinLock safeLock;

class Command1 : public Kepler3D::Command {
public:
    Command1(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::None}, {Dependency::Section1}) {
        this->orders = orders;
    }
    ~Command1() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(1000);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

class Command2 : public Kepler3D::Command {
public:
    Command2(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders, Kepler3D::u32 recursiveFactor)
        : Command(owner, priority, {Dependency::Section1}, {Dependency::Section2}) {
        this->orders = orders;
        this->recursiveFactor = recursiveFactor;
    }
    ~Command2() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(2000 + recursiveFactor);
        safeLock.unlock();
        if (recursiveFactor > 1) {
          Kepler3D::Scheduler* schedule = owner->getScheduler();
          schedule->queue(std::make_unique<Command2>(owner,priority,orders, recursiveFactor / 2));
          schedule->queue(std::make_unique<Command2>(owner,priority,orders, recursiveFactor / 2));
        }
    }

    std::list<Kepler3D::u32>* orders;
    Kepler3D::u32 recursiveFactor;
};

class Command3 : public Kepler3D::Command {
public:
    Command3(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::Section2}) {
        this->orders = orders;
    }
    ~Command3() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(3000);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

/*
//    1
//    |
//    2
//   /\
//  2  2
// /\ /\
// 2 2 2 2
// \/ \/
//   3
*/

TEST_CASE("Recursive Commands", "[Architecture]") {
    Kepler3D::Engine mainEngine;
    Kepler3D::Scheduler* schedule = mainEngine.getScheduler();

    schedule->init();

    Kepler3D::u32 c1 = 2, c2 = 2, c3 = 6;

    std::list<Kepler3D::u32>* results = new std::list<Kepler3D::u32>();
    Kepler3D::u32 work = 0;
    for (Kepler3D::u32 i = 0; i < c1; i++) {
        schedule->queue(std::make_unique<Command1>(&mainEngine, 50, results));
        work++;
    }

    for (Kepler3D::u32 i = 0; i < c2; i++) {
        schedule->queue(std::make_unique<Command2>(&mainEngine, 50, results, 32));
        work+= 32*2 - 1;
    }

    for (Kepler3D::u32 i = 0; i < c3; i++) {
        schedule->queue(std::make_unique<Command3>(&mainEngine, 60, results));
        work++;
    }

    schedule->run();

    Kepler3D::u32 counts[6] = {0, 0, 0, 0, 0, 0};
    for (Kepler3D::u32 i : *results)
        counts[i]++;

    bool threeseen = false;
    bool twoseen = false;
    bool ordered = true;

    std::cout << "Recursive Test:" << std::endl;
    std::cout << "{ ";
    for (Kepler3D::u32 i : *results) {
        threeseen = threeseen | (i == 3);
        twoseen = twoseen | (i == 2);
        ordered = ordered & ((!threeseen) | ((i != 1) & (i != 2))) & ((!twoseen) | (i != 1));
        std::cout << i << ", ";
    }
    std::cout << "}" << std::endl << std::endl;

    REQUIRE(ordered == true);
    REQUIRE(results->size() == work);

    delete results;
    schedule->kill();
}

} // namespace Architecture1
