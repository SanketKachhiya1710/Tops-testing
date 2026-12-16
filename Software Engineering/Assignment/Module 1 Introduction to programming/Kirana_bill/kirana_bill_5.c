#include <stdio.h>

#define GST_PERCENT 5

int main(void)
{
    char code, member;
    int quantity;
    float rate = 0;
    float subtotal, discount_percent, discount, member_off = 0;
    float taxable, gst, grand_total;

    printf("SHREE GANESH KIRANA STORE\n");
    printf("City: Ahmedabad\n");
    printf("Ph: 90********\n");
    printf("--------------------------------\n");
    printf("A = Rice Rs.80, B = Dal Rs.120, C = Oil Rs.150\n");

    printf("Item code: ");
    scanf(" %c", &code);
    printf("Quantity: ");
    scanf("%d", &quantity);
    printf("Member? (Y/N): ");
    scanf(" %c", &member);

    /* 1. Rate from the item code */
    switch (code) {
    case 'A':
        rate = 80.00f;
        break;
    case 'B':
        rate = 120.00f;
        break;
    case 'C':
        rate = 150.00f;
        break;
    default:
        printf("Invalid item code\n");
        return 0;   /* stop here, so no bill is printed */
    }
    subtotal = quantity * rate;

    /* 2. Discount ladder */
    if (subtotal > 500) {
        discount_percent = 10;
    } else if (subtotal > 200) {
        discount_percent = 5;
    } else {
        discount_percent = 0;
    }
    discount = subtotal * discount_percent / 100.0;

    /* 3. Member rule */
    if (member == 'Y') {
        if (subtotal > 300) {
            member_off = 10;
        }
    }

    /* 4. GST after all discounts */
    taxable = subtotal - discount - member_off;
    gst = taxable * GST_PERCENT / 100.0;
    grand_total = taxable + gst;

    printf("--------------------------------\n");
    printf("TAX INVOICE\n");
    printf("Item\tQty\tRate\tTotal\n");
    printf("%c\t%d\t%.2f\t%.2f\n", code, quantity, rate, subtotal);
    printf("--------------------------------\n");
    printf("Subtotal:        Rs. %.2f\n", subtotal);
    printf("Discount (%.0f%%):   Rs. %.2f\n", discount_percent, discount);
    printf("Member discount: Rs. %.2f\n", member_off);
    printf("GST (%d%%):        Rs. %.2f\n", GST_PERCENT, gst);
    printf("Grand Total:     Rs. %.2f\n", grand_total);
    printf("Thank you, visit again\n");
    return 0;
}
