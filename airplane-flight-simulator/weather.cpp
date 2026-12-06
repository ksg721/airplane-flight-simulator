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

/*********************************************
 * WEATHER : CONSTRUCTOR
 * Initialize condition, temperature, altitude, and wind.
 *********************************************/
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

/*********************************************
 * WEATHER : GET ALTITUDE
 *********************************************/
double Weather::getAltitudeMeters() const
{
   return altitudeMeters;
}

/*********************************************
 * WEATHER : GET WIND SPEED
 * Convert wind speed from km/h to m/s.
 *********************************************/
double Weather::getWindSpeedMps() const
{
   return windSpeedKmh * kmhToMps;
}

/*********************************************
 * WEATHER : GET CONDITION
 *********************************************/
string Weather::getCondition() const
{
   return condition;
}

/*********************************************
 * WEATHER : GET HEADWIND COMPONENT
 * Use the cosine of the wind angle.
 *********************************************/
double Weather::getHeadwindComponentMps() const
{
    return getWindSpeedMps() * cos(windAngleDegrees * degreesToRadians);
}

/*********************************************
 * WEATHER : GET CROSSWIND COMPONENT
 * Use the sine of the wind angle.
 *********************************************/
double Weather::getCrosswindComponentMps() const
{
    return getWindSpeedMps() * sin(windAngleDegrees * degreesToRadians);
}

/*********************************************
 * WEATHER : GET GROUND SPEED
 * Ground speed equals airspeed minus headwind.
 *********************************************/
double Weather::getGroundSpeedMps(double trueAirspeedMps) const
{
    return trueAirspeedMps - getHeadwindComponentMps();
}

/*********************************************
 * WEATHER : CHECK DANGEROUS CONDITIONS
 * Reject storms, strong winds, and large crosswinds.
 *********************************************/
bool Weather::isDangerous() const
{
    return condition == "storm" || condition == "Storm" || windSpeedKmh >= 90 ||
        abs(getCrosswindComponentMps()) >= 25;
}
