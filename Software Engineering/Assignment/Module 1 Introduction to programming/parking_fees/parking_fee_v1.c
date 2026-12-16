#include <stdio.h>

int main(void)
{
    char t = ' ';
    int h = 0, f = 0;

    printf("Vehicle type (T/F): ");
    scanf(" %c", &t);
    printf("Hours parked: ");
    scanf("%d", &h);

    if (h < 1) {
        printf("Error: hours must be at least 1\n");
    } else if (t == 'T') {
        f = (h - 1) * 10;
        printf("Fee: Rs. %d\n", f);
    } else if (t == 'F') {
        f = (h - 1) * 30;
        printf("Fee: Rs. %d\n", f);
    } else {
        printf("Error: type must be T or F\n");
    }

    return 0;
}
