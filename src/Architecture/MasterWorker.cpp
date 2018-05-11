#include "Architecture/MasterWorker.h"
#include "Architecture/Scheduler.h"

void MasterWorker::run() {
    while (!owner->idle()) {
        processPendingCommands();
        while (processCommands()) ;
        if (owner->canStop()) {
            owner->stop();
        }
    }
}
