/**********************************************************************
 * Source File:
 *    AIRCRAFT
 * Summary:
 *    Implement the aircraft data and aerodynamic calculations.
 ************************************************************************/

#include "aircraft.h"

namespace
{
    constexpr double gravityMps2 = 9.80665;
    constexpr double kmhToMps = 1000.0 / 3600.0;
}

/*********************************************
 * AIRCRAFT : CONSTRUCTOR
 * Initialize the aircraft's physical and fuel data.
 *********************************************/
Aircraft::Aircraft(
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
    double reserveFuelKg)
    : massKg(massKg), maximumMassKg(maximumMassKg), fuelMassKg(fuelMassKg),
      fuelCapacityKg(fuelCapacityKg), fuelFlowKgPerHour(fuelFlowKgPerHour),
      cruiseAirspeedKmh(cruiseAirspeedKmh), wingAreaM2(wingAreaM2),
      liftCoefficient(liftCoefficient), dragCoefficient(dragCoefficient),
      maximumThrustN(maximumThrustN), reserveFuelKg(reserveFuelKg)
{
}

/*********************************************
 * AIRCRAFT : GET MASS
 *********************************************/
double Aircraft::getMassKg() const
{
   return massKg;
}

/*********************************************
 * AIRCRAFT : GET FUEL MASS
 *********************************************/
double Aircraft::getFuelMassKg() const
{
   return fuelMassKg;
}

/*********************************************
 * AIRCRAFT : GET FUEL FLOW
 *********************************************/
double Aircraft::getFuelFlowKgPerHour() const
{
   return fuelFlowKgPerHour;
}

/*********************************************
 * AIRCRAFT : GET CRUISE AIRSPEED
 * Convert km/h to m/s for the physics equations.
 *********************************************/
double Aircraft::getCruiseAirspeedMps() const
{
   return cruiseAirspeedKmh * kmhToMps;
}

/*********************************************
 * AIRCRAFT : GET WING AREA
 *********************************************/
double Aircraft::getWingAreaM2() const
{
   return wingAreaM2;
}

/*********************************************
 * AIRCRAFT : GET LIFT COEFFICIENT
 *********************************************/
double Aircraft::getLiftCoefficient() const
{
   return liftCoefficient;
}

/*********************************************
 * AIRCRAFT : GET DRAG COEFFICIENT
 *********************************************/
double Aircraft::getDragCoefficient() const
{
   return dragCoefficient;
}

/*********************************************
 * AIRCRAFT : GET MAXIMUM THRUST
 *********************************************/
double Aircraft::getMaximumThrustN() const
{
   return maximumThrustN;
}

/*********************************************
 * AIRCRAFT : GET RESERVE FUEL
 *********************************************/
double Aircraft::getReserveFuelKg() const
{
   return reserveFuelKg;
}

/*********************************************
 * AIRCRAFT : GET WEIGHT FORCE
 * Newton's equation: F = m * g
 *********************************************/
/*********************************************
 * AIRCRAFT : GET WEIGHT FORCE
 * Newton's equation: F = m * g
 *********************************************/
double Aircraft::getWeightForceN() const
{
   return massKg * gravityMps2;
}

/*********************************************
 * AIRCRAFT : CALCULATE LIFT
 * The lift equation is:
 *     L = 1/2 * rho * v^2 * S * Cl
 * INPUT
 *     density : air density, kg/m^3
 * OUTPUT
 *     lift : lift force, Newtons
 *********************************************/
double Aircraft::calculateLiftN(double density) const
{
    double speed = getCruiseAirspeedMps();
    return 0.5 * density * speed * speed * wingAreaM2 * liftCoefficient;
}

/*********************************************
 * AIRCRAFT : CALCULATE DRAG
 * The drag equation is:
 *     D = 1/2 * rho * v^2 * S * Cd
 * INPUT
 *     density : air density, kg/m^3
 * OUTPUT
 *     drag : drag force, Newtons
 *********************************************/
double Aircraft::calculateDragN(double density) const
{
    double speed = getCruiseAirspeedMps();
    return 0.5 * density * speed * speed * wingAreaM2 * dragCoefficient;
}

/*********************************************
 * AIRCRAFT : CHECK MASS LIMIT
 * Verify that the aircraft mass is positive
 * and does not exceed the maximum mass.
 *********************************************/
bool Aircraft::isWithinMassLimit() const
{
    return massKg > 0 && massKg <= maximumMassKg;
}

/*********************************************
 * AIRCRAFT : CHECK FUEL AMOUNT
 * Verify that fuel is within tank capacity.
 *********************************************/
bool Aircraft::hasValidFuelAmount() const
{
    return fuelCapacityKg > 0 && fuelMassKg >= 0 && fuelMassKg <= fuelCapacityKg;
}

/*********************************************
 * AIRCRAFT : CHECK REQUIRED FUEL
 * Verify that the flight can keep its reserve.
 *********************************************/
bool Aircraft::hasEnoughFuel(double requiredFuelKg) const
{
    return fuelMassKg >= requiredFuelKg + reserveFuelKg;
}
