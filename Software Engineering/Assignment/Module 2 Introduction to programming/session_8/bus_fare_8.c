#include <stdio.h>

/* Prototypes */
int fare_for(int stops);
int highest_of_three(int a, int b, int c);
void print_discounted(int fare);
void show_fare_chart(void);
void count_passengers(void);
void daily_collection(void);
void show_seat_map(void);
void show_fare_ladder(void);
void print_ticket_border(void);
void show_highest_fare(void);

int main(void)
{
    int choice;
    int fare = 0;

    printf("Enter a fare for the discount check: ");
    scanf("%d", &fare);
    print_discounted(fare);
    printf("Fare in main: %d\n", fare);

    do {
        printf("\n1. Fare chart\n");
        printf("2. Count passengers\n");
        printf("3. Exit\n");
        printf("4. Daily collection\n");
        printf("5. Seat map\n");
        printf("6. Fare ladder\n");
        printf("7. Ticket border\n");
        printf("8. Highest of three fares\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 3;   /* stop if the input is not a number */
        }

        switch (choice) {
        case 1:
            show_fare_chart();
            break;
        case 2:
            count_passengers();
            break;
        case 3:
            printf("Goodbye\n");
            break;
        case 4:
            daily_collection();
            break;
        case 5:
            show_seat_map();
            break;
        case 6:
            show_fare_ladder();
            break;
        case 7:
            print_ticket_border();
            break;
        case 8:
            show_highest_fare();
            break;
        default:
            printf("Try again\n");
            break;
        }
    } while (choice != 3);

    return 0;
}

/* Rs. 10 for the first stop, Rs. 4 for every extra stop */
int fare_for(int stops)
{
    return 10 + (stops - 1) * 4;
}

int highest_of_three(int a, int b, int c)
{
    if (a >= b && a >= c) {
        return a;
    }
    if (b >= c) {
        return b;
    }
    return c;
}

/* fare is a copy, so main's variable does not change */
void print_discounted(int fare)
{
    fare = fare * 75 / 100;
    printf("Discounted fare: %d\n", fare);
}

void show_fare_chart(void)
{
    int stops, max_stops = 0;

    printf("How many stops? ");
    scanf("%d", &max_stops);
    printf("Stops\tFare\n");
    for (stops = 1; stops <= max_stops; stops++) {
        printf("%d\t%d\n", stops, fare_for(stops));
    }
}

void count_passengers(void)
{
    int passengers = 0, total = 0;

    printf("Passengers boarding (0 to finish): ");
    if (scanf("%d", &passengers) != 1) {
        passengers = 0;
    }
    while (passengers != 0) {
        total += passengers;
        printf("Passengers boarding (0 to finish): ");
        if (scanf("%d", &passengers) != 1) {
            passengers = 0;
        }
    }
    printf("Total passengers: %d\n", total);
}

void daily_collection(void)
{
    int i, tickets = 0, fare, total = 0, highest = 0;

    printf("How many tickets were sold? ");
    scanf("%d", &tickets);
    for (i = 1; i <= tickets; i++) {
        fare = 0;
        printf("Fare of ticket %d: ", i);
        scanf("%d", &fare);
        total += fare;
        if (fare > highest) {
            highest = fare;
        }
    }
    printf("Total collection: Rs. %d\n", total);
    printf("Highest fare: Rs. %d\n", highest);
}

void show_seat_map(void)
{
    int row, seat, rows = 0;
    char letter;

    printf("How many seat rows? ");
    scanf("%d", &rows);
    for (row = 1; row <= rows; row++) {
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
}

void show_fare_ladder(void)
{
    int row, stop, rows = 0;

    printf("How many ladder rows? ");
    scanf("%d", &rows);
    for (row = 1; row <= rows; row++) {
        for (stop = 1; stop <= row; stop++) {
            printf("%d ", fare_for(stop));
        }
        printf("\n");
    }
}

void print_ticket_border(void)
{
    int row, col, rows = 0, cols = 0;

    printf("Border rows and columns: ");
    scanf("%d %d", &rows, &cols);
    for (row = 1; row <= rows; row++) {
        for (col = 1; col <= cols; col++) {
            if (row == 1 || row == rows || col == 1 || col == cols) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void show_highest_fare(void)
{
    int a = 0, b = 0, c = 0;

    printf("Enter three fares: ");
    scanf("%d %d %d", &a, &b, &c);
    printf("Highest fare: %d\n", highest_of_three(a, b, c));
}
