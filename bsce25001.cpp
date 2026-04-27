#include "bsce25001.h"
#include "json.hpp"
using json = nlohmann::json;

// ========================= USER CLASS IMPLEMENTATION =========================

User::User(int id, string n) {
    userID = id;
    name = n;
}

User::User() {
    userID = 0;
    name = "";
}

User::~User() {}

int User::getUserID() const {
    return userID;
}

string User::getName() const {
    return name;
}

bool User::operator==(const User &other) const {
    return userID == other.userID;
}

ostream& operator<<(ostream &os, const User &u) {
    os << "UserID: " << u.userID << ", Name: " << u.name;
    return os;
}

// ========================= ORDER CLASS IMPLEMENTATION =========================

order::order(int id, User u)
    : orderID(id),
      user(new User(u)),
      paymentMethod("N/A"),
      priceCalculator(new PriceCalculator()),
      status("PLACED") {}

order::order() {
    orderID = 0;
    user = nullptr;
    priceCalculator = nullptr;
    status = "PLACED";
}

order::~order() {
    delete user;
    delete priceCalculator;
}

void order::setPaymentMethod(const string& method) {
    paymentMethod = method;
}

string order::getPaymentMethod() const {
    return paymentMethod;
}

bool order::placeOrder() {
    if (user == nullptr) {
        cout << " Error: No user found.\n";
        return false;
    }

    if (priceCalculator == nullptr) {
        cout << " Error: Price calculator not set.\n";
        return false;
    }

    double finalAmount = priceCalculator->getFinalAmount();
    if (finalAmount <= 0) {
        cout << " Error: Invalid order amount.\n";
        return false;
    }

    cout << "\n Order #" << orderID << " placed successfully!\n";
    cout << " Customer: " << user->getName() << "\n";
    cout << " Final Amount: Rs. " << fixed << setprecision(2) << finalAmount << "\n";

    generateInvoice();
    return true;
}

void order::setPricing(double baseAmount, double deliveryCharges) {
    if (priceCalculator) {
        delete priceCalculator;
        priceCalculator = nullptr;
    }
    priceCalculator = new PriceCalculator(baseAmount, deliveryCharges);
}

void order::addItem(const cartItem& item) {
    orderedItems.add(item);
}

int order::getItemCount() const {
    return orderedItems.getSize();
}

// FIXED: no duplicate file read, safe JSON handling, always array
void order::generateInvoice() {
    cout << "\n========== INVOICE ==========\n";
    cout << "Order ID   : " << orderID << "\n";
    cout << "Customer   : " << (user ? user->getName() : "N/A") << "\n";
    cout << "==============================\n";

    json j;
    j["orderID"] = orderID;
    j["customer"]["id"] = user ? user->getUserID() : 0;
    j["customer"]["name"] = user ? user->getName() : "N/A";
    j["paymentMethod"] = paymentMethod;
    j["status"] = status;
    j["amount"] = (priceCalculator ? priceCalculator->getFinalAmount() : 0.0);

    json fileData = json::array();
    ifstream inFile("invoices.json");
    if (inFile.is_open()) {
        if (inFile.peek() != ifstream::traits_type::eof()) {
            try {
                inFile >> fileData;
                if (!fileData.is_array()) fileData = json::array();
            } catch (...) {
                fileData = json::array();
            }
        }
        inFile.close();
    }

    fileData.push_back(j);

    ofstream outFile("invoices.json");
    outFile << setw(4) << fileData << endl;
    outFile.close();
}

void order::cancelOrder() {
    if (status == "CANCELLED") {
        cout << "[ORDER] Already cancelled.\n";
        return;
    }

    status = "CANCELLED";

    json fileData = json::array();
    ifstream inFile("invoices.json");
    if (inFile.is_open()) {
        if (inFile.peek() != ifstream::traits_type::eof()) {
            try {
                inFile >> fileData;
                if (!fileData.is_array()) fileData = json::array();
            } catch (...) {
                fileData = json::array();
            }
        }
        inFile.close();
    }

    for (auto &o : fileData) {
        if (o.contains("orderID") && o["orderID"] == orderID) {
            o["status"] = "CANCELLED";
        }
    }

    ofstream outFile("invoices.json");
    outFile << setw(4) << fileData << endl;
    outFile.close();

    cout << "[ORDER] Order #" << orderID << " cancelled.\n";
}

void order::displayOrderDetails() const {
    cout << "Order ID: " << orderID << "\n";
    if (user) {
        cout << "Customer: " << user->getName()
             << " (ID: " << user->getUserID() << ")\n";
    }
    cout << "Payment Method: " << paymentMethod << "\n";
    if (priceCalculator) {
        priceCalculator->printBreakdown();
    }
    cout << "Status: " << status << "\n";
}

bool order::operator==(const order &other) const {
    return orderID == other.orderID;
}

int order::getOrderID() const {
    return orderID;
}

string order::getStatus() const {
    return status;
}

// ========================= ORDER MANAGER IMPLEMENTATION =========================

orderManager* orderManager::instance = nullptr;

orderManager::orderManager() {
    orders = new Storage<order>();
}

orderManager* orderManager::getInstance() {
    if (instance == nullptr) {
        instance = new orderManager();
    }
    return instance;
}

void orderManager::addOrder(order o) {
    orders->add(o);
    cout << "Order #" << o.getOrderID() << " added.\n";
}

void orderManager::removeOrder(int orderID) {
    for (int i = 0; i < orders->getSize(); i++) {
        if ((*orders)[i].getOrderID() == orderID) {
            for (int j = i; j < orders->getSize() - 1; j++) {
                (*orders)[j] = (*orders)[j + 1];
            }
            cout << "Order #" << orderID << " removed.\n";
            return;
        }
    }
    cout << "Order not found.\n";
}

void orderManager::displayAllOrders() {
    cout << "\n=== All Orders ===\n";
    for (int i = 0; i < orders->getSize(); i++) {
        (*orders)[i].displayOrderDetails();
        cout << "-------------------\n";
    }
}

orderManager::~orderManager() {
    delete orders;
}

// ========================= CART ITEM IMPLEMENTATION =========================

cartItem::cartItem(int id, string n, double p, int q)
    : itemID(id), name(n), price(p), quantity(q) {}

cartItem::cartItem() {
    itemID = 0;
    name = "";
    price = 0.0;
    quantity = 0;
}

int cartItem::getProductID() const { return itemID; }
string cartItem::getProductName() const { return name; }
double cartItem::getProductPrice() const { return price; }
int cartItem::getProductQuantity() const { return quantity; }

void cartItem::displayCartItem() const {
    cout << "Product ID: " << itemID << "\n";
    cout << "Name      : " << name << "\n";
    cout << "Price     : Rs. " << fixed << setprecision(2) << price << "\n";
    cout << "Quantity  : " << quantity << "\n";
}

bool cartItem::operator==(const cartItem &other) {
    return itemID == other.itemID;
}

// ========================= CART IMPLEMENTATION =========================

void Cart::addItem(const cartItem& item) { items.add(item); }

int Cart::getItemCount() const { return items.getSize(); }

cartItem Cart::getItem(int index) const { return items.get(index); }

void Cart::removeItem(int productID) {
    for (int i = 0; i < items.getSize(); ++i) {
        if (items.get(i).getProductID() == productID) {
            for (int j = i; j < items.getSize() - 1; ++j) {
                items[j] = items[j + 1];
            }
            return;
        }
    }
    cout << "Item with Product ID " << productID << " not found in cart.\n";
}

void Cart::removeItemByName(const std::string& productName) {
    for (int i = 0; i < items.getSize(); ++i) {
        if (items.get(i).getProductName() == productName) {
            for (int j = i; j < items.getSize() - 1; ++j) {
                items[j] = items[j + 1];
            }
            return;
        }
    }
    cout << "Item with name '" << productName << "' not found in cart.\n";
}

void Cart::clear() {
    items = Storage<cartItem>();
}

// ========================= PAYMENT IMPLEMENTATION =========================

payment::payment(int id, double amt) : paymentID(id), amount(amt) {}

payment::~payment() {}

void payment::setAmount(double amt) { amount = amt; }

double payment::getAmount() const { return amount; }

// Credit Card
creditCard::creditCard(int id, double amt, string number, string holder, double creditAmount)
    : payment(id, amt), cardNumber(number), cardHolderName(holder), creditamount(creditAmount) {}

bool creditCard::processPayment() {
    cout << "\n[PAYMENT] Processing Credit Card Payment...\n";
    cout << "  Card Holder : " << cardHolderName << "\n";

    if (cardNumber.length() >= 4) {
        cout << "  Card Number : **** **** **** "
             << cardNumber.substr(cardNumber.length() - 4) << "\n";
    } else {
        cout << "  Invalid card number. Payment Failed.\n";
        return false;
    }

    cout << "  Amount      : Rs. " << fixed << setprecision(2) << amount << "\n";

    if (creditamount >= amount) {
        cout << "  Credit Available: Rs. " << fixed << setprecision(2) << creditamount << "\n";
        cout << "  Credit Card Payment Successful!\n";
        return true;
    } else {
        cout << "  Insufficient Credit! Payment Failed.\n";
        return false;
    }
}

string creditCard::getPaymentMethod() { return "Credit Card"; }
string creditCard::getCardNumber() const { return cardNumber; }
string creditCard::getCardHolderName() const { return cardHolderName; }

// Cash
cashPayment::cashPayment(int id, double amt, double cash)
    : payment(id, amt), cashReceived(cash) {}

bool cashPayment::processPayment() {
    cout << "\n[PAYMENT] Processing Cash Payment...\n";
    cout << "  Amount Due   : Rs. " << fixed << setprecision(2) << amount << "\n";
    cout << "  Cash Received: Rs. " << fixed << setprecision(2) << cashReceived << "\n";

    if (cashReceived >= amount) {
        cout << "  Cash Payment Successful! Change: Rs. "
             << fixed << setprecision(2) << (cashReceived - amount) << "\n";
        return true;
    } else {
        cout << "  Insufficient Cash! Payment Failed.\n";
        return false;
    }
}

string cashPayment::getPaymentMethod() { return "Cash"; }
double cashPayment::getCashReceived() const { return cashReceived; }

// Online
onlinePayment::onlinePayment(int id, double amt, string transactionid, double onlineamt)
    : payment(id, amt), onlineamount(onlineamt), transactionID(transactionid) {}

bool onlinePayment::processPayment() {
    cout << "\n[PAYMENT] Processing Online Payment...\n";
    cout << "  Transaction ID: " << transactionID << "\n";
    cout << "  Amount        : Rs. " << fixed << setprecision(2) << amount << "\n";

    if (onlineamount >= amount) {
        cout << "  Online Payment Successful!\n";
        return true;
    } else {
        cout << "  Insufficient Online Balance! Payment Failed.\n";
        return false;
    }
}

string onlinePayment::getPaymentMethod() { return "Online"; }
string onlinePayment::getTransactionID() const { return transactionID; }

// ========================= DISCOUNT ENGINE =========================

DiscountEngine* DiscountEngine::instance  = nullptr;
double DiscountEngine::discountRate = 0.0;

DiscountEngine::DiscountEngine() {}

DiscountEngine* DiscountEngine::getInstance() {
    if (instance == nullptr) instance = new DiscountEngine();
    return instance;
}

double DiscountEngine::getDiscountRate(double amount) {
    if      (amount >= 20000) return 0.20;
    else if (amount >= 10000) return 0.15;
    else if (amount >= 3000)  return 0.05;
    else                      return 0.0;
}

double DiscountEngine::applyDiscount(double amount) {
    double rate = getDiscountRate(amount);
    return amount - (amount * rate);
}

double DiscountEngine::getSavings(double amount) {
    double rate = getDiscountRate(amount);
    return amount * rate;
}

// NOTE: this destructor design is not ideal (it deletes the singleton pointer),
// but kept as-is to avoid changing your architecture.
DiscountEngine::~DiscountEngine() {
    delete instance;
}

// ========================= TAX ENGINE =========================

TaxEngine* TaxEngine::instance = nullptr;

// FIX: 0.18% tax (NOT 18%). If you actually meant 18%, change back to 0.18.
double TaxEngine::GST_RATE = 0.0018;

TaxEngine::TaxEngine() {}

TaxEngine* TaxEngine::getInstance() {
    if (instance == nullptr) instance = new TaxEngine();
    return instance;
}

double TaxEngine::applyTax(double amount) {
    return amount + (amount * GST_RATE);
}

double TaxEngine::getTaxAmount(double amount) {
    return amount * GST_RATE;
}

double TaxEngine::getGSTRate() {
    return GST_RATE;
}

TaxEngine::~TaxEngine() {
    delete instance;
}

// ========================= PRICE CALCULATOR =========================

PriceCalculator::PriceCalculator() {
    baseAmount = 0.0;
    deliveryCharges = 0.0;
}

PriceCalculator::PriceCalculator(double base, double delivery) {
    baseAmount = base;
    deliveryCharges = delivery;
}

PriceCalculator::~PriceCalculator() {}

double PriceCalculator::calculateDelivery() const {
    if (baseAmount >= 5000) return 0;
    return 200;
}

double PriceCalculator::getFinalAmount() {
    double delivery = calculateDelivery();
    double discountedAmount = DiscountEngine::getInstance()->applyDiscount(baseAmount);
    double finalAmount = TaxEngine::getInstance()->applyTax(discountedAmount + delivery);
    return finalAmount;
}

void PriceCalculator::printBreakdown() {
    double delivery = calculateDelivery();
    double discount = DiscountEngine::getInstance()->getSavings(baseAmount);
    double discountedAmount = baseAmount - discount;
    double tax = TaxEngine::getInstance()->getTaxAmount(discountedAmount + delivery);
    double finalAmount = getFinalAmount();

    cout << fixed << setprecision(2);
    cout << "Base Amount     : Rs. " << baseAmount << "\n";
    cout << "Delivery Charges: Rs. " << delivery << "\n";
    cout << "Discount        : Rs. " << discount << "\n";
    cout << "Tax             : Rs. " << tax << "\n";
    cout << "Final Amount    : Rs. " << finalAmount << "\n";
}

ostream& operator<<(ostream& os, PriceCalculator& p) {
    double delivery = p.calculateDelivery();
    os << "Base Amount: Rs. " << fixed << setprecision(2) << p.baseAmount
       << ", Delivery Charges: Rs. " << delivery
       << ", Final Amount: Rs. " << p.getFinalAmount();
    return os;
}

double PriceCalculator::getBaseAmount() const { return baseAmount; }
double PriceCalculator::getDeliveryCharges() const { return deliveryCharges; }

// ========================= MENU IMPLEMENTATION =========================

Menu::Menu() {
    discountEngine = DiscountEngine::getInstance();
    taxEngine      = TaxEngine::getInstance();
    om             = orderManager::getInstance();
    currentUser    = nullptr;
    cart           = nullptr;
}

Menu::~Menu() {
    delete currentUser;
    currentUser = nullptr;
}

void Menu::setCurrentUser(const User& u) {
    if (currentUser) {
        delete currentUser;
        currentUser = nullptr;
    }
    currentUser = new User(u);
}

void Menu::setCart(Cart* c) {
    cart = c;
}

void Menu::displayMainMenu() {
    cout << "\n========================================\n";
    cout << "     M4 - Cart, Orders & Payment        \n";
    cout << "========================================\n";
    if (currentUser)
        cout << "  Logged in as: " << currentUser->getName()
             << " (ID " << currentUser->getUserID() << ")\n\n";

    cout << "  1. View Cart\n";
    cout << "  2. Checkout / Place Order\n";
    cout << "  3. View My Orders\n";
    cout << "  4. Exit\n";
    cout << "========================================\n";
    cout << "Enter choice: ";
}

void Menu::handleUserInput(int choice) {
    switch (choice) {
        case 1: handlecart();     break;
        case 2: handlecheckout(); break;
        case 3: viewOrders();     break;
        case 4:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
    }
}

void Menu::handlecart() {
    if (!cart) {
        cout << "[CART] Error: Cart is not connected to Menu.\n";
        return;
    }

    int count = cart->getItemCount();
    cout << "\n===== CART ITEMS (count=" << count << ") =====\n";

    if (count <= 0) {
        cout << "Cart is empty.\n";
        return;
    }

    double total = 0.0;
    for (int i = 0; i < count; ++i) {
        cartItem it = cart->getItem(i);
        it.displayCartItem();
        cout << "----------------------\n";
        total += it.getProductPrice() * it.getProductQuantity();
    }

    cout << fixed << setprecision(2);
    cout << "Cart Total (base): Rs. " << total << "\n";
}

// KEEP ONLY ONE handlecheckout() (FIXED payment check)
void Menu::handlecheckout() {
    if (!currentUser) {
        cout << "[CHECKOUT] Error: Please login first (handled by M1).\n";
        return;
    }
    if (!cart) {
        cout << "[CHECKOUT] Error: Cart is not connected to Menu.\n";
        return;
    }

    double baseAmount = 0.0;
    int count = cart->getItemCount();
    for (int i = 0; i < count; ++i) {
        cartItem it = cart->getItem(i);
        baseAmount += it.getProductPrice() * it.getProductQuantity();
    }

    if (baseAmount <= 0.0) {
        cout << "[CHECKOUT] Cart is empty.\n";
        return;
    }

    PriceCalculator calc(baseAmount, 200);

    cout << "\n===== BILL BREAKDOWN =====\n";
    calc.printBreakdown();

    cout << "\n[CHECKOUT] Select Payment Method:\n";
    cout << "  1. Credit Card\n";
    cout << "  2. Cash\n";
    cout << "  3. Online Payment\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    payment* pay = nullptr;

    if (choice == 1) {
        string number, holder;
        double credit;

        cout << "Enter card number: ";
        getline(cin, number);
        cout << "Enter card holder name: ";
        getline(cin, holder);
        cout << "Enter available credit: ";
        cin >> credit;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        pay = new creditCard(1, calc.getFinalAmount(), number, holder, credit);

    } else if (choice == 2) {
        double cash;

        cout << "Enter cash received: Rs. ";
        cin >> cash;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        pay = new cashPayment(2, calc.getFinalAmount(), cash);

    } else if (choice == 3) {
        string txn;
        double bal;

        cout << "Enter transaction ID: ";
        getline(cin, txn);
        cout << "Enter online balance: ";
        cin >> bal;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        pay = new onlinePayment(3, calc.getFinalAmount(), txn, bal);

    } else {
        cout << "Invalid payment method.\n";
        return;
    }

    bool paid = pay->processPayment();
    delete pay;
    pay = nullptr;

    if (!paid) {
        cout << "[CHECKOUT] Payment failed. Order NOT placed and invoice NOT generated.\n";
        return;
    }

    static int nextOrderId = 1;
    order newOrder(nextOrderId++, *currentUser);

    if (choice == 1) newOrder.setPaymentMethod("Credit Card");
    if (choice == 2) newOrder.setPaymentMethod("Cash");
    if (choice == 3) newOrder.setPaymentMethod("Online");

    newOrder.setPricing(baseAmount, 200);

    for (int i = 0; i < count; ++i) {
        newOrder.addItem(cart->getItem(i));
    }

    if (newOrder.placeOrder()) {
        om->addOrder(newOrder);
        cout << "[CHECKOUT] Order placed and added to manager.\n";
        cout << "[CHECKOUT] Invoice saved/updated in invoices.json.\n";
        // cart->clear(); // optional
    } else {
        cout << "[CHECKOUT] Order placement failed.\n";
    }
}

void Menu::viewOrders() {
    om->displayAllOrders();

    cout << "\n[FILE] Loading saved orders from invoices.json...\n";

    ifstream file("invoices.json");
    if (file.is_open()) {
        json data;
        if (file.peek() == ifstream::traits_type::eof()) {
            cout << "[FILE] invoices.json is empty.\n";
            return;
        }

        file >> data;

        for (auto &o : data) {
            cout << "Order ID: " << o["orderID"] << "\n";
            cout << "Customer: " << o["customer"]["name"] << "\n";
            if (o.contains("amount")) cout << "Amount  : Rs. " << o["amount"] << "\n";
            cout << "Status  : " << o["status"] << "\n";
            cout << "----------------------\n";
        }

        file.close();
    } else {
        cout << "[FILE] No saved orders found.\n";
    }
}