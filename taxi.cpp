#include "taxi.h"

#include <iostream>

Colleague::Colleague(std::string name, ITaxiDispatcher &dispatcher)
: name(name), dispatcher(&dispatcher) {};
const std::string& Colleague::getName() const {
    return name;
}
Status Colleague::getStatus() const {
    return status;
}
void Passenger::callTaxi(const std::string& destination) {
    dispatcher->requestRide(this, destination);
}
void Passenger::onTaxiAssigned(const std::string& getName, const std::string& carModel) {
    status = Status::Busy;
    std::cout << "Taxi assigned: " << getName << " " << carModel << std::endl;
}
void Passenger::startWaiting() {
    status = Status::Waiting;
}
void Passenger::onRideCompleted() {
    status = Status::Available;
}
Driver::Driver(std::string name, std::string carModel, double rating, ITaxiDispatcher &dispatcher)
: Colleague(name, dispatcher),carModel(carModel),rating(rating) {}
const std::string &Driver::getCarModel() const {
    return carModel;
}
double Driver::getRating() const {
    return rating;
}
void Driver::acceptRide(const std::string &passengerName, const std::string &destination) {
    status = Status::Busy;
    std::cout << "Ride accepted: " << name << " (rating " << rating << ") accepted ride: "
    << passengerName << " to " << destination << std::endl;
}
void Driver::markFree() {
    status = Status::Available;
}

void Driver::finishOrder() {
    dispatcher->completeRide(this);
}
void TaxiCentralDispatcher::registerDriver(Driver &driver) {
    for (Driver* registeredDriver : lDrivers) {
        if (registeredDriver == &driver) {
            return;
        }
    }
    lDrivers.push_back(&driver);
    notifyDriverFree(&driver);
}

void TaxiCentralDispatcher::requestRide(class Passenger* passenger,const std::string& destination) {
    if (passenger == nullptr || passenger->getStatus() != Status::Available) {
        return;
    }
    std::cout << passenger->getName() << " called Taxi to " << destination << std::endl;
    lWaiting.push({passenger, destination});
    passenger->startWaiting();
    assignWaitingRides();
    if (passenger->getStatus() == Status::Waiting) {
        std::cout << passenger->getName() << " is waiting for a taxi\n";
    }
}
void TaxiCentralDispatcher::notifyDriverFree(class Driver* driver) {
    if (driver != nullptr && driver->getStatus() == Status::Available) {
        assignWaitingRides();
    }
}
void TaxiCentralDispatcher::completeRide(class Driver* driver) {
    const auto ride = lActiveRides.find(driver);
    if (ride == lActiveRides.end()) {
        return;
    }
    Passenger* passenger = ride->second;
    lActiveRides.erase(ride);
    passenger->onRideCompleted();
    driver->markFree();
    std::cout << "Ride with " << passenger->getName() << " completed. Driver: "
    << driver->getName() << std::endl;
    notifyDriverFree(driver);
}
Driver* TaxiCentralDispatcher::bestFreeDriver() const {
    Driver* bestFreeDriver = nullptr;
    for (Driver* driver : lDrivers) {
        if (driver->getStatus() == Status::Available &&
            (bestFreeDriver == nullptr || driver->getRating() > bestFreeDriver->getRating())) {
            bestFreeDriver = driver;
        }
    }
    return bestFreeDriver;
}
void TaxiCentralDispatcher::assignWaitingRides() {
    while (!lWaiting.empty()) {
        Driver* driver = bestFreeDriver();
        if (driver == nullptr ) {return;}
        const strctRideRequest& request = lWaiting.front();
        Passenger* passenger = request.passenger;
        lActiveRides.emplace(driver, passenger);
        driver->acceptRide(passenger->getName(), request.destination);
        passenger->onTaxiAssigned(driver->getName(), driver->getCarModel());
        lWaiting.pop();
    }
}





