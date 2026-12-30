#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OFF_PEAK_RATE 800
#define PEAK_RATE 1200
#define WEEKEND_EXTRA 200
#define DISCOUNT_RATE 0.10
#define CANCEL_FEE_RATE 0.20
#define FIRST_ID 101
#define MAX_BOOKINGS 500
#define SLOTS 12
#define DAYS 7
#define FILE_NAME "bookings.txt"

struct Booking {
    int id, day, slot, hours;
    int active;               /* 1 = active, 0 = cancelled */
    char name[50];
    char phone[50];
    float amount, discount, payable;
};

struct Booking list[MAX_BOOKINGS];
int total = 0;
int nextId = FIRST_ID;
int board[DAYS + 1][SLOTS + 1];   /* 0 = free, else booking ID */

char *dayNames[] = {"", "Monday", "Tuesday", "Wednesday", "Thursday",
                    "Friday", "Saturday", "Sunday"};

/* throw away the rest of the line, return 1 if it had only spaces */
int clearLine(void)
{
    int c, clean = 1;
    while ((c = getchar()) != '\n' && c != EOF)
        if (c != ' ' && c != '\t' && c != '\r')
            clean = 0;
    return clean;
}

/* ask until a whole number between min and max is typed */
int readInt(char *prompt, char *error, int min, int max)
{
    int value, got;
    while (1) {
        printf("%s", prompt);
        got = scanf("%d", &value);
        if (got == EOF)
            exit(0);
        if (clearLine() && got == 1 && value >= min && value <= max)
            return value;
        printf("%s\n", error);
    }
}

void readWord(char *prompt, char *word)
{
    printf("%s", prompt);
    if (scanf("%49s", word) != 1)
        exit(0);
    clearLine();
}

int validPhone(char *phone)
{
    int i;
    if (strlen(phone) != 10)
        return 0;
    for (i = 0; i < 10; i++)
        if (phone[i] < '0' || phone[i] > '9')
            return 0;
    return 1;
}

int hourPrice(int day, int slot)
{
    int price = (slot <= 6) ? OFF_PEAK_RATE : PEAK_RATE;
    if (day >= 6)
        price += WEEKEND_EXTRA;
    return price;
}

/* mark (value = ID) or free (value = 0) the slots of a booking */
void fillBoard(struct Booking b, int value)
{
    int s;
    for (s = b.slot; s < b.slot + b.hours; s++)
        board[b.day][s] = value;
}

int findById(int id)
{
    int i;
    for (i = 0; i < total; i++)
        if (list[i].id == id)
            return i;
    return -1;
}

void weekBoard(void)
{
    int d, s;
    printf("\nDay ");
    for (s = 1; s <= SLOTS; s++)
        printf("%5d", s);
    printf("\n");
    for (d = 1; d <= DAYS; d++) {
        printf("%.3s ", dayNames[d]);
        for (s = 1; s <= SLOTS; s++) {
            if (board[d][s] == 0)
                printf("%5s", "--");
            else
                printf("%5d", board[d][s]);
        }
        printf("\n");
    }
}

void newBooking(void)
{
    struct Booking b;
    int s;

    if (total >= MAX_BOOKINGS) {
        printf("Booking list is full.\n");
        return;
    }
    b.day = readInt("Day (1=Mon ... 7=Sun): ", "Day must be 1 to 7", 1, DAYS);
    b.slot = readInt("Start slot (1-12): ", "Slot must be 1 to 12", 1, SLOTS);
    b.hours = readInt("Hours (1-3): ", "Hours must be 1 to 3", 1, 3);
    readWord("Name: ", b.name);
    readWord("Phone: ", b.phone);
    while (!validPhone(b.phone)) {
        printf("Phone must be exactly 10 digits\n");
        readWord("Phone: ", b.phone);
    }

    if (b.slot + b.hours - 1 > SLOTS) {
        printf("Rejected: booking would end after midnight.\n");
        return;
    }
    for (s = b.slot; s < b.slot + b.hours; s++) {
        if (board[b.day][s] != 0) {
            printf("Rejected: slot %d is already booked (ID %d).\n",
                   s, board[b.day][s]);
            return;
        }
    }

    b.amount = 0;
    for (s = b.slot; s < b.slot + b.hours; s++)
        b.amount += hourPrice(b.day, s);
    b.discount = (b.hours == 3) ? b.amount * DISCOUNT_RATE : 0;
    b.payable = b.amount - b.discount;
    b.id = nextId++;
    b.active = 1;
    list[total++] = b;
    fillBoard(b, b.id);

    printf("\n----- RECEIPT -----\n");
    printf("Booking ID : %d\n", b.id);
    printf("Name       : %s\n", b.name);
    printf("Phone      : %s\n", b.phone);
    printf("Day        : %s\n", dayNames[b.day]);
    printf("Slots      : %d to %d\n", b.slot, b.slot + b.hours - 1);
    printf("Amount     : Rs. %.2f\n", b.amount);
    printf("Discount   : Rs. %.2f\n", b.discount);
    printf("Payable    : Rs. %.2f\n", b.payable);
}

void cancelBooking(void)
{
    int id, i;
    float fee;

    id = readInt("Booking ID: ", "Enter a valid number", 1, 1000000);
    i = findById(id);
    if (i == -1 || !list[i].active) {
        printf("No active booking with ID %d\n", id);
        return;
    }
    list[i].active = 0;
    fillBoard(list[i], 0);
    fee = list[i].payable * CANCEL_FEE_RATE;
    printf("Booking %d cancelled.\n", id);
    printf("Fee    : Rs. %.2f\n", fee);
    printf("Refund : Rs. %.2f\n", list[i].payable - fee);
}

void searchBooking(void)
{
    char key[50];
    int i, found = 0;

    readWord("Name or phone: ", key);
    for (i = 0; i < total; i++) {
        if (list[i].active && (strcmp(list[i].name, key) == 0 ||
                               strcmp(list[i].phone, key) == 0)) {
            printf("ID %d | %s | %s | slots %d to %d | Rs. %.2f\n",
                   list[i].id, list[i].name, dayNames[list[i].day],
                   list[i].slot, list[i].slot + list[i].hours - 1,
                   list[i].payable);
            found = 1;
        }
    }
    if (!found)
        printf("No booking found\n");
}

void dayReport(void)
{
    int day, s, i, hours = 0;
    float collection = 0;

    day = readInt("Day (1=Mon ... 7=Sun): ", "Day must be 1 to 7", 1, DAYS);
    printf("\nReport for %s\n", dayNames[day]);
    for (s = 1; s <= SLOTS; s++) {
        if (board[day][s] == 0)
            continue;
        hours++;
        i = findById(board[day][s]);
        if (list[i].slot == s) {   /* print each booking only once */
            printf("ID %d | %s | slots %d to %d | Rs. %.2f\n",
                   list[i].id, list[i].name, s, s + list[i].hours - 1,
                   list[i].payable);
            collection += list[i].payable;
        }
    }
    printf("Booked hours : %d of %d\n", hours, SLOTS);
    printf("Occupancy    : %.1f%%\n", hours * 100.0 / SLOTS);
    printf("Collection   : Rs. %.2f\n", collection);
}

void saveData(void)
{
    int i;
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Could not save the file.\n");
        return;
    }
    for (i = 0; i < total; i++)
        fprintf(fp, "%d %d %d %d %d %s %s %.2f %.2f %.2f\n",
                list[i].id, list[i].day, list[i].slot, list[i].hours,
                list[i].active, list[i].name, list[i].phone,
                list[i].amount, list[i].discount, list[i].payable);
    fclose(fp);
    printf("Saved. Bye!\n");
}

void loadData(void)
{
    struct Booking b;
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;                    /* no file yet: empty week */
    while (total < MAX_BOOKINGS &&
           fscanf(fp, "%d %d %d %d %d %49s %49s %f %f %f",
                  &b.id, &b.day, &b.slot, &b.hours, &b.active,
                  b.name, b.phone, &b.amount, &b.discount,
                  &b.payable) == 10) {
        list[total++] = b;
        if (b.active)
            fillBoard(b, b.id);
        if (b.id >= nextId)
            nextId = b.id + 1;
    }
    fclose(fp);
}

int main(void)
{
    int choice;

    loadData();
    do {
        printf("\n===== Kick & Bat Turf =====\n");
        printf("1 Week board\n2 New booking\n3 Cancel booking\n");
        printf("4 Search booking\n5 Day report\n6 Save & Exit\n");
        choice = readInt("Choice: ", "Choice must be 1 to 6", 1, 6);
        switch (choice) {
        case 1: weekBoard(); break;
        case 2: newBooking(); break;
        case 3: cancelBooking(); break;
        case 4: searchBooking(); break;
        case 5: dayReport(); break;
        case 6: saveData(); break;
        }
    } while (choice != 6);
    return 0;
}
