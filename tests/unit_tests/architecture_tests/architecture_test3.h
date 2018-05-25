#include <cmath>
#include <cstdlib>
#include <random>

#include "Architecture/Architecture.h"

namespace Architecture3 {

class Dependency : public Kepler3D::Requirement {
public:
    static const Dependency Section1;
    static const Dependency Section2;
    static const Dependency Section3;
    static const Dependency Section4;
    static const Dependency Section5;
};

const Dependency Dependency::Section1;
const Dependency Dependency::Section2;
const Dependency Dependency::Section3;
const Dependency Dependency::Section4;
const Dependency Dependency::Section5;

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
class Command4;
class Command5;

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
        orders->push_back(1);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

class Command2 : public Kepler3D::Command {
public:
    Command2(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::None}, {Dependency::Section4}) {
        this->orders = orders;
    }
    ~Command2() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(2);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

class Command3 : public Kepler3D::Command {
public:
    Command3(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::Section1}, {Dependency::Section2}) {
        this->orders = orders;
    }
    ~Command3() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(3);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

class Command4 : public Kepler3D::Command {
public:
    Command4(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::Section2}, {Dependency::Section3}) {
        this->orders = orders;
    }
    ~Command4() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(4);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

class Command5 : public Kepler3D::Command {
public:
    Command5(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::Section3}, {Dependency::Section4}) {
        this->orders = orders;
    }
    ~Command5() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(5);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

class Command6 : public Kepler3D::Command {
public:
    Command6(Kepler3D::Engine* owner, uint32_t priority, std::list<Kepler3D::u32>* orders)
        : Command(owner, priority, {Dependency::Section4}) {
        this->orders = orders;
    }
    ~Command6() = default;

    void execute() {
        randomWork();
        safeLock.lock();
        orders->push_back(6);
        safeLock.unlock();
    }

    std::list<Kepler3D::u32>* orders;
};

/*
//    1        2
//    |       /
//    3      /
//    |     /
//    4    /
//    |   /
//    5  /
//    | /
//    6
*/

TEST_CASE("Mixed Priority Test", "[Architecture]") {
    Kepler3D::Engine mainEngine;
    Kepler3D::Scheduler* schedule = mainEngine.getScheduler();

    schedule->init();

    Kepler3D::u32 c1 = 9, c2 = 30, c3 = 16, c4 = 18, c5 = 5, c6 = 9;

    std::list<Kepler3D::u32>* results = new std::list<Kepler3D::u32>();
    Kepler3D::u32 work = 0;

    for (Kepler3D::u32 i = 0; i < c2; i++) {
        schedule->queue(std::make_unique<Command2>(&mainEngine, 10, results));
        work++;
    }

    for (Kepler3D::u32 i = 0; i < c1; i++) {
        schedule->queue(std::make_unique<Command1>(&mainEngine, 50, results));
        work++;
    }

    for (Kepler3D::u32 i = 0; i < c3; i++) {
        schedule->queue(std::make_unique<Command3>(&mainEngine, 50, results));
        work++;
    }

    for (Kepler3D::u32 i = 0; i < c4; i++) {
        schedule->queue(std::make_unique<Command4>(&mainEngine, 50, results));
        work++;
    }

    for (Kepler3D::u32 i = 0; i < c5; i++) {
        schedule->queue(std::make_unique<Command5>(&mainEngine, 50, results));
        work++;
    }

    for (Kepler3D::u32 i = 0; i < c6; i++) {
        schedule->queue(std::make_unique<Command6>(&mainEngine, 50, results));
        work++;
    }

    schedule->run();

    Kepler3D::u32 counts[7] = {0, 0, 0, 0, 0, 0, 0};
    for (Kepler3D::u32 i : *results)
        counts[i]++;

    bool threeseen = false;
    bool fourseen = false;
    bool fiveseen = false;
    bool sixseen = false;
    bool ordered = true;

    std::cout << "Mixed Priority Test:" << std::endl;
    std::cout << "{ ";
    for (Kepler3D::u32 i : *results) {
        threeseen = threeseen | (i == 3);
        fourseen = fourseen | (i == 4);
        fiveseen = fiveseen | (i == 5);
        sixseen = sixseen | (i == 6);
        ordered = ordered & ((!threeseen) | (i != 1))
          & ((!fourseen) | ((i != 1) & (i != 3)))
          & ((!fiveseen) | ((i != 1) & (i != 3) & (i != 4)))
          & ((!sixseen) | (i == 6));
        std::cout << i << ", ";
    }
    std::cout << "}" << std::endl << std::endl;

    REQUIRE(ordered == true);
    REQUIRE(counts[1] == c1);
    REQUIRE(counts[2] == c2);
    REQUIRE(counts[3] == c3);
    REQUIRE(counts[4] == c4);
    REQUIRE(counts[5] == c5);
    REQUIRE(counts[6] == c6);
    REQUIRE(results->size() == work);

    delete results;
    schedule->kill();
}

} // namespace Architecture3
