#pragma once
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

enum class Status {Available, Busy, Waiting};

class ITaxiDispatcher {
public:
    virtual void requestRide(class Passenger* passenger,const std::string& destination) = 0;
    virtual void notifyDriverFree(class Driver* driver) =0;
    virtual void completeRide(class Driver* driver) =0;

    virtual ~ITaxiDispatcher() = default;
};
class Colleague {
public:
    Colleague(std::string name, ITaxiDispatcher& dispatcher);
    const std::string& getName() const;
    Status getStatus() const;
    protected:
    std::string name;
    ITaxiDispatcher* dispatcher;
    Status status = Status::Available;
};
class Passenger : public Colleague {
public:
    using Colleague::Colleague;

    void callTaxi(const std::string& destination);
    void onTaxiAssigned(const std::string& getName, const std::string& carModel);
    void startWaiting();
    void onRideCompleted();
};
class Driver : public Colleague {
public:
    Driver(std::string name, std::string carModel, double rating,
           ITaxiDispatcher& dispatcher);

    const std::string& getCarModel() const;
    double getRating() const;
    void acceptRide(const std::string& passengerName,
                    const std::string& destination);
    void finishOrder();
    void markFree();
private:
    std::string carModel;
    double rating;
};
class TaxiCentralDispatcher : public ITaxiDispatcher {
    public:
    void registerDriver(Driver& driver);
    void requestRide(class Passenger* passenger,const std::string& destination) override;
    void notifyDriverFree(class Driver* driver) override;
    void completeRide(class Driver* driver) override;
private:
    struct strctRideRequest {
        Passenger* passenger;
        std::string destination;
    };
    Driver* bestFreeDriver() const;
    void assignWaitingRides();
    std::vector<Driver*> lDrivers;
    std::queue<strctRideRequest> lWaiting;
    std::unordered_map<Driver*, Passenger*> lActiveRides;

};