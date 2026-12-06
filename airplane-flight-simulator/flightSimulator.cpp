/**********************************************************************
 * Source File:
 *    FLIGHT SIMULATOR
 * Summary:
 *    Combine aircraft, weather, atmosphere, and flight equations.
 ************************************************************************/

#include "flightSimulator.h"

#include <iomanip>
#include <iostream>

using namespace std;

/*********************************************
 * FLIGHT REPORT : DEFAULT CONSTRUCTOR
 * Initialize an empty report before the
 * simulator performs its calculations.
 *********************************************/
FlightReport::FlightReport()
{
   successful = false;
   failureReason = "";
   airDensityKgPerM3 = 0.0;
   groundSpeedKmh = 0.0;
   flightTimeHours = 0.0;
   fuelUsedKg = 0.0;
   remainingFuelKg = 0.0;
   liftN = 0.0;
   dragN = 0.0;
}

/**************************************************
 * SIMULATE FLIGHT
 * Compare the forces on the aircraft, calculate
 * ground speed and fuel usage, and return a report.
 *
 * Lift must be at least weight and thrust must be
 * at least drag for level cruise to be possible.
 **************************************************/
FlightReport FlightSimulator::simulateFlight(
   const Aircraft& aircraft,
   const Weather& weather,
   double distanceKm) const
{
   FlightReport report;
   Atmosphere atmosphere(
      weather.getAltitudeMeters(),
      weather.getTemperatureCelsius());

   report.airDensityKgPerM3 = atmosphere.getAirDensityKgPerM3();
   report.liftN = aircraft.calculateLiftN(report.airDensityKgPerM3);
   report.dragN = aircraft.calculateDragN(report.airDensityKgPerM3);

   if (distanceKm <= 0.0)
   {
      report.failureReason = "Distance must be greater than zero.";
      return report;
   }

   if (!aircraft.isWithinMassLimit())
   {
      report.failureReason =
         "Aircraft mass is outside the allowed limit.";
      return report;
   }

   if (!aircraft.hasValidFuelAmount())
   {
      report.failureReason = "Fuel amount is invalid.";
      return report;
   }

   if (report.airDensityKgPerM3 <= 0.0)
   {
      report.failureReason = "Atmosphere inputs are invalid.";
      return report;
   }

   double groundSpeedMps = weather.getGroundSpeedMps(
      aircraft.getCruiseAirspeedMps());

   report.groundSpeedKmh = groundSpeedMps * 3.6;

   if (groundSpeedMps <= 0.0)
   {
      report.failureReason = "Wind prevents positive ground speed.";
      return report;
   }

   if (weather.isDangerous())
   {
      report.failureReason =
         "Weather or crosswind exceeds the safe limit.";
      return report;
   }

   if (report.liftN < aircraft.getWeightForceN())
   {
      report.failureReason =
         "Lift is less than weight; a stall is likely.";
      return report;
   }

   if (report.dragN > aircraft.getMaximumThrustN())
   {
      report.failureReason =
         "Available thrust is less than aerodynamic drag.";
      return report;
   }

   double flightTimeSeconds = distanceKm * 1000.0 / groundSpeedMps;
   report.flightTimeHours = flightTimeSeconds / 3600.0;
   report.fuelUsedKg = report.flightTimeHours *
      aircraft.getFuelFlowKgPerHour();
   report.remainingFuelKg = aircraft.getFuelMassKg() - report.fuelUsedKg;

   if (!aircraft.hasEnoughFuel(report.fuelUsedKg))
   {
      report.failureReason =
         "The flight cannot be completed with the required fuel reserve.";
      return report;
   }

   report.successful = true;
   report.events.push_back("Takeoff conditions were acceptable.");
   report.events.push_back("Lift exceeded aircraft weight.");
   report.events.push_back("Available thrust exceeded drag.");
   report.events.push_back("Aircraft reached its destination.");

   return report;
}

/*********************************************
 * PRINT REPORT
 * Display the calculated flight results.
 *********************************************/
void FlightSimulator::printReport(
   const FlightReport& report,
   const Weather& weather) const
{
   cout << fixed << setprecision(2);
   cout << "\n--- Flight Report ---\n";
   cout << "Weather: " << weather.getCondition() << "\n";
   cout << "Air density: " << report.airDensityKgPerM3
      << " kg/m^3\n";
   cout << "Ground speed: " << report.groundSpeedKmh
      << " km/h\n";
   cout << "Lift: " << report.liftN << " N\n";
   cout << "Drag: " << report.dragN << " N\n";
   cout << "Flight time: " << report.flightTimeHours
      << " hours\n";
   cout << "Fuel used: " << report.fuelUsedKg << " kg\n";
   cout << "Remaining fuel: " << report.remainingFuelKg
      << " kg\n";

   if (!report.successful)
   {
      cout << "Result: Flight failed.\n";
      cout << "Reason: " << report.failureReason << "\n";
      return;
   }

   cout << "Result: Flight successful!\n";
   cout << "\nFlight events:\n";

   for (const string& event : report.events)
   {
      cout << "- " << event << "\n";
   }
}
