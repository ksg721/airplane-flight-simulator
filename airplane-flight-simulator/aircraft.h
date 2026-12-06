 /**********************************************************************
 * Header File:
 *    AIRCRAFT
 * Summary:
 *    Store the physical properties of an aircraft supplied by the user.
 ************************************************************************/

#pragma once
#include <string>
using namespace std;

class Aircraft
{
private:
    double massKg;
    double maximumMassKg;
    double fuelMassKg;
    double fuelCapacityKg;
    double fuelFlowKgPerHour;
    double cruiseAirspeedKmh;
    double wingAreaM2;
    double liftCoefficient;
    double dragCoefficient;
    double maximumThrustN;
    double reserveFuelKg;

public:
    // constructor
    Aircraft(
        double massKg,
        double maximumMassKg,
        double fuelMassKg,
        double fuelCapacityKg,
        double fuelFlowKgPerHour,
        double cruiseAirspeedKmh,
        double wingAreaM2,
        double liftCoefficient,
        double dragCoefficient,
        double maximumThrustN,
        double reserveFuelKg);

    // getters
    double getMassKg() const;
    double getFuelMassKg() const;
    double getFuelFlowKgPerHour() const;
    double getCruiseAirspeedMps() const;
    double getWingAreaM2() const;
    double getLiftCoefficient() const;
    double getDragCoefficient() const;
    double getMaximumThrustN() const;
    double getReserveFuelKg() const;
    // physics calculations
    double getWeightForceN() const;
    double calculateLiftN(double airDensityKgPerM3) const;
    double calculateDragN(double airDensityKgPerM3) const;
    // validation
    bool isWithinMassLimit() const;
    bool hasValidFuelAmount() const;
    bool hasEnoughFuel(double requiredFuelKg) const;
};
