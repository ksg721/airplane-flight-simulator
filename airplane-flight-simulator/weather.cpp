/**********************************************************************
 * Source File:
 *    WEATHER
 * Summary:
 *    Implement wind-vector and weather calculations.
 ************************************************************************/

#include "weather.h"
#include <cmath>

namespace
{
    constexpr double kmhToMps = 1000.0 / 3600.0;
    constexpr double degreesToRadians = 3.14159265358979323846 / 180.0;
}

Weather::Weather(
    string condition,
    double temperatureCelsius,
    double altitudeMeters,
    double windSpeedKmh,
    double windAngleDegrees)
    : condition(condition), temperatureCelsius(temperatureCelsius),
      altitudeMeters(altitudeMeters), windSpeedKmh(windSpeedKmh),
      windAngleDegrees(windAngleDegrees)
{
}

/*********************************************
 * WEATHER : GET TEMPERATURE
 *********************************************/
double Weather::getTemperatureCelsius() const
{
   return temperatureCelsius;
}

double Weather::getAltitudeMeters() const
{
   return altitudeMeters;
}

double Weather::getWindSpeedMps() const
{
   return windSpeedKmh * kmhToMps;
}

string Weather::getCondition() const
{
   return condition;
}

double Weather::getHeadwindComponentMps() const
{
    return getWindSpeedMps() * cos(windAngleDegrees * degreesToRadians);
}

double Weather::getCrosswindComponentMps() const
{
    return getWindSpeedMps() * sin(windAngleDegrees * degreesToRadians);
}

double Weather::getGroundSpeedMps(double trueAirspeedMps) const
{
    return trueAirspeedMps - getHeadwindComponentMps();
}

bool Weather::isDangerous() const
{
    return condition == "storm" || condition == "Storm" || windSpeedKmh >= 90 ||
        abs(getCrosswindComponentMps()) >= 25;
}
