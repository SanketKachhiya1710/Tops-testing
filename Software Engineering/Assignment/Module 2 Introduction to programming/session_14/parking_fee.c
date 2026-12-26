/*
 * File:    parking_fee.c
 * Purpose: Calculate the parking fee for a two-wheeler or four-wheeler.
 * Date:    15/12/2026
 */
#include <stdio.h>

#define TWO_WHEELER_RATE 10
#define FOUR_WHEELER_RATE 30
#define FREE_HOURS 1

int main(void)
{
    char vehicle_type = ' ';
    int parked_hours = 0;
    int parking_fee = 0;

    /* Read the vehicle type and the hours parked */
    printf("Vehicle type (T/F): ");
    scanf(" %c", &vehicle_type);
    printf("Hours parked: ");
    scanf("%d", &parked_hours);

    /* Check the input, then charge for the hours after the free hour */
    if (parked_hours < 1) {
        printf("Error: hours must be at least 1\n");
    } else if (vehicle_type == 'T') {
        parking_fee = (parked_hours - FREE_HOURS) * TWO_WHEELER_RATE;
        printf("Fee: Rs. %d\n", parking_fee);
    } else if (vehicle_type == 'F') {
        parking_fee = (parked_hours - FREE_HOURS) * FOUR_WHEELER_RATE;
        printf("Fee: Rs. %d\n", parking_fee);
    } else {
        printf("Error: type must be T or F\n");
    }

    return 0;
}
