
#include <iostream>
#include "aircraft.h"
#include "weather.h"
#include "flightSimulator.h"
using namespace std;

/***************************************************
 * PROMPT
 * Prompt the user for one numeric value.
 * INPUT
 *     message : text displayed before the input
 * OUTPUT
 *     response : value entered by the user
 ***************************************************/
double prompt(string message)
{
   double response;
   cout << message;
   cin >> response;
   return response;
}

/***************************************************
 * MAIN
 * Prompt for aircraft and weather data, run the
 * simulation, and display the flight report.
 ***************************************************/
int main()
{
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
    double distanceKm;
    double temperatureCelsius;
    double altitudeMeters;
    double windSpeedKmh;
    double windAngleDegrees;
    string condition;

    massKg = prompt("Enter aircraft mass, including fuel (kg): ");
    maximumMassKg = prompt("Enter maximum aircraft mass (kg): ");
    fuelMassKg = prompt("Enter fuel mass (kg): ");
    fuelCapacityKg = prompt("Enter fuel tank capacity (kg): ");
    fuelFlowKgPerHour = prompt("Enter fuel flow rate (kg/hour): ");
    cruiseAirspeedKmh = prompt("Enter true airspeed (km/h): ");
    wingAreaM2 = prompt("Enter wing area (m^2): ");
    liftCoefficient = prompt("Enter lift coefficient: ");
    dragCoefficient = prompt("Enter drag coefficient: ");
    maximumThrustN = prompt("Enter maximum engine thrust (N): ");
    reserveFuelKg = prompt("Enter required reserve fuel (kg): ");
    distanceKm = prompt("Enter destination distance (km): ");
    altitudeMeters = prompt("Enter cruise altitude (m): ");
    temperatureCelsius = prompt("Enter outside air temperature (C): ");
    windSpeedKmh = prompt("Enter wind speed (km/h): ");
    cout << "Enter weather condition (clear, rain, or storm): ";
    cin >> condition;
    cout << "Enter wind angle: 0=headwind, 90=crosswind, 180=tailwind: ";
    cin >> windAngleDegrees;

    Aircraft aircraft(massKg, maximumMassKg, fuelMassKg, fuelCapacityKg,
        fuelFlowKgPerHour, cruiseAirspeedKmh, wingAreaM2,
        liftCoefficient, dragCoefficient, maximumThrustN, reserveFuelKg);

    Weather weather(condition, temperatureCelsius, altitudeMeters,
        windSpeedKmh, windAngleDegrees);

    FlightSimulator simulator;
    FlightReport report = simulator.simulateFlight(aircraft, weather, distanceKm);
    simulator.printReport(report, weather);
    return 0;
}
