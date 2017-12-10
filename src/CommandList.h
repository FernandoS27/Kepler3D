#pragma once

#include <vector>

class Command;
class CommandManager;

constexpr uint32_t COMMAND_LIST_SIZE = 8192;

class CommandList {
public:
    CommandList() {
        amplifyer = 1;
        startIndex = COMMAND_LIST_SIZE / 2 - 1;
        endIndex = COMMAND_LIST_SIZE / 2;
        queueQuarter = 0;
        stackQuarter = 0;
        amplify();
    }

    void queue(std::unique_ptr<Command> cmd) {
        list[COMMAND_LIST_SIZE * (amplifyer + 1) + startIndex + COMMAND_LIST_SIZE * queueQuarter] =
            std::move(cmd);

        if (startIndex != 0) {
            endIndex--;
            amplify();
        }
    }

private:
    std::vector<std::unique_ptr<Command>> list;
    uint32_t startQuarter;
    uint32_t endQuarter;
    uint32_t startIndex;
    uint32_t endIndex;
    uint32_t amplifyer;
    CommandManager* owner;

    void amplify() {
        list.reserve(COMMAND_LIST_SIZE * (amplifyer++));
    }
};
