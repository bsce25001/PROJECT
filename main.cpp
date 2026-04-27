#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "json.hpp"

// other members/modules (UNCHANGED)
#include "Admin.h"
#include "Customer.h"
#include "FileHandler.h"
#include "Manager.h"
#include "Payment.h"
#include "ProductCatalog.h"
#include "ProductSearcher.h"
#include "Report.h"
#include "ShoppingCart.h"
#include "Staff.h"
#include "SystemManager.h"
#include "Vendor.h"
#include "VendorLicense.h"

#include "BakeryItems.h"
#include "Beverages.h"
#include "DairyProducts.h"
#include "DryPantryGoods.h"
#include "FreshProduce.h"
#include "FrozenFoods.h"
#include "MeatPoultry.h"

// YOUR MODULE
#include "bsce25001.h"

using json = nlohmann::json;
using namespace std;

namespace {

struct RuntimeState {
    Cart cart;                  // your cart
    orderManager* om = nullptr; // your order manager singleton
};

int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        int v;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    while (true) {
        cout << prompt;
        double v;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

bool helperUpdateCustomerLoyalty(SystemManager* sm, int adminId, int customerId, const string& loyalty) {
    auto admin = sm->getMember(adminId);
    if (!admin || admin->getRole() != "Admin") return false;

    auto target = sm->getMember(customerId);
    if (!target) return false;

    auto customer = dynamic_pointer_cast<Customer>(target);
    if (!customer) return false;

    customer->setLoyalty(loyalty);
    return true;
}

bool helperIssueVendorLicense(SystemManager* sm, int adminId, int vendorId, const VendorLicense& license) {
    auto admin = sm->getMember(adminId);
    if (!admin || admin->getRole() != "Admin") return false;

    auto target = sm->getMember(vendorId);
    if (!target) return false;

    auto vendor = dynamic_pointer_cast<Vendor>(target);
    if (!vendor) return false;

    vendor->setLicense(license);
    return true;
}

bool helperCancelVendorLicense(SystemManager* sm, int adminId, int vendorId) {
    auto admin = sm->getMember(adminId);
    if (!admin || admin->getRole() != "Admin") return false;

    auto target = sm->getMember(vendorId);
    if (!target) return false;

    auto vendor = dynamic_pointer_cast<Vendor>(target);
    if (!vendor) return false;

    VendorLicense lic = vendor->getLicense();
    lic.setActive(false);
    vendor->setLicense(lic);
    return true;
}

product* buildProductInteractive() {
    cout << "\nChoose product category:\n";
    cout << "1. Bakery\n";
    cout << "2. Beverage\n";
    cout << "3. Dairy\n";
    cout << "4. Dry Pantry\n";
    cout << "5. Fresh Produce\n";
    cout << "6. Frozen Food\n";
    cout << "7. Meat/Poultry\n";

    int cat = readInt("Choice: ");
    string name = readLine("Name: ");
    double price = readDouble("Price: ");
    int stock = readInt("Stock: ");

    if (cat == 1) {
        string bakedTime = readLine("Baked time: ");
        int gf = readInt("Gluten free? (1/0): ");
        return new BakeryItems(name, price, stock, bakedTime, gf == 1);
    }
    if (cat == 2) {
        double volume = readDouble("Volume (ml): ");
        double caffeine = readDouble("Caffeine content: ");
        int carbonated = readInt("Carbonated? (1/0): ");
        return new Beverages(name, price, stock, volume, caffeine, carbonated == 1);
    }
    if (cat == 3) {
        string exp = readLine("Expiry date (YYYY-MM-DD): ");
        double temp = readDouble("Storage temperature: ");
        return new dairyProducts(name, price, stock, exp, temp);
    }
    if (cat == 4) {
        string size = readLine("Package size: ");
        int cook = readInt("Cooking time (min): ");
        return new DryPantryGoods(name, price, stock, size, cook);
    }
    if (cat == 5) {
        string type = readLine("Type (Organic/Non-Organic): ");
        string harvest = readLine("Harvest date (YYYY-MM-DD): ");
        return new freshProduce(name, price, stock, type, harvest);
    }
    if (cat == 6) {
        string exp = readLine("Expiry date (YYYY-MM-DD): ");
        int defrost = readInt("Defrost time (min): ");
        return new FrozenFoods(name, price, stock, exp, defrost);
    }
    if (cat == 7) {
        string cut = readLine("Cut type: ");
        double weight = readDouble("Weight (kg): ");
        return new MeatPoultry(name, price, stock, cut, weight);
    }

    cout << "Invalid category. Creating generic product.\n";
    return new product(name, price, stock);
}

void saveVendorProductsJson(SystemManager* sm, const string& filename) {
    json arr = json::array();
    for (int id = 1; id <= sm->totalMembers() + 200; ++id) {
        auto m = sm->getMember(id);
        if (!m) continue;
        auto v = dynamic_pointer_cast<Vendor>(m);
        if (!v) continue;

        json item;
        item["vendorId"] = v->getId();
        item["username"] = v->getUsername();
        item["storeName"] = v->getStoreName();
        item["products"] = v->getProductIds();
        item["license"] = v->getLicense().toJson();
        arr.push_back(item);
    }

    ofstream out(filename);
    out << arr.dump(4);
}

void saveHrTxt(const vector<unique_ptr<Staff>>& employees, const vector<unique_ptr<Manager>>& managers) {
    ofstream eout("employees.txt");
    for (size_t i = 0; i < employees.size(); ++i) {
        eout << employees[i]->getName() << " "
             << employees[i]->getId() << " "
             << employees[i]->getSalary() << "\n";
    }

    ofstream mout("managers.txt");
    for (size_t i = 0; i < managers.size(); ++i) {
        mout << managers[i]->getName() << " "
             << managers[i]->getId() << " "
             << managers[i]->getSalary() << "\n";
    }
}

void loadHrTxt(vector<unique_ptr<Staff>>& employees, vector<unique_ptr<Manager>>& managers) {
    employees.clear();
    managers.clear();

    ifstream ein("employees.txt");
    string name;
    int id;
    double salary;
    while (ein >> name >> id >> salary) {
        unique_ptr<Staff> s(new Staff());
        s->setName(name);
        s->setId(id);
        s->setSalary(salary);
        employees.push_back(move(s));
    }

    ifstream min("managers.txt");
    while (min >> name >> id >> salary) {
        unique_ptr<Manager> m(new Manager());
        m->setName(name);
        m->setId(id);
        m->setSalary(salary);
        managers.push_back(move(m));
    }
}

void adminMenu(SystemManager* sm, shared_ptr<AppMember>& currentUser,
               vector<unique_ptr<Staff>>& employees,
               vector<unique_ptr<Manager>>& managers) {
    while (currentUser && currentUser->getRole() == "Admin") {
        cout << "\n==== ADMIN MENU ====\n";
        cout << "1. View all members\n";
        cout << "2. Get member by ID\n";
        cout << "3. Delete member\n";
        cout << "4. Update customer loyalty\n";
        cout << "5. Issue vendor license\n";
        cout << "6. Cancel vendor license\n";
        cout << "7. Add employee\n";
        cout << "8. Add manager\n";
        cout << "9. Assign employee to manager\n";
        cout << "10. Process salary\n";
        cout << "11. Generate employee report\n";
        cout << "12. Display all employees/managers\n";
        cout << "13. Save HR data (txt)\n";
        cout << "14. Load HR data (txt)\n";
        cout << "15. Logout\n";

        int c = readInt("Choice: ");
        if (c == 1) {
            sm->listAllMembers();
        } else if (c == 2) {
            int id = readInt("Member ID: ");
            auto m = sm->getMember(id);
            if (m) m->displayInfo();
            else cout << "Member not found.\n";
        } else if (c == 3) {
            int target = readInt("Target member ID: ");
            cout << (sm->deleteMember(currentUser->getId(), target) ? "Deleted.\n" : "Delete failed.\n");
        } else if (c == 4) {
            int customerId = readInt("Customer ID: ");
            string loyalty = readLine("New loyalty (Bronze/Silver/Gold): ");
            cout << (helperUpdateCustomerLoyalty(sm, currentUser->getId(), customerId, loyalty) ? "Updated.\n" : "Update failed.\n");
        } else if (c == 5) {
            int vendorId = readInt("Vendor ID: ");
            string licenseId = readLine("License ID: ");
            string issue = readLine("Issue date (YYYY-MM-DD): ");
            string expiry = readLine("Expiry date (YYYY-MM-DD): ");
            string category = readLine("Category: ");
            VendorLicense lic(licenseId, issue, expiry, category, true);
            cout << (helperIssueVendorLicense(sm, currentUser->getId(), vendorId, lic) ? "License issued.\n" : "Issue failed.\n");
        } else if (c == 6) {
            int vendorId = readInt("Vendor ID: ");
            cout << (helperCancelVendorLicense(sm, currentUser->getId(), vendorId) ? "License canceled.\n" : "Cancel failed.\n");
        } else if (c == 7) {
            unique_ptr<Staff> s(new Staff());
            s->setName(readLine("Employee name: "));
            s->setId(readInt("Employee ID: "));
            s->getAttendance().setDaysPresent(readInt("Days present: "));
            s->getAttendance().setTotalDays(readInt("Total days: "));
            s->getPerformance().setRating(readInt("Rating (1-5): "));
            employees.push_back(move(s));
            cout << "Employee added.\n";
        } else if (c == 8) {
            unique_ptr<Manager> m(new Manager());
            m->setName(readLine("Manager name: "));
            m->setId(readInt("Manager ID: "));
            m->getAttendance().setDaysPresent(readInt("Days present: "));
            m->getAttendance().setTotalDays(readInt("Total days: "));
            m->getPerformance().setRating(readInt("Rating (1-5): "));
            managers.push_back(move(m));
            cout << "Manager added.\n";
        } else if (c == 9) {
            if (managers.empty() || employees.empty()) {
                cout << "Need at least one manager and one employee first.\n";
                continue;
            }
            for (size_t i = 0; i < managers.size(); ++i) cout << i << ": " << managers[i]->getName() << "\n";
            int mi = readInt("Manager index: ");
            for (size_t i = 0; i < employees.size(); ++i) cout << i << ": " << employees[i]->getName() << "\n";
            int ei = readInt("Employee index: ");
            if (mi >= 0 && mi < (int)managers.size() && ei >= 0 && ei < (int)employees.size()) {
                managers[mi]->addToTeam(employees[ei].get());
                cout << "Assigned.\n";
            } else cout << "Invalid indices.\n";
        } else if (c == 10) {
            for (size_t i = 0; i < employees.size(); ++i) employees[i]->calculateSalary();
            for (size_t i = 0; i < managers.size(); ++i) managers[i]->calculateSalary();
            cout << "Salaries processed.\n";
        } else if (c == 11) {
            if (employees.empty()) cout << "No employees available.\n";
            else {
                int idx = readInt("Employee index for report: ");
                if (idx >= 0 && idx < (int)employees.size()) {
                    generateReport(*employees[idx]);
                    cout << "Report generated in report.txt\n";
                } else cout << "Invalid index.\n";
            }
        } else if (c == 12) {
            cout << "\nEmployees:\n";
            for (size_t i = 0; i < employees.size(); ++i)
                cout << i << ". " << employees[i]->getName() << " (ID " << employees[i]->getId() << ") Salary " << employees[i]->getSalary() << "\n";
            cout << "Managers:\n";
            for (size_t i = 0; i < managers.size(); ++i)
                cout << i << ". " << managers[i]->getName() << " (ID " << managers[i]->getId() << ") Salary " << managers[i]->getSalary() << "\n";
        } else if (c == 13) {
            saveHrTxt(employees, managers);
            cout << "HR data saved to employees.txt/managers.txt\n";
        } else if (c == 14) {
            loadHrTxt(employees, managers);
            cout << "HR data loaded from employees.txt/managers.txt\n";
        } else if (c == 15) {
            currentUser.reset();
            cout << "Logged out.\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void vendorMenu(SystemManager* sm, shared_ptr<AppMember>& currentUser, ProductCatalog& catalog, FileHandler& fileHandler) {
    while (currentUser && currentUser->getRole() == "Vendor") {
        auto vendor = dynamic_pointer_cast<Vendor>(currentUser);
        if (!vendor) {
            cout << "Role mismatch. Logging out.\n";
            currentUser.reset();
            return;
        }

        cout << "\n==== VENDOR MENU ====\n";
        cout << "1. Set store name\n";
        cout << "2. View store name\n";
        cout << "3. Add product\n";
        cout << "4. Remove product\n";
        cout << "5. View product list\n";
        cout << "6. Check product exists\n";
        cout << "7. View license details\n";
        cout << "8. Check license validity\n";
        cout << "9. Save products (JSON)\n";
        cout << "10. Logout\n";

        int c = readInt("Choice: ");
        if (c == 1) {
            vendor->setStoreName(readLine("New store name: "));
        } else if (c == 2) {
            cout << "Store: " << vendor->getStoreName() << "\n";
        } else if (c == 3) {
            product* p = buildProductInteractive();
            catalog.addProduct(p);
            vendor->addProduct(p->getname());
            cout << "Product added.\n";
        } else if (c == 4) {
            string name = readLine("Product name to remove: ");
            if (catalog.removeProduct(name)) {
                vendor->removeProduct(name);
                cout << "Product removed.\n";
            } else {
                cout << "Product not found.\n";
            }
        } else if (c == 5) {
            catalog.displayAll();
        } else if (c == 6) {
            string name = readLine("Product name: ");
            cout << (vendor->hasProduct(name) ? "Exists in vendor list.\n" : "Not found in vendor list.\n");
        } else if (c == 7) {
            cout << vendor->getLicense() << "\n";
        } else if (c == 8) {
            string today = readLine("Today date (YYYY-MM-DD): ");
            cout << (vendor->isLicenseValid(today) ? "License valid.\n" : "License invalid/expired.\n");
        } else if (c == 9) {
            fileHandler.save(catalog.getProducts());
            saveVendorProductsJson(sm, "vendor_products.json");
        } else if (c == 10) {
            currentUser.reset();
            cout << "Logged out.\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void registerMenu(SystemManager* sm) {
    cout << "\nRegister role:\n";
    cout << "1. Customer\n";
    cout << "2. Vendor\n";
    cout << "3. Admin\n";

    int role = readInt("Choice: ");
    string username = readLine("Username: ");
    string password = readLine("Password: ");
    string email = readLine("Email: ");
    string date = readLine("Current date (YYYY-MM-DD): ");

    if (role == 1) {
        double budget = readDouble("Budget: ");
        int id = sm->registerCustomer(username, password, email, date, budget);
        cout << "Customer registered. ID = " << id << "\n";
    } else if (role == 2) {
        string storeName = readLine("Store name: ");
        string licId = readLine("License ID: ");
        string issue = readLine("Issue date: ");
        string expiry = readLine("Expiry date: ");
        string category = readLine("License category: ");
        VendorLicense lic(licId, issue, expiry, category, true);
        int id = sm->registerVendor(username, password, email, date, storeName, lic);
        cout << "Vendor registered. ID = " << id << "\n";
    } else if (role == 3) {
        int id = sm->registerAdmin(username, password, email, date);
        cout << "Admin registered. ID = " << id << "\n";
    } else {
        cout << "Invalid role.\n";
    }
}

// UPDATED: Customer uses YOUR Cart + YOUR Menu for cart viewing/checkout/orders.
// Main.cpp no longer calculates totals or does checkout/payment logic.
// Main.cpp only adds/removes items into your Cart.
void customerShoppingAndM4Menu(shared_ptr<AppMember>& currentUser,
                              ProductCatalog& catalog,
                              RuntimeState& state) {
    auto customer = dynamic_pointer_cast<Customer>(currentUser);
    if (!customer) return;

    // Bridge System Customer -> your User
    User u(customer->getId(), customer->getUsername());

    Menu menu;
    menu.setCurrentUser(u);
    menu.setCart(&state.cart);

    bool done = false;
    while (!done) {
        cout << "\n==== CUSTOMER (Shopping + M4) ====\n";
        cout << "1. Browse all products\n";
        cout << "2. Search product by name\n";
        cout << "3. Add product to YOUR cart\n";
        cout << "4. Remove product from YOUR cart (by name)\n";
        cout << "5. Open M4 Menu (View Cart / Checkout / Orders)\n";
        cout << "6. Clear cart (use your Cart::clear)\n";
        cout << "7. Logout\n";

        int c = readInt("Choice: ");
        if (c == 1) {
            catalog.displayAll();

        } else if (c == 2) {
            string name = readLine("Name to search: ");
            product* p = ProductSearcher::searchByName(name, &catalog);
            if (p) p->display();
            else cout << "Not found.\n";

        } else if (c == 3) {
            string name = readLine("Product name: ");
            int qty = readInt("Quantity: ");

            product* p = catalog.findProduct(name);
            if (!p) {
                cout << "Product not found.\n";
                continue;
            }
            if (qty <= 0) {
                cout << "Quantity must be positive.\n";
                continue;
            }
            if (qty > p->getstock()) {
                cout << "Not enough stock.\n";
                continue;
            }

            // IMPORTANT:
            // Your Cart/cartItem requires price, but product doesn't expose a standard getPrice() in this file.
            // So we still ask for price. If product has a price getter (e.g. getprice()),
            // replace this input with p->getprice().
            double price = readDouble("Enter price for cart item: ");

            cartItem it(0, p->getname(), price, qty);
            state.cart.addItem(it);
            cout << "Added to cart.\n";

        } else if (c == 4) {
            string pname = readLine("Product name to remove from cart: ");
            state.cart.removeItemByName(pname);

        } else if (c == 5) {
            int choice = 0;
            while (choice != 4) {
                menu.displayMainMenu();
                cin >> choice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                menu.handleUserInput(choice);
            }

        } else if (c == 6) {
            state.cart.clear();
            cout << "Cart cleared.\n";

        } else if (c == 7) {
            done = true;

        } else {
            cout << "Invalid choice.\n";
        }
    }
}

} // namespace

int main() {
    SystemManager* sm = SystemManager::getInstance();
    sm->setDataFile("app_members.json");

    ProductCatalog catalog;
    FileHandler fileHandler("products.json");

    RuntimeState state;
    state.om = orderManager::getInstance();

    // Load products
    Vector<product*> loaded = fileHandler.load();
    for (int i = 0; i < loaded.getSize(); ++i) {
        catalog.addProduct(loaded.get(i));
    }

    sm->loadFromFile();
    Payment::getInstance()->loadFromJSON();

    shared_ptr<AppMember> currentUser;

    // HR runtime storage (unchanged)
    vector<unique_ptr<Staff>> employees;
    vector<unique_ptr<Manager>> managers;

    bool running = true;
    while (running) {
        cout << "\n====================================\n";
        cout << " SHOPPING APPLICATION MAIN MENU\n";
        cout << "====================================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Save All Data\n";
        cout << "4. Load All Data\n";
        cout << "5. Exit\n";

        int choice = readInt("Choice: ");
        if (choice == 1) {
            registerMenu(sm);

        } else if (choice == 2) {
            string u = readLine("Username: ");
            string p = readLine("Password: ");
            currentUser = sm->login(u, p);

            if (!currentUser) {
                cout << "Invalid login.\n";
                continue;
            }

            cout << "Login successful. Role: " << currentUser->getRole() << "\n";

            if (currentUser->getRole() == "Admin") {
                adminMenu(sm, currentUser, employees, managers);
            } else if (currentUser->getRole() == "Vendor") {
                vendorMenu(sm, currentUser, catalog, fileHandler);
            } else if (currentUser->getRole() == "Customer") {
                customerShoppingAndM4Menu(currentUser, catalog, state);
                currentUser.reset();
            }

        } else if (choice == 3) {
            bool ok = sm->saveToFile();
            fileHandler.save(catalog.getProducts());
            saveVendorProductsJson(sm, "vendor_products.json");
            saveHrTxt(employees, managers);
            Payment::getInstance()->saveToJSON();
            cout << (ok ? "Members saved.\n" : "Member save failed.\n");
            cout << "All available data save attempted.\n";

        } else if (choice == 4) {
            sm->loadFromFile();

            ProductCatalog freshCatalog;
            Vector<product*> reloaded = fileHandler.load();
            for (int i = 0; i < reloaded.getSize(); ++i) {
                freshCatalog.addProduct(reloaded.get(i));
            }
            catalog = freshCatalog;

            loadHrTxt(employees, managers);
            Payment::getInstance()->loadFromJSON();
            cout << "Load complete.\n";

        } else if (choice == 5) {
            sm->saveToFile();
            fileHandler.save(catalog.getProducts());
            saveVendorProductsJson(sm, "vendor_products.json");
            saveHrTxt(employees, managers);
            Payment::getInstance()->saveToJSON();
            running = false;

        } else {
            cout << "Invalid choice.\n";
        }
    }

    Payment::destroyInstance();
    SystemManager::destroyInstance();
    return 0;
}

