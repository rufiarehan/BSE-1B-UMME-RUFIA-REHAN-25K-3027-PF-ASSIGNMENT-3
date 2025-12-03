#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus,
                   int planet, int totalPlanets)
{
    if (fuel <= 0)
    {
        printf("\nFuel finished! Mission failed.\n");
        return;
    }
    if (planet > totalPlanets)
    {
        printf("\nMission successful! All planets visited.\n");
        return;
    }

   
    fuel -= consumption;
    fuel += recharge;

    if (planet % 4 == 0)
        fuel += solarBonus;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

   
    calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main()
{
    calculateFuel(200, 30, 10, 50, 1, 10);
    return 0;
}


