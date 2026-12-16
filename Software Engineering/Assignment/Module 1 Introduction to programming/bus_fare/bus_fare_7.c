#include <stdio.h>

int main(void)
{
    int choice;
    int stops;
    int passengers, total_passengers;
    int tickets, i, fare, total_collection, highest_fare;
    int row, seat, stop, col;
    char letter;
    int max_stops, seat_rows, ladder_rows, border_rows, border_cols;

    do {
        printf("\n1. Fare chart\n");
        printf("2. Count passengers\n");
        printf("3. Exit\n");
        printf("4. Daily collection\n");
        printf("5. Seat map\n");
        printf("6. Fare ladder\n");
        printf("7. Ticket border\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 3;   /* stop if the input is not a number */
        }

        switch (choice) {
        case 1:
            max_stops = 0;
            printf("How many stops? ");
            scanf("%d", &max_stops);
            printf("Stops\tFare\n");
            for (stops = 1; stops <= max_stops; stops++) {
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

        case 5:
            seat_rows = 0;
            printf("How many seat rows? ");
            scanf("%d", &seat_rows);
            for (row = 1; row <= seat_rows; row++) {
                for (seat = 0; seat < 4; seat++) {
                    letter = 'A' + seat;
                    if ((row == 1 && letter == 'B') || (row == 3 && letter == 'C') ||
                        (row == 5 && letter == 'A') || (row == 10 && letter == 'D')) {
                        printf("XX\t");
                    } else {
                        printf("%d%c\t", row, letter);
                    }
                    if (seat == 1) {
                        printf("\t");   /* aisle */
                    }
                }
                printf("\n");
            }
            break;

        case 6:
            ladder_rows = 0;
            printf("How many ladder rows? ");
            scanf("%d", &ladder_rows);
            for (row = 1; row <= ladder_rows; row++) {
                for (stop = 1; stop <= row; stop++) {
                    printf("%d ", 10 + (stop - 1) * 4);
                }
                printf("\n");
            }
            break;

        case 7:
            border_rows = 0;
            border_cols = 0;
            printf("Border rows and columns: ");
            scanf("%d %d", &border_rows, &border_cols);
            for (row = 1; row <= border_rows; row++) {
                for (col = 1; col <= border_cols; col++) {
                    if (row == 1 || row == border_rows || col == 1 || col == border_cols) {
                        printf("#");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;

        default:
            printf("Try again\n");
            break;
        }
    } while (choice != 3);

    return 0;
}
