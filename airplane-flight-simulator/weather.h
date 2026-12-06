/**********************************************************************
 * Header File:
 *    WEATHER
 * Summary:
 *    Store weather and wind conditions for one flight.
 ************************************************************************/

#pragma once
#include <string>
using namespace std;

class Weather
{
private:
    string condition;
    double temperatureCelsius;
    double altitudeMeters;
    double windSpeedKmh;
    double windAngleDegrees;

public:
    // constructor
    Weather(
        string condition,
        double temperatureCelsius,
        double altitudeMeters,
        double windSpeedKmh,
        double windAngleDegrees);

    // getters
    double getTemperatureCelsius() const;
    double getAltitudeMeters() const;
    double getWindSpeedMps() const;
    string getCondition() const;
    // wind calculations
    double getHeadwindComponentMps() const;
    double getCrosswindComponentMps() const;
    double getGroundSpeedMps(double trueAirspeedMps) const;
    bool isDangerous() const;
};
