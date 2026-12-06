/**********************************************************************
 * Source File:
 *    ATMOSPHERE
 * Summary:
 *    Implement the ideal-gas atmosphere calculation.
 ************************************************************************/

#include "atmosphere.h"
#include <cmath>

namespace
{
    constexpr double seaLevelTemperatureK = 288.15;
    constexpr double seaLevelPressurePa = 101325.0;
    constexpr double lapseRateKPerM = 0.0065;
    constexpr double gasConstantAir = 287.05;
    constexpr double gravityMps2 = 9.80665;
}

/*********************************************
 * ATMOSPHERE : CONSTRUCTOR
 * Initialize altitude and outside air temperature.
 *********************************************/
Atmosphere::Atmosphere(double altitudeMeters, double temperatureCelsius)
    : altitudeMeters(altitudeMeters), temperatureCelsius(temperatureCelsius)
{
}

/*********************************************
 * ATMOSPHERE : GET AIR DENSITY
 * Use the standard atmosphere and ideal gas equations.
 *********************************************/
double Atmosphere::getAirDensityKgPerM3() const
{
    // Pressure follows the standard atmosphere model. Density then follows:
    //     rho = p / (R * T)
    double standardTemperatureK = seaLevelTemperatureK - lapseRateKPerM * altitudeMeters;
    double actualTemperatureK = temperatureCelsius + 273.15;

    if (altitudeMeters < 0 || standardTemperatureK <= 0 || actualTemperatureK <= 0)
    {
        return 0;
    }

    double pressurePa = seaLevelPressurePa * pow(
        standardTemperatureK / seaLevelTemperatureK,
        gravityMps2 / (gasConstantAir * lapseRateKPerM));

    return pressurePa / (gasConstantAir * actualTemperatureK);
}
