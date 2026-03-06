#include "Request.h"

Request::Request()
    : id(""),
      type("SUPPLY"),
      city(""),
      supplyType("OTHER"),
      amount(0),
      numPeople(0),
      risk("LOW"),
      emergencyLevel(1) {
}

Request::Request(const std::string& id,
                 const std::string& city,
                 const std::string& supplyType,
                 int amount,
                 int emergencyLevel)
    : id(id),
      type("SUPPLY"),
      city(city),
      supplyType(supplyType),
      amount(amount),
      numPeople(0),
      risk("LOW"),
      emergencyLevel(emergencyLevel) {
}

Request::Request(const std::string& id,
                 const std::string& city,
                 int numPeople,
                 const std::string& risk,
                 int emergencyLevel)
    : id(id),
      type("RESCUE"),
      city(city),
      supplyType("OTHER"),
      amount(0),
      numPeople(numPeople),
      risk(risk),
      emergencyLevel(emergencyLevel) {
}

const std::string& Request::getType() const {
    return type;
}

const std::string& Request::getId() const {
    return id;
}

const std::string& Request::getCity() const {
    return city;
}

int Request::getEmergencyLevel() const {
    return emergencyLevel;
}

const std::string& Request::getSupplyType() const {
    return supplyType;
}

int Request::getAmount() const {
    return amount;
}

int Request::getNumPeople() const {
    return numPeople;
}

const std::string& Request::getRisk() const {
    return risk;
}

int Request::getRiskMultiplier() const {
    if (risk == "HIGH") return 3;
    if (risk == "MEDIUM") return 2;
    return 1; // LOW or anything else
}

int Request::computeEmergencyScore() const {
    // Compute emergency score for both SUPPLY and RESCUE requests
    int base = emergencyLevel * 10;

    if (type == "SUPPLY") {
        // SUPPLY rule: emergencyLevel * 10 + min(amount, 50)
        int cappedAmount = (amount > 50 ? 50 : amount);
        return base + cappedAmount;
    } else if (type == "RESCUE") {
        // RESCUE rule: emergencyLevel * 10 + numPeople * riskMultiplier
        return base + numPeople * getRiskMultiplier();
    }

    return 0;
}

int Request::computeWorkloadContribution() const {
    // Compute workload contribution according to request type
    if (type == "SUPPLY") {
        // SUPPLY workload = amount
        return amount;
    } else if (type == "RESCUE") {
        // RESCUE workload = numPeople * riskMultiplier
        return numPeople * getRiskMultiplier();
    }

    return 0;
}
