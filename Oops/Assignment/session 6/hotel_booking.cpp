#include <iostream>
#include <string>

// Abstract: it has a pure virtual function, so no plain Room can be created
class Room {
private:
    int room_no;
    std::string guest;
    int nights;

public:
    Room(int no, std::string name, int n) : room_no(no), guest(name), nights(1)
    {
        set_nights(n);
    }

    int get_room_no() const { return room_no; }
    std::string get_guest() const { return guest; }
    int get_nights() const { return nights; }

    void set_nights(int n)
    {
        if (n < 1) {
            std::cout << "Rejected nights = " << n << ", keeping " << get_nights() << '\n';
            return;
        }
        nights = n;
    }

    void show() const
    {
        std::cout << "Room " << get_room_no() << " | Guest: " << get_guest()
                  << " | Nights: " << get_nights() << '\n';
    }

    double bill(double rate) const
    {
        return get_nights() * rate;
    }

    double bill(double rate, double discount_percent) const
    {
        return bill(rate) * (100 - discount_percent) / 100;
    }

    double bill(double rate, double discount_percent, double gst_percent) const
    {
        return bill(rate, discount_percent) * (100 + gst_percent) / 100;
    }

    virtual double tariff() const = 0;    // no body: each child must provide one
};

class StandardRoom : public Room {
protected:
    bool breakfast;

public:
    StandardRoom(int no, std::string name, int n) : Room(no, name, n), breakfast(false) {}

    void set_breakfast(bool value) { breakfast = value; }

    void show() const
    {
        Room::show();
        std::cout << "Breakfast: " << (breakfast ? "yes" : "no") << '\n';
    }

    double tariff() const override
    {
        return breakfast ? 1500 + 200 : 1500;
    }
};

class DeluxeRoom : public Room {
protected:
    double ac_charge;

public:
    DeluxeRoom(int no, std::string name, int n) : Room(no, name, n), ac_charge(0) {}

    void set_ac_charge(double value) { ac_charge = value; }

    void show_ac() const
    {
        std::cout << "AC charge: Rs " << ac_charge << '\n';
    }

    void show() const
    {
        Room::show();
        show_ac();
    }

    double tariff() const override
    {
        return 2500 + ac_charge;
    }
};

class SuiteRoom : public DeluxeRoom {
protected:
    bool has_lounge;

public:
    SuiteRoom(int no, std::string name, int n) : DeluxeRoom(no, name, n), has_lounge(false) {}

    void set_has_lounge(bool value) { has_lounge = value; }

    void show() const
    {
        DeluxeRoom::show();
        std::cout << "Lounge: " << (has_lounge ? "yes" : "no") << '\n';
    }

    double tariff() const override
    {
        // ac_charge is protected in DeluxeRoom, so this child can read it
        return 4000 + ac_charge + (has_lounge ? 500 : 0);
    }
};

// Any child of Room can be passed as a const Room&
double basic_bill(const Room& r, double rate)
{
    return r.get_nights() * rate;
}

int main()
{
    StandardRoom standard(101, "Aarav", 2);
    standard.set_breakfast(true);

    DeluxeRoom deluxe(201, "Diya", 3);
    deluxe.set_ac_charge(500);

    SuiteRoom suite(301, "Kabir", 1);
    suite.set_ac_charge(800);
    suite.set_has_lounge(true);

    std::cout << "--- Standard room ---\n";
    standard.show();

    std::cout << "\n--- Deluxe room ---\n";
    deluxe.show();

    std::cout << "\n--- Suite room ---\n";
    std::cout << "Room number: " << suite.get_room_no() << '\n';  // from Room
    suite.show_ac();                                             // from DeluxeRoom
    suite.show();

    std::cout << "\n--- Basic bills ---\n";
    std::cout << "Standard: Rs " << basic_bill(standard, 1500) << '\n';
    std::cout << "Deluxe:   Rs " << basic_bill(deluxe, 2500) << '\n';
    std::cout << "Suite:    Rs " << basic_bill(suite, 4000) << '\n';

    std::cout << "\n--- Overloaded bill() ---\n";
    std::cout << "Rate only:         Rs " << standard.bill(2000) << '\n';
    std::cout << "With discount:     Rs " << standard.bill(2000, 10) << '\n';
    std::cout << "With discount+GST: Rs " << standard.bill(2000, 10, 12) << '\n';

    std::cout << "\n--- set_nights() checks ---\n";
    standard.set_nights(0);
    standard.set_nights(-3);
    std::cout << "Nights now: " << standard.get_nights() << '\n';

    // Second room of each child type
    StandardRoom standard2(102, "Rohan", 1);

    DeluxeRoom deluxe2(202, "Isha", 2);
    deluxe2.set_ac_charge(800);

    SuiteRoom suite2(302, "Neel", 2);
    suite2.set_ac_charge(800);

    Room* rooms[6] = {&standard, &standard2, &deluxe, &deluxe2, &suite, &suite2};

    std::cout << "\n--- tariff() through Room* ---\n";
    double total = 0;
    for (int i = 0; i < 6; i++) {
        double t = rooms[i]->tariff();
        std::cout << "Room " << rooms[i]->get_room_no() << ": Rs " << t << '\n';
        total += t;
    }
    std::cout << "Total daily income: Rs " << total << '\n';

    return 0;
}
