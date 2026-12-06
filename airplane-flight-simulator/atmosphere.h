/**********************************************************************
 * Header File:
 *    ATMOSPHERE
 * Summary:
 *    Compute air density from altitude and temperature.
 ************************************************************************/

#pragma once

class Atmosphere
{
private:
    double altitudeMeters;
    double temperatureCelsius;

public:
    Atmosphere(double altitudeMeters, double temperatureCelsius);
    double getAirDensityKgPerM3() const;
};
