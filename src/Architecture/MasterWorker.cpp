#include "Architecture/MasterWorker.h"
#include "Architecture/Scheduler.h"

namespace Kepler3D {

void MasterWorker::run() {
    while (!owner->idle()) {
        processPendingCommands();
        while (processCommands()) ;
        if (owner->canStop()) {
            owner->stop();
        }
    }
}

} // Kepler3D
