#include "QuakeAssistController.h"
#include <iostream>
#include <sstream>

QuakeAssistController::QuakeAssistController()
    : teams(nullptr),
      teamCount(0),
      supplyQueue(4),
      rescueQueue(4) {
}

QuakeAssistController::~QuakeAssistController() {
    delete[] teams;
}

bool QuakeAssistController::parseAndExecute(const std::string& line) {
    // Parse a single command line and dispatch to the proper handler
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) {
        return true; // ignore empty lines
    }

    if (cmd == "INIT_TEAMS") {
        int numTeams;
        iss >> numTeams;
        handleInitTeams(numTeams);
    } else if (cmd == "SET_TEAM_CAPACITY") {
        int teamId, capacity;
        iss >> teamId >> capacity;
        handleSetTeamCapacity(teamId, capacity);
    } else if (cmd == "ADD_SUPPLY") {
        std::string id, city, supplyType;
        int amount, emergencyLevel;
        iss >> id >> city >> supplyType >> amount >> emergencyLevel;
        handleAddSupply(id, city, supplyType, amount, emergencyLevel);
    } else if (cmd == "ADD_RESCUE") {
        std::string id, city, risk;
        int numPeople, emergencyLevel;
        iss >> id >> city >> numPeople >> risk >> emergencyLevel;
        handleAddRescue(id, city, numPeople, risk, emergencyLevel);
    } else if (cmd == "REMOVE_REQUEST") {
        std::string id;
        iss >> id;
        handleRemoveRequest(id);
    } else if (cmd == "HANDLE_EMERGENCY") {
        int teamId, k;
        iss >> teamId >> k;
        handleHandleEmergency(teamId, k);
    } else if (cmd == "DISPATCH_TEAM") {
        int teamId;
        iss >> teamId;
        handleDispatchTeam(teamId);
    } else if (cmd == "PRINT_QUEUES") {
        printQueues();
    } else if (cmd == "PRINT_TEAM") {
        int teamId;
        iss >> teamId;
        printTeam(teamId);
    } else if (cmd == "CLEAR") {
        // Reset system state but keep processing further commands
        clear();
        std::cout << "System cleared." << std::endl;
    } else {
        // Unknown command format as in the example output
        std::cout << "Error: Unknown command '" << cmd << "'." << std::endl;
    }

    return true;
}

bool QuakeAssistController::initializeTeams(int numTeams) {
    // Allocate a new array of teams with sequential ids
    delete[] teams;
    teams = nullptr;
    teamCount = 0;

    if (numTeams <= 0) {
        return false;
    }

    teams = new Team[numTeams];
    teamCount = numTeams;

    for (int i = 0; i < teamCount; ++i) {
        teams[i].setId(i);
    }

    return true;
}

int QuakeAssistController::findTeamIndexById(int teamId) const {
    // Linear search for a team with the given id
    for (int i = 0; i < teamCount; ++i) {
        if (teams[i].getId() == teamId) {
            return i;
        }
    }
    return -1;
}

bool QuakeAssistController::handleSetTeamCapacity(int teamId, int capacity) {
    // Configure maxLoadCapacity for the given team
    int idx = findTeamIndexById(teamId);
    if (idx == -1) {
        return false;
    }

    teams[idx].setMaxLoadCapacity(capacity);
    std::cout << "Team " << teamId << " capacity set to " << capacity << "." << std::endl;
    return true;
}

bool QuakeAssistController::handleAddSupply(const std::string& id,
                                            const std::string& cityStr,
                                            const std::string& supplyTypeStr,
                                            int amount,
                                            int emergencyLevel) {
    // Create a SUPPLY request and enqueue it
    Request req(id, cityStr, supplyTypeStr, amount, emergencyLevel);
    supplyQueue.enqueue(req);
    std::cout << "Request " << id << " added to SUPPLY queue." << std::endl;
    return true;
}

bool QuakeAssistController::handleAddRescue(const std::string& id,
                                            const std::string& cityStr,
                                            int numPeople,
                                            const std::string& riskStr,
                                            int emergencyLevel) {
    // Create a RESCUE request and enqueue it
    Request req(id, cityStr, numPeople, riskStr, emergencyLevel);
    rescueQueue.enqueue(req);
    std::cout << "Request " << id << " added to RESCUE queue." << std::endl;
    return true;
}

bool QuakeAssistController::handleRemoveRequest(const std::string& id) {
    // Try removing from SUPPLY first, then from RESCUE
    if (supplyQueue.removeById(id) || rescueQueue.removeById(id)) {
        std::cout << "Request " << id << " removed from queues." << std::endl;
        return true;
    }

    std::cout << "Error: Request " << id << " not found." << std::endl;
    return true;
}

bool QuakeAssistController::handleHandleEmergency(int teamId, int k) {
    // Assign up to k most emergent requests to the given team
    int teamIdx = findTeamIndexById(teamId);
    if (teamIdx == -1) {
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return true;
    }

    Team& team = teams[teamIdx];
    int totalAssigned = 0;
    int numSupplyAssigned = 0;
    int numRescueAssigned = 0;

    for (int step = 0; step < k; ++step) {
        bool supplyAvailable = !supplyQueue.isEmpty();
        bool rescueAvailable = !rescueQueue.isEmpty();

        if (!supplyAvailable && !rescueAvailable) {
            // No more requests to assign
            break;
        }

        Request supplyFront;
        Request rescueFront;
        bool haveSupply = false;
        bool haveRescue = false;

        if (supplyAvailable && supplyQueue.peek(supplyFront)) {
            haveSupply = true;
        }
        if (rescueAvailable && rescueQueue.peek(rescueFront)) {
            haveRescue = true;
        }

        // Decide which request to take based on emergencyScore
        bool chooseSupply = false;
        bool chooseRescue = false;

        if (haveSupply && haveRescue) {
            int sScore = supplyFront.computeEmergencyScore();
            int rScore = rescueFront.computeEmergencyScore();

            if (sScore > rScore) {
                chooseSupply = true;
            } else if (rScore > sScore) {
                chooseRescue = true;
            } else {
                // Tie: RESCUE takes priority
                chooseRescue = true;
            }
        } else if (haveSupply) {
            chooseSupply = true;
        } else if (haveRescue) {
            chooseRescue = true;
        }

        Request chosen;
        bool fromSupply = false;

        if (chooseSupply) {
            chosen = supplyFront;
            fromSupply = true;
        } else if (chooseRescue) {
            chosen = rescueFront;
            fromSupply = false;
        } else {
            // Should not happen, but break safely
            break;
        }

        // Try to assign the chosen request to the team
        if (!team.tryAssignRequest(chosen)) {
            std::cout << "Overload on Team " << teamId << ": rolling back mission." << std::endl;
            team.rollbackMission(supplyQueue, rescueQueue);
            return true;
        }

        // Remove the request from the corresponding queue after successful assignment
        Request dummy;
        if (fromSupply) {
            supplyQueue.dequeue(dummy);
            ++numSupplyAssigned;
        } else {
            rescueQueue.dequeue(dummy);
            ++numRescueAssigned;
        }

        ++totalAssigned;
    }

    if (totalAssigned > 0) {
        int totalWorkload = team.getCurrentWorkload();
        std::cout << "Team " << teamId << " assigned " << totalAssigned
                  << " requests (" << numSupplyAssigned << " SUPPLY, "
                  << numRescueAssigned << " RESCUE), total workload "
                  << totalWorkload << "." << std::endl;
    }

    return true;
}

bool QuakeAssistController::handleDispatchTeam(int teamId) {
    int idx = findTeamIndexById(teamId);
    if (idx == -1) {
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return true;
    }
    Team& t = teams[idx];
    if (!t.hasActiveMission()) {
        std::cout << "Error: Team " << teamId << " has no active mission." << std::endl;
        return true;
    }
    int workload = t.getCurrentWorkload();
    std::cout << "Team " << teamId << " dispatched with workload " << workload << "." << std::endl;
    t.clearMission();
    return true;
}

void QuakeAssistController::printQueues() const {
    // Print both SUPPLY and RESCUE queues in FIFO order
    std::cout << "SUPPLY QUEUE:" << std::endl;
    {
        Request* data = supplyQueue.getData();
        int cap = supplyQueue.getCapacity();
        int frontIdx = supplyQueue.getFrontIndex();
        int cnt = supplyQueue.getCount();

        for (int i = 0; i < cnt; ++i) {
            int idx = (frontIdx + i) % cap;
            const Request& r = data[idx];
            std::cout << r.getId() << " "
                      << r.getCity() << " "
                      << r.getSupplyType() << " "
                      << r.getAmount() << " "
                      << r.getEmergencyLevel() << std::endl;
        }
    }

    std::cout << "RESCUE QUEUE:" << std::endl;
    {
        Request* data = rescueQueue.getData();
        int cap = rescueQueue.getCapacity();
        int frontIdx = rescueQueue.getFrontIndex();
        int cnt = rescueQueue.getCount();

        for (int i = 0; i < cnt; ++i) {
            int idx = (frontIdx + i) % cap;
            const Request& r = data[idx];
            std::cout << r.getId() << " "
                      << r.getCity() << " "
                      << r.getNumPeople() << " "
                      << r.getRisk() << " "
                      << r.getEmergencyLevel() << std::endl;
        }
    }
}

void QuakeAssistController::printTeam(int teamId) const {
    // Print the mission stack of a specific team from top to bottom
    std::cout << "TEAM " << teamId << " STACK:" << std::endl;

    int idx = findTeamIndexById(teamId);
    if (idx == -1) {
        return;
    }

    const MissionStack& ms = teams[idx].getMissionStack();
    Request* data = ms.getData();
    int topIdx = ms.getTopIndex();

    for (int i = topIdx; i >= 0; --i) {
        const Request& r = data[i];
        if (r.getType() == "SUPPLY") {
            std::cout << r.getId() << " "
                      << r.getCity() << " "
                      << r.getSupplyType() << " "
                      << r.getAmount() << " "
                      << r.getEmergencyLevel() << std::endl;
        } else { // RESCUE
            std::cout << r.getId() << " "
                      << r.getCity() << " "
                      << r.getNumPeople() << " "
                      << r.getRisk() << " "
                      << r.getEmergencyLevel() << std::endl;
        }
    }
}

void QuakeAssistController::clear() {
    // Reset queues and all teams' missions
    supplyQueue.clear();
    rescueQueue.clear();

    for (int i = 0; i < teamCount; ++i) {
        teams[i].clearMission();
    }
}

bool QuakeAssistController::handleInitTeams(int numTeams) {
    // Initialize teams array and print confirmation
    if (!initializeTeams(numTeams)) {
        return false;
    }
    std::cout << "Initialized " << numTeams << " teams." << std::endl;
    return true;
}
