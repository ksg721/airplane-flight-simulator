# Airplane Flight Simulator

This project is a C++ airplane flight simulator that uses user-supplied aircraft and weather information to determine whether a flight can be completed successfully. It calculates air density, lift, drag, wind effects, ground speed, flight time, fuel usage, and remaining fuel.

## Instructions for Build and Use

Steps to build and/or run the software:

1. Open `airplane-flight-simulator/airplane-flight-simulator.slnx`.
2. Select the `Debug` configuration and the `x64` platform.
3. Build the solution and run it using Local Windows Debugger.

Instructions for using the software:

1. Enter the aircraft's mass, fuel information, airspeed, wing area, lift coefficient, drag coefficient, and engine thrust when prompted.
2. Enter the destination distance, altitude, temperature, wind information, and weather condition.
3. Review the flight report to see whether the flight succeeded, along with the calculated flight time, fuel usage, lift, drag, ground speed, and failure reason if applicable.

## Development Environment

To recreate the development environment, you need the following software and/or libraries with the specified versions:

* Microsoft Visual Studio with the Desktop development with C++ workload
* C++20 language support and the MSVC v145 platform toolset
* Windows operating system

## Useful Websites to Learn More

I found these websites useful in developing this software:

* [LearnCpp.com](https://www.learncpp.com/)
* [cppreference.com](https://en.cppreference.com/w/)
* [Microsoft Learn: C++ Classes and Structs](https://learn.microsoft.com/en-us/cpp/cpp/classes-and-structs-cpp)

## Future Work

The following items I plan to fix, improve, and/or add to this project in the future:

* [ ] Add file input and output for saving aircraft data and flight reports
* [ ] Add a menu that allows users to run multiple flights without restarting the program
* [ ] Improve the physics model with takeoff, landing, altitude changes, and more detailed engine performance
