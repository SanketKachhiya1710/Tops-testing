#include <iomanip>
#include <iostream>
#include <string>

class Flat {
public:                      // everything public for now
    int flat_no;
    std::string owner;
    double due;

    Flat();
    Flat(int no, std::string name, double amount);
    Flat(const Flat& other);
    ~Flat();

    void show();
    void pay_due(double amount);
    void add_fine(double amount);
};

Flat::Flat() : flat_no(0), owner("Vacant"), due(0) {}

Flat::Flat(int no, std::string name, double amount)
    : flat_no(no), owner(name), due(amount) {}

Flat::Flat(const Flat& other)
    : flat_no(other.flat_no), owner(other.owner + " (copy)"), due(other.due)
{
    std::cout << "Copy constructor called\n";
}

Flat::~Flat()
{
    std::cout << "Flat closed: " << flat_no << '\n';
}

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

// f is a copy of the caller's object, destroyed when the call ends
void print_receipt(Flat f)
{
    std::cout << "Receipt: ";
    f.show();
}

int main()
{
    std::cout << "--- Constructors ---\n";
    Flat vacant;
    Flat flat_a(106, "Isha", 1800);
    vacant.show();
    flat_a.show();

    std::cout << "\n--- Copy constructor ---\n";
    Flat flat_b = flat_a;
    flat_b.pay_due(500);
    flat_a.show();           // unchanged
    flat_b.show();

    std::cout << "\n--- Outer block starts ---\n";
    {
        Flat first(201, "Neel", 700);
        std::cout << "--- Inner block starts ---\n";
        {
            Flat second(202, "Tara", 900);
            Flat third(203, "Vivaan", 1100);
            std::cout << "--- Inner block ends ---\n";
        }
        std::cout << "--- Outer block ends ---\n";
    }
    std::cout << "--- After both blocks ---\n";

    std::cout << "\n--- Receipt call starts ---\n";
    print_receipt(flat_a);
    std::cout << "--- Receipt call ends ---\n";

    // Member function tests on one flat
    std::cout << "\n--- Pay and fine tests ---\n";
    Flat test(1, "Demo", 1200);
    test.show();
    test.pay_due(500);       // 700
    test.show();
    test.pay_due(5000);      // 0
    test.show();
    test.add_fine(200);      // 200
    test.show();

    // The register: five flats, each built by the constructor
    const int COUNT = 5;
    Flat flats[COUNT] = {
        {101, "Aarav", 1500},
        {102, "Diya", 2000},
        {103, "Kabir", 500},
        {104, "Meera", 3000},
        {105, "Rohan", 2500}
    };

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
