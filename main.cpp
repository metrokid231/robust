#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

constexpr double kAirDensityKgPerM3 = 1.225;
constexpr double kPowerCoefficient = 0.40;
constexpr double kRatedPowerWatts = 2'000'000.0;
constexpr double kCutInSpeedMps = 3.0;
constexpr double kCutOutSpeedMps = 25.0;

bool readDouble(const char* prompt, double minimum, double maximum, double& value) {
    std::cout << prompt;
    if (!(std::cin >> value) || !std::isfinite(value) ||
        value < minimum || value > maximum) {
        std::cerr << "Please enter a number between " << minimum
                  << " and " << maximum << ".\n";
        return false;
    }
    return true;
}

double calculatePowerWatts(double windSpeedMps, double rotorDiameterM) {
    if (windSpeedMps < kCutInSpeedMps || windSpeedMps >= kCutOutSpeedMps) {
        return 0.0;
    }

    constexpr double kPi = 3.14159265358979323846;
    const double rotorRadiusM = rotorDiameterM / 2.0;
    const double sweptAreaM2 = kPi * rotorRadiusM * rotorRadiusM;
    const double availablePowerWatts =
        0.5 * kAirDensityKgPerM3 * sweptAreaM2 *
        windSpeedMps * windSpeedMps * windSpeedMps * kPowerCoefficient;
    return std::min(availablePowerWatts, kRatedPowerWatts);
}

double wattsToMegawatts(double powerWatts) {
    return powerWatts / 1'000'000.0;
}

} // namespace

int main() {
    std::cout << "Wind Energy Simulator\n"
              << "Model: 2 MW turbine, Cp = 0.40, air density = 1.225 kg/m^3\n"
              << "Cut-in: 3 m/s | Cut-out: 25 m/s | Time step: 1 hour\n\n";

    int hours = 0;
    std::cout << "Number of hourly wind readings (1-8760): ";
    if (!(std::cin >> hours) || hours < 1 || hours > 8760) {
        std::cerr << "Please enter a whole number between 1 and 8760.\n";
        return 1;
    }

    double rotorDiameterM = 0.0;
    if (!readDouble("Rotor diameter in meters (1-300): ", 1.0, 300.0,
                    rotorDiameterM)) {
        return 1;
    }

    double totalEnergyMWh = 0.0;
    std::cout << "\nHour  Wind (m/s)  Power (MW)  Energy (MWh)  Total (MWh)\n"
              << "----------------------------------------------------------\n"
              << std::fixed << std::setprecision(2);

    for (int hour = 1; hour <= hours; ++hour) {
        double windSpeedMps = 0.0;
        const std::string prompt = "Wind speed for hour " + std::to_string(hour) +
                                   " in m/s (0-100): ";
        if (!readDouble(prompt.c_str(), 0.0, 100.0, windSpeedMps)) {
            return 1;
        }

        const double powerWatts = calculatePowerWatts(windSpeedMps, rotorDiameterM);
        const double powerMW = wattsToMegawatts(powerWatts);
        const double energyMWh = powerMW;
        totalEnergyMWh += energyMWh;

        std::cout << std::setw(4) << hour << "  "
                  << std::setw(11) << windSpeedMps << "  "
                  << std::setw(10) << powerMW << "  "
                  << std::setw(12) << energyMWh << "  "
                  << std::setw(11) << totalEnergyMWh << '\n';
    }

    std::cout << "\nTotal energy generated: " << totalEnergyMWh << " MWh\n";
    return 0;
}
