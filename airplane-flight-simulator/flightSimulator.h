/**********************************************************************
 * Header File:
 *    FLIGHT SIMULATOR
 * Summary:
 *    Run one flight and produce a report of the result.
 ************************************************************************/

#ifndef FLIGHT_SIMULATOR_H
#define FLIGHT_SIMULATOR_H

#include <string>
#include <vector>

#include "aircraft.h"
#include "atmosphere.h"
#include "weather.h"

using namespace std;

/*********************************************
 * FLIGHT REPORT
 * Store the results of one flight simulation.
 *********************************************/
struct FlightReport
{
   bool successful;
   string failureReason;
   double airDensityKgPerM3;
   double groundSpeedKmh;
   double flightTimeHours;
   double fuelUsedKg;
   double remainingFuelKg;
   double liftN;
   double dragN;
   vector<string> events;

   /*********************************************
    * FLIGHT REPORT : CONSTRUCTOR
    *********************************************/
   FlightReport();
};

/*********************************************
 * FLIGHT SIMULATOR
 * Execute one aircraft flight simulation.
 *********************************************/
class FlightSimulator
{
public:
   /*********************************************
    * FLIGHT SIMULATOR : SIMULATE FLIGHT
    *********************************************/
   FlightReport simulateFlight(const Aircraft& aircraft,
      const Weather& weather, double distanceKm) const;

   /*********************************************
    * FLIGHT SIMULATOR : PRINT REPORT
    *********************************************/
   void printReport(const FlightReport& report,
      const Weather& weather) const;
};

#endif
