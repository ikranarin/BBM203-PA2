#include "Team.h"

Team::Team()
    : teamID(-1),
      maxLoadCapacity(0),
      currentWorkload(0),
      missionStack(4) {
}

Team::Team(int id, int maxLoad)
    : teamID(id),
      maxLoadCapacity(maxLoad),
      currentWorkload(0),
      missionStack(4) {
}

int Team::getId() const {
    return teamID;
}

int Team::getMaxLoadCapacity() const {
    return maxLoadCapacity;
}

int Team::getCurrentWorkload() const {
    return currentWorkload;
}

void Team::setId(int id) {
    teamID = id;
}

void Team::setMaxLoadCapacity(int maxLoad) {
    maxLoadCapacity = maxLoad;
}

bool Team::hasActiveMission() const {
    return !missionStack.isEmpty();
}

bool Team::tryAssignRequest(const Request& req) {
    // Compute how much workload this request would add
    int additional = req.computeWorkloadContribution();
    int newWorkload = currentWorkload + additional;

    // If adding this request exceeds capacity, reject it
    if (newWorkload > maxLoadCapacity) {
        return false;
    }

    // Otherwise push it onto the mission stack and update workload
    if (!missionStack.push(req)) {
        return false; // push failed due to allocation issues
    }

    currentWorkload = newWorkload;
    return true;
}

void Team::rollbackMission(RequestQueue& supplyQueue, RequestQueue& rescueQueue) {
    // Use temporary stacks to restore per-type order when re-enqueuing
    MissionStack tempSupply;
    MissionStack tempRescue;

    Request req;
    // Pop all assigned requests and distribute them by type
    while (!missionStack.isEmpty()) {
        missionStack.pop(req);
        if (req.getType() == "SUPPLY") {
            tempSupply.push(req);
        } else {
            tempRescue.push(req);
        }
    }

    // Re-enqueue SUPPLY requests in original assignment order
    while (!tempSupply.isEmpty()) {
        tempSupply.pop(req);
        supplyQueue.enqueue(req);
    }

    // Re-enqueue RESCUE requests in original assignment order
    while (!tempRescue.isEmpty()) {
        tempRescue.pop(req);
        rescueQueue.enqueue(req);
    }

    // Reset mission state for this team
    currentWorkload = 0;
    missionStack.clear();
}

void Team::clearMission() {
    missionStack.clear();
    currentWorkload = 0;
}

const MissionStack& Team::getMissionStack() const {
    return missionStack;
}
