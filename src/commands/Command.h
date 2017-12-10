
#include "../CommandManager.h"

class Command {
public:
  Command(CommandManager *owner) { this->owner = owner; }
  ~Command() = default;
  virtual void execute() = 0;

private:
  CommandManager *owner;
};
