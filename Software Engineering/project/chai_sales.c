#include <stdio.h>

#define DAYS 7
#define ITEMS 3
#define RUPEES_PER_STAR 20
#define SALES_FILE "sales.txt"

/* Prototypes */
void add_sales(int sold[DAYS][ITEMS]);
void weekly_report(int sold[DAYS][ITEMS]);
void save_sales(int sold[DAYS][ITEMS]);
void load_sales(int sold[DAYS][ITEMS]);
void bar_chart(int sold[DAYS][ITEMS]);
int day_revenue(const int quantity[ITEMS]);

int main(void)
{
    int sold[DAYS][ITEMS] = {{0}};
    int choice;

    load_sales(sold);

    do {
        printf("\n1. Add day's sales\n");
        printf("2. Weekly report\n");
        printf("3. Save\n");
        printf("4. Exit\n");
        printf("5. Bar chart\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 4;   /* stop if the input is not a number */
        }

        switch (choice) {
        case 1:
            add_sales(sold);
            break;
        case 2:
            weekly_report(sold);
            break;
        case 3:
            save_sales(sold);
            break;
        case 4:
            printf("Goodbye\n");
            break;
        case 5:
            bar_chart(sold);
            break;
        default:
            printf("Try again\n");
            break;
        }
    } while (choice != 4);

    return 0;
}

/* One day's revenue: quantity x price for every item */
int day_revenue(const int quantity[ITEMS])
{
    int price[ITEMS] = {10, 15, 12};   /* Tea, Coffee, Samosa */
    int item, revenue = 0;

    for (item = 0; item < ITEMS; item++) {
        revenue += quantity[item] * price[item];
    }
    return revenue;
}

void add_sales(int sold[DAYS][ITEMS])
{
    const char *names[ITEMS] = {"Tea", "Coffee", "Samosa"};
    int day = 0, item;

    printf("Day number (1-%d): ", DAYS);
    scanf("%d", &day);
    if (day < 1 || day > DAYS) {
        printf("Invalid day\n");
        return;
    }
    for (item = 0; item < ITEMS; item++) {
        printf("%s quantity: ", names[item]);
        scanf("%d", &sold[day - 1][item]);
    }
    printf("Saved day %d in memory (use 3 to save to file)\n", day);
}

void weekly_report(int sold[DAYS][ITEMS])
{
    int day, item, revenue;
    int total = 0, best_day = 0, best_revenue = 0;

    printf("\nDay\tTea\tCoffee\tSamosa\tRevenue\n");
    for (day = 0; day < DAYS; day++) {
        printf("%d", day + 1);
        for (item = 0; item < ITEMS; item++) {
            printf("\t%d", sold[day][item]);
        }
        revenue = day_revenue(sold[day]);
        printf("\t%d\n", revenue);

        total += revenue;
        if (revenue > best_revenue) {
            best_revenue = revenue;
            best_day = day + 1;
        }
    }
    printf("Weekly revenue: Rs. %d\n", total);
    if (best_day == 0) {
        printf("No sales yet\n");
    } else {
        printf("Best day: %d (Rs. %d)\n", best_day, best_revenue);
    }
}

void save_sales(int sold[DAYS][ITEMS])
{
    FILE *fp = fopen(SALES_FILE, "w");
    int day, item;

    if (fp == NULL) {
        printf("Could not save\n");
        return;
    }
    for (day = 0; day < DAYS; day++) {
        for (item = 0; item < ITEMS; item++) {
            fprintf(fp, "%d ", sold[day][item]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    printf("Sales saved to %s\n", SALES_FILE);
}

void load_sales(int sold[DAYS][ITEMS])
{
    FILE *fp = fopen(SALES_FILE, "r");
    int day, item;

    if (fp == NULL) {
        printf("No saved sales, starting empty\n");
        return;
    }
    for (day = 0; day < DAYS; day++) {
        for (item = 0; item < ITEMS; item++) {
            if (fscanf(fp, "%d", &sold[day][item]) != 1) {
                sold[day][item] = 0;
            }
        }
    }
    fclose(fp);
    printf("Sales loaded from %s\n", SALES_FILE);
}

void bar_chart(int sold[DAYS][ITEMS])
{
    int day, star, stars;

    printf("\nOne star = Rs. %d\n", RUPEES_PER_STAR);
    for (day = 0; day < DAYS; day++) {
        stars = day_revenue(sold[day]) / RUPEES_PER_STAR;
        printf("Day %d: ", day + 1);
        for (star = 0; star < stars; star++) {
            printf("*");
        }
        printf("\n");
    }
}
