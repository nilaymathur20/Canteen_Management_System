#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Text ko small letters mein convert karta hai
inline string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
    return s;
}

// First letter capital karta hai
inline string capitalize(string s) {
    s = toLower(s);

    if (s.length() > 0) {
        s[0] = toupper((unsigned char)s[0]);
    }

    return s;
}

// User se text input lena
inline string readText(string message) {
    string s;

    cout << message;
    getline(cin, s);

    return s;
}

// User se number input lena
inline double readNumber(string message) {
    double n;

    cout << message;

    if (!(cin >> n)) {
        if (cin.eof()) exit(0);   // input band ho gaya to program band
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }

    cin.ignore(1000, '\n');
    return n;
}

// Base Class
class FoodItem {
private:
    int id;
    string name;
    double price;
    string category;
    bool available;

    static int count;

public:

    // Default Constructor
    FoodItem();

    // Parameterized Constructor
    FoodItem(int i, string n, double p, string c, bool a = true);

    // Virtual Destructor
    virtual ~FoodItem();

    // Virtual Function
    virtual string typeNote() const;

    // Getters
    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    double getPrice() const {
        return price;
    }

    string getCategory() const {
        return category;
    }

    bool isAvailable() const {
        return available;
    }

    // Static Function
    static int getCount() {
        return count;
    }

    // Setters
    void setPrice(double p) {
        price = p;
    }

    void setAvailable(bool a) {
        available = a;
    }

    // File mein save karne ke liye
    string toFileLine() const;

    // Friend Functions
    friend ostream& operator<<(ostream &out, const FoodItem &f);

    friend bool compareByName(const FoodItem *a, const FoodItem *b);
    friend bool compareByPrice(const FoodItem *a, const FoodItem *b);
    friend bool compareByCategory(const FoodItem *a, const FoodItem *b);
};

// Friend function declarations
ostream& operator<<(ostream &out, const FoodItem &f);

bool compareByName(const FoodItem *a, const FoodItem *b);
bool compareByPrice(const FoodItem *a, const FoodItem *b);
bool compareByCategory(const FoodItem *a, const FoodItem *b);

// Derived Class 1
class Snack : public FoodItem {
public:
    Snack(int i, string n, double p, string c, bool a)
        : FoodItem(i, n, p, c, a) {}

    string typeNote() const override {
        return "Quick bite";
    }
};

// Derived Class 2
class Meal : public FoodItem {
public:
    Meal(int i, string n, double p, string c, bool a)
        : FoodItem(i, n, p, c, a) {}

    string typeNote() const override {
        return "Full meal";
    }
};

// Derived Class 3
class Drink : public FoodItem {
public:
    Drink(int i, string n, double p, string c, bool a)
        : FoodItem(i, n, p, c, a) {}

    string typeNote() const override {
        return "Beverage";
    }
};

// Category ke according object create karna
FoodItem* createItem(int id, string name, double price,
                     string category, bool available);

// Static variable
int FoodItem::count = 0;

// Default Constructor
FoodItem::FoodItem() {
    id = 0;
    name = "";
    price = 0;
    category = "";
    available = true;

    count++;
}

// Parameterized Constructor
FoodItem::FoodItem(int i, string n, double p, string c, bool a) {
    id = i;
    name = n;
    price = p;
    category = c;
    available = a;

    count++;
}

// Destructor
FoodItem::~FoodItem() {
    count--;
}

// Virtual Function
string FoodItem::typeNote() const {
    return "General item";
}

// File ke liye data convert karna
string FoodItem::toFileLine() const {
    stringstream ss;

    ss << id << "|"
       << name << "|"
       << price << "|"
       << category << "|"
       << available;

    return ss.str();
}

// Friend Function: Display Food Item
ostream& operator<<(ostream &out, const FoodItem &f) {

    out << left
        << setw(5) << f.id
        << setw(20) << f.name
        << setw(10) << f.price
        << setw(12) << f.category
        << setw(12) << (f.available ? "Available" : "Sold Out")
        << f.typeNote();

    return out;
}

// Sort by Name
bool compareByName(const FoodItem *a, const FoodItem *b) {
    return toLower(a->getName()) < toLower(b->getName());
}

// Sort by Price
bool compareByPrice(const FoodItem *a, const FoodItem *b) {
    return a->getPrice() < b->getPrice();
}

// Sort by Category
bool compareByCategory(const FoodItem *a, const FoodItem *b) {
    return a->getCategory() < b->getCategory();
}

// Create object according to category
FoodItem* createItem(int id, string name, double price,
                     string category, bool available) {

    string c = toLower(category);

    if (c == "snacks") {
        return new Snack(id, name, price, category, available);
    }

    else if (c == "meals") {
        return new Meal(id, name, price, category, available);
    }

    else if (c == "drinks") {
        return new Drink(id, name, price, category, available);
    }

    else {
        return new FoodItem(id, name, price, category, available);
    }
}

class Menu {

private:

    // Food items store karne ke liye
    vector<FoodItem*> items;

    // File ka naam
    string fileName;

    // Copy constructor and assignment private
    Menu(const Menu&);
    Menu& operator=(const Menu&);

    // Helper functions
    int findIndex(int id) const;

    bool nameExists(string name, int ignoreId = -1) const;

    int askForIndex(string message) const;

    void printTable(const vector<FoodItem*>& list) const;

public:

    // Constructor
    Menu(string file = "menu.txt");

    // Destructor
    ~Menu();

    // File Handling
    void load();

    void save() const;

    // Feature 1: Add Item
    void addItem();

    // Feature 2: View Menu
    void viewMenu() const;

    // Feature 3: Update Price
    void updatePrice();

    // Feature 4: Edit Item
    void editItem();

    // Feature 5: Delete Item
    void deleteItem();

    // Feature 6: Search Item
    void searchItem() const;

    // Feature 7: Category Wise Menu
    void viewByCategory() const;

    // Feature 8: Availability Change
    void toggleAvailability();

    // Feature 9: Sorted Menu
    void viewSorted() const;

    // Available items for future order module
    vector<FoodItem*> getAvailableItems() const;

    // Mark an item as Sold Out (used by the orders module)
    void markSoldOut(int id);

    // Mark an item as Available again (used by the orders module)
    void markAvailable(int id);

};

// Constructor
Menu::Menu(string file) {
    fileName = file;
    load();
}

// Destructor
Menu::~Menu() {
    for (int i = 0; i < items.size(); i++) {
        delete items[i];
    }
}

// File se data load karna
void Menu::load() {

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Add items in Menu Management to start taking orders.\n";
        return;
    }

    string line;

    while (getline(file, line)) {

        // Windows ka extra '\r' hatao
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }

        if (line.empty()) continue;

        stringstream ss(line);

        string id, name, price, category, available;

        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, price, '|');
        getline(ss, category, '|');
        getline(ss, available, '|');

        try {
            items.push_back(
                createItem(stoi(id), name, stod(price),
                           category, available != "0")
            );
        }
        catch (...) {
            // Invalid line ko ignore karo
        }
    }

    file.close();
}

// File mein data save karna
void Menu::save() const {

    ofstream file(fileName);

    for (int i = 0; i < items.size(); i++) {
        file << items[i]->toFileLine() << endl;
    }

    file.close();
}

// ID se item find karna
int Menu::findIndex(int id) const {

    for (int i = 0; i < items.size(); i++) {

        if (items[i]->getId() == id) {
            return i;
        }
    }

    return -1;
}

// Duplicate name check
bool Menu::nameExists(string name, int ignoreId) const {

    for (int i = 0; i < items.size(); i++) {

        if (items[i]->getId() != ignoreId &&
            toLower(items[i]->getName()) == toLower(name)) {

            return true;
        }
    }

    return false;
}

// ID input lena
int Menu::askForIndex(string message) const {

    int id = (int)readNumber(message);

    int index = findIndex(id);

    if (index == -1) {
        cout << "Item nahi mila!\n";
    }

    return index;
}

// Table print karna
void Menu::printTable(const vector<FoodItem*>& list) const {

    cout << "\n";
    cout << "---------------------------------------------------------------\n";

    cout << left
         << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Price"
         << setw(12) << "Category"
         << setw(12) << "Status"
         << "Type\n";

    cout << "---------------------------------------------------------------\n";

    for (int i = 0; i < list.size(); i++) {
        cout << *list[i] << endl;
    }

    cout << "---------------------------------------------------------------\n";
}

// 1. Add Item
void Menu::addItem() {

    string name = readText("Item Name: ");

    if (name.empty() || name.find('|') != string::npos) {
        cout << "Invalid name!\n";
        return;
    }

    if (nameExists(name)) {
        cout << "Item already exists!\n";
        return;
    }

    double price = readNumber("Enter Price: ");

    if (price <= 0) {
        cout << "Invalid price!\n";
        return;
    }

    string category = readText("Category (Snacks/Meals/Drinks): ");

    if (category.empty() || category.find('|') != string::npos) {
        cout << "Invalid category!\n";
        return;
    }

    category = capitalize(category);

    // Sabse bada ID dhoondo, usse +1 karo (duplicate ID nahi banegi)
    int id = 1;

    for (int i = 0; i < items.size(); i++) {
        if (items[i]->getId() >= id) {
            id = items[i]->getId() + 1;
        }
    }

    items.push_back(
        createItem(id, name, price, category, true)
    );

    save();

    cout << "Item added successfully!\n";
}

// 2. View Menu
void Menu::viewMenu() const {

    if (items.empty()) {
        cout << "Menu is empty!\n";
        return;
    }

    printTable(items);

    cout << "Total Items: " << items.size() << endl;
}

// 3. Update Price
void Menu::updatePrice() {

    if (items.empty()) {
        cout << "Menu is empty!\n";
        return;
    }

    printTable(items);

    int index = askForIndex("Enter Item ID: ");

    if (index == -1) return;

    double price = readNumber("Enter New Price: ");

    if (price <= 0) {
        cout << "Invalid price!\n";
        return;
    }

    items[index]->setPrice(price);

    save();

    cout << "Price updated successfully!\n";
}

// 4. Edit Item
void Menu::editItem() {

    if (items.empty()) {
        cout << "Menu is empty!\n";
        return;
    }

    printTable(items);

    int index = askForIndex("Enter Item ID: ");

    if (index == -1) return;

    string name = readText("Enter New Name (Enter to skip): ");

    if (!name.empty()) {

        if (name.find('|') != string::npos ||
            nameExists(name, items[index]->getId())) {

            cout << "Invalid or duplicate name!\n";
            return;
        }
    }
    else {
        name = items[index]->getName();
    }

    string category = readText("Enter New Category (Enter to skip): ");

    if (!category.empty()) {

        if (category.find('|') != string::npos) {
            cout << "Invalid category!\n";
            return;
        }

        category = capitalize(category);
    }
    else {
        category = items[index]->getCategory();
    }

    FoodItem* newItem = createItem(
        items[index]->getId(),
        name,
        items[index]->getPrice(),
        category,
        items[index]->isAvailable()
    );

    delete items[index];

    items[index] = newItem;

    save();

    cout << "Item updated successfully!\n";
}

// 5. Delete Item
void Menu::deleteItem() {

    if (items.empty()) {
        cout << "Menu is empty!\n";
        return;
    }

    printTable(items);

    int index = askForIndex("Enter Item ID: ");

    if (index == -1) return;

    string answer = readText("Are you sure? (y/n): ");

    if (toLower(answer) != "y") {
        cout << "Delete cancelled!\n";
        return;
    }

    delete items[index];

    items.erase(items.begin() + index);

    save();

    cout << "Item deleted successfully!\n";
}

// 6. Search Item
void Menu::searchItem() const {

    string name = toLower(readText("Enter item name: "));

    vector<FoodItem*> result;

    for (int i = 0; i < items.size(); i++) {

        if (toLower(items[i]->getName()).find(name) != string::npos) {
            result.push_back(items[i]);
        }
    }

    if (result.empty()) {
        cout << "Item not found!\n";
    }
    else {
        printTable(result);
    }
}

// 7. Category Wise Menu
void Menu::viewByCategory() const {

    string category = toLower(readText("Enter Category: "));

    vector<FoodItem*> result;

    for (int i = 0; i < items.size(); i++) {

        if (toLower(items[i]->getCategory()) == category) {
            result.push_back(items[i]);
        }
    }

    if (result.empty()) {
        cout << "No item found!\n";
    }
    else {
        printTable(result);
    }
}

// 8. Available / Sold Out
void Menu::toggleAvailability() {

    if (items.empty()) {
        cout << "Menu is empty!\n";
        return;
    }

    printTable(items);

    int index = askForIndex("Enter Item ID: ");

    if (index == -1) return;

    bool status = !items[index]->isAvailable();

    items[index]->setAvailable(status);

    save();

    cout << "Status updated successfully!\n";
}

// 9. Sorted Menu
void Menu::viewSorted() const {

    if (items.empty()) {
        cout << "Menu is empty!\n";
        return;
    }

    cout << "\n1. Sort by Name";
    cout << "\n2. Sort by Price";
    cout << "\n3. Sort by Category\n";

    int choice = (int)readNumber("Enter Choice: ");

    vector<FoodItem*> temp = items;

    if (choice == 1) {
        sort(temp.begin(), temp.end(), compareByName);
    }
    else if (choice == 2) {
        sort(temp.begin(), temp.end(), compareByPrice);
    }
    else if (choice == 3) {
        sort(temp.begin(), temp.end(), compareByCategory);
    }
    else {
        cout << "Invalid choice!\n";
        return;
    }

    printTable(temp);
}

// Mark item as Sold Out
void Menu::markSoldOut(int id) {
    int index = findIndex(id);
    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }
    items[index]->setAvailable(false);
    save();
    cout << "Item marked as Sold Out.\n";
}

// Mark item as Available again
void Menu::markAvailable(int id) {
    int index = findIndex(id);
    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }
    items[index]->setAvailable(true);
    save();
    cout << "Item marked as Available.\n";
}

// Available items return karna
vector<FoodItem*> Menu::getAvailableItems() const {

    vector<FoodItem*> result;

    for (int i = 0; i < items.size(); i++) {

        if (items[i]->isAvailable()) {
            result.push_back(items[i]);
        }
    }

    return result;
}

class OrderItem {
    int foodId;
    std::string name;
    long long unitPaise;
    int quantity;

public:
    OrderItem(int id, std::string name, double price, int quantity);
    long long subtotal() const;
    void print(std::ostream& out) const;
    void save(std::ostream& out) const;
};

class Order {
public:
    enum class Status { Pending, Completed, Cancelled };

    Order(int number, std::string customer, std::string timestamp);
    int id() const { return number; }
    bool empty() const { return items.empty(); }
    void add(const OrderItem& item);
    void complete();
    void cancel();
    long long total() const;
    void summary(std::ostream& out) const;
    void receipt(std::ostream& out) const;
    void save(std::ostream& out) const;

private:
    int number;
    std::string customer;
    std::string timestamp;
    std::vector<OrderItem> items;
    Status status = Status::Pending;

    void requirePending() const;
    const char* statusName() const;
};

class OrderBook {
    std::vector<Order> orders;
    std::string file;
public:
    explicit OrderBook(std::string path = "orders.txt");
    int nextId() const;
    Order& find(int id);
    void place(const Order& order);
    void list() const;
    void save() const;
};

class OrderManager {
    const Menu& menu;
    void takeOrder(OrderBook& book) const;
    void run(bool taking) const;
public:
    explicit OrderManager(const Menu& menu) : menu(menu) {}
    void takeOrders() const { run(true); }
    void manageOrders() const { run(false); }
};

namespace {
    string money(long long paise) {
        ostringstream out;
        out << paise / 100 << '.' << setfill('0') << setw(2) << paise % 100;
        return out.str();
    }

    bool validName(const string& name) {
        return name.find_first_not_of(" \t") != string::npos &&
               name.find_first_of("|\r\n") == string::npos;
    }

    template<typename T>
    T parse(const string& text) {
        istringstream input(text);
        T value;
        char extra;
        if (!(input >> value) || input >> extra)
            throw invalid_argument("Invalid number.");
        return value;
    }

    int readInt(const string& prompt) {
        string text = readText(prompt);
        if (!cin) return 0;
        return parse<int>(text);
    }

    string now() {
        time_t current = time(nullptr);
        ostringstream out;
        out << put_time(localtime(&current), "%Y-%m-%d %H:%M");
        return out.str();
    }
}

OrderItem::OrderItem(int id, string name, double price, int quantity)
    : foodId(id), name(name), quantity(quantity) {
    if (id <= 0 || !validName(name) || quantity <= 0 ||
        !isfinite(price) || price < 0 || price * 100 >= numeric_limits<long long>::max())
        throw invalid_argument("Invalid item, price or quantity.");
    unitPaise = llround(price * 100);
    if (unitPaise > numeric_limits<long long>::max() / quantity)
        throw overflow_error("Item total is too large.");
}

long long OrderItem::subtotal() const {
    return unitPaise * quantity;
}

void OrderItem::print(ostream& out) const {
    out << name << "  " << quantity << " x " << money(unitPaise)
        << " = Rs " << money(subtotal()) << '\n';
}

void OrderItem::save(ostream& out) const {
    out << "ITEM|" << foodId << '|' << name << '|' << money(unitPaise)
        << '|' << quantity << '\n';
}

Order::Order(int number, string customer, string timestamp)
    : number(number), customer(customer), timestamp(timestamp) {
    if (number <= 0 || !validName(customer) || !validName(timestamp))
        throw invalid_argument("Check order ID, name and date. Avoid blank fields and |.");
}

void Order::requirePending() const {
    if (status != Status::Pending)
        throw logic_error("Only pending orders can be changed.");
}

void Order::add(const OrderItem& item) {
    requirePending();
    items.push_back(item);
}

void Order::complete() {
    requirePending();
    if (empty()) throw logic_error("Order is empty.");
    status = Status::Completed;
}

void Order::cancel() {
    requirePending();
    status = Status::Cancelled;
}

const char* Order::statusName() const {
    if (status == Status::Completed) return "Completed";
    if (status == Status::Cancelled) return "Cancelled";
    return "Pending";
}

long long Order::total() const {
    long long sum = 0;
    for (const auto& item : items) {
        if (item.subtotal() > numeric_limits<long long>::max() - sum)
            throw overflow_error("Order total is too large.");
        sum += item.subtotal();
    }
    return sum;
}

void Order::summary(ostream& out) const {
    out << '#' << number << " | " << customer << " | " << timestamp
        << " | " << statusName() << " | Rs " << money(total()) << '\n';
}

void Order::receipt(ostream& out) const {
    out << "\n===== RECEIPT =====\n";
    summary(out);
    for (const auto& item : items) item.print(out);
    out << "Total Rs " << money(total()) << '\n';
}

void Order::save(ostream& out) const {
    out << "ORD|" << number << '|' << customer << '|' << statusName()
        << '|' << money(total()) << '|' << timestamp << '\n';
    for (const auto& item : items) item.save(out);
    out << '\n';
}

// Restore each order's status after reading its items.
OrderBook::OrderBook(string path) : file(path) {
    if (!filesystem::exists(file)) return;
    ifstream input(file);
    if (!input) throw runtime_error("Cannot open order history.");

    string line, status, expected;
    auto finish = [&]() {
        if (orders.empty()) return;
        Order& order = orders.back();
        if (order.empty() || money(order.total()) != expected)
            throw runtime_error("Incomplete order or incorrect saved total.");
        if (status == "Completed") order.complete();
        else if (status == "Cancelled") order.cancel();
        else if (status != "Pending") throw runtime_error("Unknown order status.");
    };

    while (getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        istringstream row(line);
        vector<string> fields;
        string field;
        while (getline(row, field, '|')) fields.push_back(field);
        if (fields.size() == 6 && fields[0] == "ORD") {
            finish();
            int id = parse<int>(fields[1]);
            for (const auto& order : orders)
                if (order.id() == id) throw runtime_error("Duplicate order ID.");
            orders.emplace_back(id, fields[2], fields[5]);
            status = fields[3];
            expected = fields[4];
        } else if (fields.size() == 5 && fields[0] == "ITEM" && !orders.empty()) {
            orders.back().add(OrderItem(parse<int>(fields[1]), fields[2],
                                        parse<double>(fields[3]), parse<int>(fields[4])));
        } else {
            throw runtime_error("Invalid order history.");
        }
    }
    if (!input.eof()) throw runtime_error("Cannot read order history.");
    finish();
}

int OrderBook::nextId() const {
    int largest = 0;
    for (const auto& order : orders) largest = max(largest, order.id());
    if (largest == numeric_limits<int>::max()) throw overflow_error("No more order IDs.");
    return largest + 1;
}

Order& OrderBook::find(int id) {
    for (auto& order : orders)
        if (order.id() == id) return order;
    throw invalid_argument("Order not found.");
}

void OrderBook::place(const Order& order) {
    if (order.empty()) throw logic_error("Empty order discarded.");
    if (order.id() != nextId()) throw logic_error("Invalid order ID.");
    orders.push_back(order);
    save();
}

void OrderBook::list() const {
    if (orders.empty()) cout << "No orders yet.\n";
    for (const auto& order : orders) order.summary(cout);
}

void OrderBook::save() const {
    string temp = file + ".tmp";
    ofstream output(temp);
    if (!output) throw runtime_error("Cannot write orders.");
    for (const auto& order : orders) order.save(output);
    output.close();
    if (!output) throw runtime_error("Failed to save orders.");
    filesystem::rename(temp, file);
}

void OrderManager::takeOrder(OrderBook& book) const {
    auto available = menu.getAvailableItems();
    if (available.empty()) {
        cout << "No items available.\n";
        return;
    }
    Order order(book.nextId(), readText("Customer name: "), now());
    for (const auto* item : available)
        cout << item->getId() << ". " << item->getName()
             << "  Rs " << item->getPrice() << '\n';

    while (cin) {
        try {
            int id = readInt("Food ID (0 to finish, -1 to discard): ");
            if (id == -1) return;
            if (id == 0) break;
            auto selected = find_if(available.begin(), available.end(),
                [id](const FoodItem* item) { return item->getId() == id; });
            if (selected == available.end()) {
                cout << "Item unavailable or unknown.\n";
                continue;
            }
            const FoodItem& food = **selected;
            int qty = readInt("Quantity: ");
            order.add(OrderItem(id, food.getName(), food.getPrice(), qty));
            cout << "Running total Rs " << money(order.total()) << '\n';
        } catch (const invalid_argument& error) {
            cout << error.what() << '\n';
        }
    }
    if (!cin) return;
    book.place(order);
    order.receipt(cout);
}

void OrderManager::run(bool taking) const {
    while (cin) {
        if (taking)
            cout << "\n===== TAKE ORDER =====\n1. Place New Order\n2. View All Orders\n";
        else
            cout << "\n===== MANAGE ORDERS =====\n1. View All Orders\n"
                    "2. View Receipt\n3. Cancel Order\n4. Complete Order\n";
        cout << "0. Back\n";
        try {
            int choice = readInt("Enter choice: ");
            if (choice == 0) return;
            if (choice < 1 || choice > (taking ? 2 : 4)) {
                cout << "Invalid choice.\n";
                continue;
            }
            OrderBook book;
            if (taking && choice == 1) takeOrder(book);
            else if (taking || choice == 1) book.list();
            else {
                Order& order = book.find(readInt("Order ID: "));
                if (choice == 2) {
                    order.receipt(cout);
                } else {
                    if (choice == 3) order.cancel();
                    else order.complete();
                    book.save();
                    order.summary(cout);
                }
            }
        } catch (const exception& error) {
            cout << error.what() << '\n';
        }
    }
}

// Main Application Class
class CanteenApp {

private:

    // Menu class ka object
    Menu menu;

    // Menu Management
    void menuModule() {

        int choice;

        do {

            cout << "\n===== MENU MANAGEMENT =====\n";

            cout << "1. Add Food Item\n";
            cout << "2. View Menu\n";
            cout << "3. Update Price\n";
            cout << "4. Edit Item\n";
            cout << "5. Delete Item\n";
            cout << "6. Search Item\n";
            cout << "7. Category Wise Menu\n";
            cout << "8. Available / Sold Out\n";
            cout << "9. Sorted Menu\n";
            cout << "0. Back\n";

            choice = (int)readNumber("Enter Choice: ");

            switch (choice) {

                case 1:
                    menu.addItem();
                    break;

                case 2:
                    menu.viewMenu();
                    break;

                case 3:
                    menu.updatePrice();
                    break;

                case 4:
                    menu.editItem();
                    break;

                case 5:
                    menu.deleteItem();
                    break;

                case 6:
                    menu.searchItem();
                    break;

                case 7:
                    menu.viewByCategory();
                    break;

                case 8:
                    menu.toggleAvailability();
                    break;

                case 9:
                    menu.viewSorted();
                    break;

                case 0:
                    cout << "Going Back...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 0);
        }

    OrderManager orders{menu};

public:

    // Main Application Function
    void run() {

        int choice;

        do {

            cout << "\n";
            cout << "===============================\n";
            cout << "   CANTEEN MANAGEMENT SYSTEM\n";
            cout << "===============================\n";

            cout << "1. Manage Menu & Prices\n";
            cout << "2. Take Order\n";
            cout << "3. Manage Orders\n";
            cout << "4. Bills & Discounts (Coming Soon)\n";
            cout << "5. Daily Sales Report (Coming Soon)\n";
            cout << "6. Exit\n";

            choice = (int)readNumber("Enter Choice: ");

            switch (choice) {

                case 1:
                    menuModule();
                    break;

                case 2:
                    orders.takeOrders();
                    break;

                case 3:
                    orders.manageOrders();
                    break;

                case 4:
                case 5:
                    cout << "This Module is Coming Soon!\n";
                    break;

                case 6:
                    cout << "Thank You!\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 6);
    }
};

// Main Function
int main() {

    CanteenApp app;

    app.run();

    return 0;
}
