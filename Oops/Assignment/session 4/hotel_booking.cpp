#include <iostream>
#include <string>

class Room {
public:                      // everything public for now
    int room_no;
    std::string guest;
    int nights;

    void show() const
    {
        std::cout << "Room " << room_no << " | Guest: " << guest
                  << " | Nights: " << nights << '\n';
    }
};

class StandardRoom : public Room {
public:
    bool breakfast;
};

class DeluxeRoom : public Room {
public:
    double ac_charge;

    void show_ac() const
    {
        std::cout << "AC charge: Rs " << ac_charge << '\n';
    }
};

class SuiteRoom : public DeluxeRoom {
public:
    bool has_lounge;
};

// Any child of Room can be passed as a const Room&
double basic_bill(const Room& r, double rate)
{
    return r.nights * rate;
}

int main()
{
    StandardRoom standard;
    standard.room_no = 101;
    standard.guest = "Aarav";
    standard.nights = 2;
    standard.breakfast = true;

    DeluxeRoom deluxe;
    deluxe.room_no = 201;
    deluxe.guest = "Diya";
    deluxe.nights = 3;
    deluxe.ac_charge = 500;

    SuiteRoom suite;
    suite.room_no = 301;
    suite.guest = "Kabir";
    suite.nights = 1;
    suite.ac_charge = 800;
    suite.has_lounge = true;

    std::cout << std::boolalpha;    // print true/false, not 1/0

    std::cout << "--- Standard room ---\n";
    standard.show();
    std::cout << "Breakfast: " << standard.breakfast << '\n';

    std::cout << "\n--- Deluxe room ---\n";
    deluxe.show();
    deluxe.show_ac();

    std::cout << "\n--- Suite room ---\n";
    suite.show();       // inherited from Room
    suite.show_ac();    // inherited from DeluxeRoom
    std::cout << "All fields: " << suite.room_no << ", " << suite.guest << ", "
              << suite.nights << " night(s), AC Rs " << suite.ac_charge
              << ", lounge " << suite.has_lounge << '\n';

    std::cout << "\n--- Basic bills ---\n";
    std::cout << "Standard: Rs " << basic_bill(standard, 1500) << '\n';
    std::cout << "Deluxe:   Rs " << basic_bill(deluxe, 2500) << '\n';
    std::cout << "Suite:    Rs " << basic_bill(suite, 4000) << '\n';

    return 0;
}
