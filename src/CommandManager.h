#include <vector>

#include "CommandList.h"

class CommandManager {
public:
    CommandManager() {}

private:
    std::unique_ptr<CommandList[]> cmdLists;
};
