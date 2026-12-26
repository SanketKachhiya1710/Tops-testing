#include <stdio.h>

int main(void)
{
    int choice;
    int stops;
    int passengers, total_passengers;
    int tickets, i, fare, total_collection, highest_fare;

    do {
        printf("\n1. Fare chart\n");
        printf("2. Count passengers\n");
        printf("3. Exit\n");
        printf("4. Daily collection\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 3;   /* stop if the input is not a number */
        }

        switch (choice) {
        case 1:
            printf("Stops\tFare\n");
            for (stops = 1; stops <= 20; stops++) {
                printf("%d\t%d\n", stops, 10 + (stops - 1) * 4);
            }
            break;

        case 2:
            total_passengers = 0;
            printf("Passengers boarding (0 to finish): ");
            if (scanf("%d", &passengers) != 1) {
                passengers = 0;
            }
            while (passengers != 0) {
                total_passengers += passengers;
                printf("Passengers boarding (0 to finish): ");
                if (scanf("%d", &passengers) != 1) {
                    passengers = 0;
                }
            }
            printf("Total passengers: %d\n", total_passengers);
            break;

        case 3:
            printf("Goodbye\n");
            break;

        case 4:
            total_collection = 0;
            highest_fare = 0;
            tickets = 0;
            printf("How many tickets were sold? ");
            scanf("%d", &tickets);
            for (i = 1; i <= tickets; i++) {
                fare = 0;
                printf("Fare of ticket %d: ", i);
                scanf("%d", &fare);
                total_collection += fare;
                if (fare > highest_fare) {
                    highest_fare = fare;
                }
            }
            printf("Total collection: Rs. %d\n", total_collection);
            printf("Highest fare: Rs. %d\n", highest_fare);
            break;

        default:
            printf("Try again\n");
            break;
        }
    } while (choice != 3);

    return 0;
}
