//Haris Jawaid 25K-3005 BSE-1B
//Question 2

#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {
	
    if (fuel <= 0 || planet > totalPlanets) {
        return fuel; 
    }
    fuel -= consumption;
    if (fuel <= 0) {   
        printf("Planet %d: Fuel Remaining = 0\n", planet);
        return 0;
    }
    fuel += recharge;
    if (planet % 4 == 0) {
        fuel += solarBonus;
    }
    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
    // RECURSIVE CASE: move to next planet
    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main() {
    int initialFuel, consumption, recharge, solarBonus, totalPlanets;

    printf("Enter initial fuel, consumption per planet, recharge per planet, solar bonus, and total planets:\n");
    scanf("%d %d %d %d %d", &initialFuel, &consumption, &recharge, &solarBonus, &totalPlanets);

    int finalFuel = calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets);

    if (finalFuel <= 0) {
        printf("\nMission Failed: Spacecraft ran out of fuel.\n");
    } else {
        printf("\nMission Successful! Spacecraft completed the journey.\n");
    }

    return 0;
}
