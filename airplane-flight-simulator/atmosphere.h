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
    /*********************************************
     * ATMOSPHERE : CONSTRUCTOR
     *********************************************/
    Atmosphere(double altitudeMeters, double temperatureCelsius);

    /*********************************************
     * ATMOSPHERE : GET AIR DENSITY
     *********************************************/
    double getAirDensityKgPerM3() const;
};
