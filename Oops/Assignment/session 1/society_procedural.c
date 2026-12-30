#include <stdio.h>
#include <stdlib.h>

#define FLATS 5

/* All flat data lives in global arrays: any function can change it */
int flat_no[FLATS];
char owner[FLATS][30];
int due[FLATS];

void show_all(void)
{
    int i;

    printf("\n%-8s %-20s %s\n", "Flat", "Owner", "Due (Rs)");
    for (i = 0; i < FLATS; i++)
        printf("%-8d %-20s %d\n", flat_no[i], owner[i], due[i]);
}

void pay_due(int index, int amount)
{
    if (index < 0 || index >= FLATS || amount <= 0 || amount > due[index]) {
        printf("\nPayment rejected.\n");
        return;
    }
    due[index] -= amount;
}

/* Empty parameter list, yet it can still wipe every due */
void bad_discount(void)
{
    int i;

    for (i = 0; i < FLATS; i++)
        due[i] = 0;
}

/* Stop cleanly if input ends or is not the expected type */
static void check(int items_read)
{
    if (items_read != 1) {
        printf("\nInvalid input.\n");
        exit(1);
    }
}

int main(void)
{
    int i;

    for (i = 0; i < FLATS; i++) {
        printf("\nFlat %d of %d\n", i + 1, FLATS);
        printf("Flat number: ");
        check(scanf("%d", &flat_no[i]));
        printf("Owner name (no spaces): ");
        check(scanf("%29s", owner[i]));
        do {
            printf("Monthly due (500-3000): ");
            check(scanf("%d", &due[i]));
        } while (due[i] < 500 || due[i] > 3000);
    }

    pay_due(0, 500);

    printf("\n--- Before both changes ---");
    show_all();

    bad_discount();
    due[0] = -999;   /* direct write: nothing stops it */

    printf("\n--- After both changes ---");
    show_all();

    return 0;
}
