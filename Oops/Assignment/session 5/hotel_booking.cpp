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

    double bill(double rate) const
    {
        return nights * rate;
    }

    double bill(double rate, double discount_percent) const
    {
        return bill(rate) * (100 - discount_percent) / 100;
    }

    double bill(double rate, double discount_percent, double gst_percent) const
    {
        return bill(rate, discount_percent) * (100 + gst_percent) / 100;
    }

    virtual double tariff() const
    {
        return 1000;
    }
};

class StandardRoom : public Room {
public:
    bool breakfast;

    double tariff() const override
    {
        return breakfast ? 1500 + 200 : 1500;
    }
};

class DeluxeRoom : public Room {
public:
    double ac_charge;

    void show_ac() const
    {
        std::cout << "AC charge: Rs " << ac_charge << '\n';
    }

    double tariff() const override
    {
        return 2500 + ac_charge;
    }
};

class SuiteRoom : public DeluxeRoom {
public:
    bool has_lounge;

    double tariff() const override
    {
        return has_lounge ? 4000 + 500 : 4000;
    }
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

    Room plain;
    plain.room_no = 1;
    plain.guest = "Meera";
    plain.nights = 2;

    std::cout << "\n--- Overloaded bill() ---\n";
    std::cout << "Rate only:        Rs " << plain.bill(2000) << '\n';
    std::cout << "With discount:    Rs " << plain.bill(2000, 10) << '\n';
    std::cout << "With discount+GST: Rs " << plain.bill(2000, 10, 12) << '\n';

    std::cout << "\n--- tariff() on objects ---\n";
    std::cout << "Room:     Rs " << plain.tariff() << '\n';
    std::cout << "Standard: Rs " << standard.tariff() << '\n';
    std::cout << "Deluxe:   Rs " << deluxe.tariff() << '\n';
    std::cout << "Suite:    Rs " << suite.tariff() << '\n';

    // Second room of each child type
    StandardRoom standard2;
    standard2.room_no = 102;
    standard2.guest = "Rohan";
    standard2.nights = 1;
    standard2.breakfast = false;

    DeluxeRoom deluxe2;
    deluxe2.room_no = 202;
    deluxe2.guest = "Isha";
    deluxe2.nights = 2;
    deluxe2.ac_charge = 800;

    SuiteRoom suite2;
    suite2.room_no = 302;
    suite2.guest = "Neel";
    suite2.nights = 2;
    suite2.ac_charge = 800;
    suite2.has_lounge = false;

    Room* rooms[6] = {&standard, &standard2, &deluxe, &deluxe2, &suite, &suite2};

    std::cout << "\n--- tariff() through Room* ---\n";
    double total = 0;
    for (int i = 0; i < 6; i++) {
        double t = rooms[i]->tariff();
        std::cout << "Room " << rooms[i]->room_no << ": Rs " << t << '\n';
        total += t;
    }
    std::cout << "Total daily income: Rs " << total << '\n';

    return 0;
}
