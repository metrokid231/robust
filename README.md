# Wind Energy Simulator

A simple C++ console app that estimates hourly power and total energy from a
wind turbine using wind-speed readings supplied by the user.

## Build

With a C++17 compiler:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o wind_simulator
```

On Windows with MinGW, run `wind_simulator.exe`. On other platforms, run
`./wind_simulator`.

## Run

Enter the number of hourly wind readings, the rotor diameter in meters, and
the wind speed for each hour in meters per second. The app prints the power
and energy for each hour and the cumulative total.

The model uses a 2 MW rated turbine, a power coefficient of 0.40, an air
density of 1.225 kg/m^3, a 3 m/s cut-in speed, and a 25 m/s cut-out speed.
Power is estimated from the swept rotor area and capped at the rated output.
The calculated power in watts is converted to megawatts for the hourly output.
