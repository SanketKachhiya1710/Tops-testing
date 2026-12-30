#include <iomanip>
#include <iostream>
#include <string>

class Flat {
public:                      // everything public for now
    int flat_no = 0;
    std::string owner;
    double due = 0;

    void show();
    void pay_due(double amount);
    void add_fine(double amount);
};

void Flat::show()
{
    std::cout << "Flat " << flat_no << " | " << owner << " | Due: Rs "
              << std::fixed << std::setprecision(2) << due << '\n';
}

// Paying more than the due leaves 0, never a negative due
void Flat::pay_due(double amount)
{
    if (amount <= 0) {
        std::cout << "Amount must be above 0.\n";
        return;
    }
    due = (amount >= due) ? 0 : due - amount;
}

void Flat::add_fine(double amount)
{
    if (amount <= 0) {
        std::cout << "Amount must be above 0.\n";
        return;
    }
    due += amount;
}

int main()
{
    // One flat: create it, set its members, test the functions
    Flat test;
    test.flat_no = 1;
    test.owner = "Demo";
    test.add_fine(1200);     // opening due
    test.show();
    test.pay_due(500);       // 700
    test.show();
    test.pay_due(5000);      // 0
    test.show();
    test.add_fine(200);      // 200
    test.show();

    // The register: five flats
    const int COUNT = 5;
    const std::string names[COUNT] = {"Aarav", "Diya", "Kabir", "Meera", "Rohan"};
    const double opening[COUNT] = {1500, 2000, 500, 3000, 2500};
    Flat flats[COUNT];

    for (int i = 0; i < COUNT; i++) {
        flats[i].flat_no = 101 + i;
        flats[i].owner = names[i];
        flats[i].add_fine(opening[i]);
    }

    std::cout << "\n--- Register ---\n";
    double total = 0;
    for (int i = 0; i < COUNT; i++) {
        flats[i].show();
        total += flats[i].due;
    }
    std::cout << "Total outstanding: Rs " << total << '\n';

    // Menu: stops at 0 (or at input that is not a number)
    int number;
    while (true) {
        std::cout << "\nFlat number (101-105, 0 to finish): ";
        if (!(std::cin >> number) || number == 0)
            break;

        int index = -1;
        for (int i = 0; i < COUNT; i++)
            if (flats[i].flat_no == number)
                index = i;
        if (index == -1) {
            std::cout << "No such flat.\n";
            continue;
        }

        int choice;
        std::cout << "1 = pay due, 2 = add fine, 0 = finish: ";
        if (!(std::cin >> choice) || choice == 0)
            break;
        if (choice != 1 && choice != 2) {
            std::cout << "Invalid choice.\n";
            continue;
        }

        double amount;
        std::cout << "Amount: ";
        if (!(std::cin >> amount))
            break;

        if (choice == 1)
            flats[index].pay_due(amount);
        else
            flats[index].add_fine(amount);
        flats[index].show();
    }

    std::cout << "\n--- Final register ---\n";
    for (int i = 0; i < COUNT; i++)
        flats[i].show();

    return 0;
}
