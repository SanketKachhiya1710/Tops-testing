#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

const int MAX_ITEMS = 50;
const int LOW_STOCK = 10;
const std::string FILE_NAME = "inventory.txt";

class Item {
private:
    std::string name;
    std::string category;
    double price;
    int quantity;

public:
    Item() : price(0), quantity(0) {}
    Item(std::string n, std::string c, double p, int q)
        : name(n), category(c), price(p), quantity(q) {}

    std::string get_name() const { return name; }
    std::string get_category() const { return category; }
    double get_price() const { return price; }
    int get_quantity() const { return quantity; }

    void set_name(const std::string& n) { name = n; }
    void set_category(const std::string& c) { category = c; }
    void set_price(double p) { if (p >= 0) price = p; }
    void set_quantity(int q) { if (q >= 0) quantity = q; }
};

class Inventory {
private:
    Item items[MAX_ITEMS];
    int count;

    // Position of the item with this name, or -1
    int find(const std::string& name) const
    {
        for (int i = 0; i < count; i++)
            if (items[i].get_name() == name)
                return i;
        return -1;
    }

public:
    Inventory() : count(0) {}

    // Read-only access: only add, edit, delete and load change the data
    int get_count() const { return count; }
    Item get_item(int i) const { return items[i]; }
    bool has_item(const std::string& name) const { return find(name) != -1; }

    void add_item(const Item& item)
    {
        if (count >= MAX_ITEMS) {
            std::cout << "Inventory full\n";
            return;
        }
        if (has_item(item.get_name())) {
            std::cout << "An item with that name already exists\n";
            return;
        }
        items[count] = item;
        count++;
    }

    void list_items() const
    {
        if (count == 0) {
            std::cout << "No items\n";
            return;
        }
        for (int i = 0; i < count; i++)
            std::cout << items[i].get_name() << " | " << items[i].get_category()
                      << " | Rs " << items[i].get_price()
                      << " x " << items[i].get_quantity() << '\n';
    }

    void edit_item(const std::string& name, double price, int quantity)
    {
        int i = find(name);
        if (i == -1) {
            std::cout << "Not found\n";
            return;
        }
        items[i].set_price(price);
        items[i].set_quantity(quantity);
    }

    void delete_item(const std::string& name)
    {
        int i = find(name);
        if (i == -1) {
            std::cout << "Not found\n";
            return;
        }
        for (; i < count - 1; i++)
            items[i] = items[i + 1];    // shift left, leaving no gap
        count--;
    }

    void low_stock_report() const
    {
        double total = 0;
        std::cout << "Low stock (below " << LOW_STOCK << "):\n";
        for (int i = 0; i < count; i++) {
            if (items[i].get_quantity() < LOW_STOCK)
                std::cout << "  " << items[i].get_name() << ": "
                          << items[i].get_quantity() << '\n';
            total += items[i].get_price() * items[i].get_quantity();
        }
        std::cout << "Total stock value: Rs " << total << '\n';
    }

    void save() const
    {
        std::ofstream file(FILE_NAME);
        if (!file) {
            std::cout << "Could not save\n";
            return;
        }
        file << std::fixed << std::setprecision(2);
        for (int i = 0; i < count; i++)
            file << items[i].get_name() << ' ' << items[i].get_category() << ' '
                 << items[i].get_price() << ' ' << items[i].get_quantity() << '\n';
    }

    void load()
    {
        std::ifstream file(FILE_NAME);
        if (!file)
            return;                     // no file yet: start empty

        std::string n, c;
        double p;
        int q;
        count = 0;
        while (count < MAX_ITEMS && file >> n >> c >> p >> q)
            items[count++] = Item(n, c, p, q);
    }
};

// Asks until a single word is typed. Returns false if input ends.
bool read_word(const std::string& prompt, std::string& word)
{
    std::string line, extra;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::istringstream in(line);
        if (in >> word && !(in >> extra))
            return true;
        std::cout << "Enter one word\n";
    }
    return false;
}

// Asks until a number of 0 or more is typed
template <typename T>
bool read_number(const std::string& prompt, T& value)
{
    std::string line, extra;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::istringstream in(line);
        if (in >> value && value >= 0 && !(in >> extra))
            return true;
        std::cout << "Enter a number, 0 or more\n";
    }
    return false;
}

// Sample run: add five items, edit the second, delete the first
void seed(Inventory& shop)
{
    shop.add_item(Item("Wrench", "Tools", 180, 15));
    shop.add_item(Item("Screws", "Fasteners", 1, 900));
    shop.add_item(Item("Drill", "Power", 2200, 6));
    shop.add_item(Item("Tape", "Supplies", 40, 60));
    shop.add_item(Item("Pliers", "Tools", 150, 12));
    shop.list_items();

    std::cout << "\nAfter editing the second and deleting the first:\n";
    shop.edit_item(shop.get_item(1).get_name(), 2, 750);
    shop.delete_item(shop.get_item(0).get_name());
    shop.list_items();
}

// Run with the word "seed" for the five sample items (replaces the file)
int main(int argc, char* argv[])
{
    Inventory shop;
    if (argc > 1 && std::string(argv[1]) == "seed") {
        seed(shop);
        shop.save();
        return 0;
    }
    shop.load();

    int choice = 0;
    do {
        std::cout << "\n1 Add  2 List  3 Edit  4 Delete  5 Low stock report  6 Exit\n";
        if (!read_number("Choice: ", choice))
            choice = 6;

        std::string name, category;
        double price;
        int quantity;

        switch (choice) {
        case 1:
            if (read_word("Name: ", name) && read_word("Category: ", category) &&
                read_number("Price: ", price) && read_number("Quantity: ", quantity))
                shop.add_item(Item(name, category, price, quantity));
            break;
        case 2:
            shop.list_items();
            break;
        case 3:
            if (!read_word("Name: ", name))
                break;
            if (!shop.has_item(name))
                std::cout << "Not found\n";
            else if (read_number("New price: ", price) &&
                     read_number("New quantity: ", quantity))
                shop.edit_item(name, price, quantity);
            break;
        case 4:
            if (read_word("Name: ", name))
                shop.delete_item(name);
            break;
        case 5:
            shop.low_stock_report();
            break;
        case 6:
            shop.save();
            break;
        default:
            std::cout << "Invalid choice\n";
        }
    } while (choice != 6);

    return 0;
}
