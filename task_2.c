#include <stdio.h>
#include <stdbool.h>

bool calculateFuelJourney(int fuel, int consumption, int recharge, int solarBonus, int currentPlanet, int totalPlanets) {
    printf("Planet %d: Fuel Status - %d units\n", currentPlanet, fuel);

    if (fuel <= 0) {
        printf("Out of fuel. Mission failed at Planet %d.\n", currentPlanet);
        return false;
    }

    if (currentPlanet > totalPlanets) {
        printf("All planets visited. Mission accomplished!\n");
        return true;
    }

    int fuelAfterConsumption = fuel - consumption;

    if (currentPlanet % 2 == 0) {
        fuelAfterConsumption += recharge;
    }

    if (currentPlanet % 4 == 0) {
        fuelAfterConsumption += solarBonus;
    }
    
    printf("After actions at Planet %d: Fuel Remaining = %d\n", currentPlanet, fuelAfterConsumption);

    return calculateFuelJourney(fuelAfterConsumption, consumption, recharge, solarBonus, currentPlanet + 1, totalPlanets);
}

int main() {
    int initialFuel = 1200;
    int fixedConsumption = 180;
    int gravitationalRecharge = 60;
    int solarRechargeValue = 250;
    int totalCelestialBodies = 7;

    printf("--- Space Exploration Fuel Management Simulation ---\n");
    bool outcome = calculateFuelJourney(initialFuel, fixedConsumption, gravitationalRecharge, solarRechargeValue, 1, totalCelestialBodies);

    if (outcome) {
        printf("\nConclusion: The vessel has enough reserves for the entire voyage.\n");
    } else {
        printf("\nConclusion: Insufficient fuel for the full journey.\n");
    }

    return 0;
}
