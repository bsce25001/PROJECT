#include "ReturnRefundSystem.h"

ReturnRefundSystem::ReturnRefundSystem(const string& invoiceFile)
    : repo(invoiceFile), rules(1.0, 500000.0), processor(rules), nextRequestID(1) {}

void ReturnRefundSystem::run() {
    cout << "\n========================================\n";
    cout << "     M5 - Return & Refund Management    \n";
    cout << "========================================\n";

    int uid;
    cout << "Enter User ID: ";
    cin >> uid;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Invoice inv;
    if (!repo.findFirstByUserID(uid, inv)) {
        cout << "[M5] No invoice found for User ID " << uid << ". Refund denied.\n";
        return;
    }

    cout << "\n[M5] Invoice Found (from invoices.json)\n";
    cout << "Order ID      : " << inv.getOrderID() << "\n";
    cout << "Customer      : " << inv.getUserName() << " (ID " << inv.getUserID() << ")\n";
    cout << "Final Amount  : " << inv.getAmount() << "\n";
    cout << "Payment Method: " << inv.getPaymentMethod() << "\n";
    cout << "Status        : " << inv.getStatus() << "\n";

    cout << "\nReturn Reason:\n";
    cout << "  1. Damaged\n";
    cout << "  2. Wrong Item\n";
    cout << "  3. Not Satisfied\n";
    cout << "  4. Other\n";
    cout << "Enter choice: ";

    int reasonCode;
    cin >> reasonCode;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (reasonCode < 1 || reasonCode > 4) reasonCode = 4;

    string note;
    if (reasonCode == 4) {
        cout << "Enter note (required for Other): ";
        getline(cin, note);
    }

    // Refund amount source:
    // inv.getAmount() is the final amount saved by Module 4 PriceCalculator into invoices.json
    ReturnRequest req(nextRequestID++, uid, inv.getOrderID(), inv.getAmount(), reasonCode, note);

    double refundedAmount = 0.0;
    string msg;

    bool ok = processor.process(inv, req, refundedAmount, msg);

    if (!ok) {
        cout << "[M5] " << msg << "\n";
        return;
    }

    cout << "\n[M5] REFUND APPROVED\n";
    cout << "Refund Amount: " << refundedAmount << "\n";
    cout << "Details      : " << msg << "\n";

    if (repo.updateStatusByOrderID(inv.getOrderID(), "REFUNDED")) {
        cout << "[M5] invoices.json updated. Status set to REFUNDED.\n";
    } else {
        cout << "[M5] Warning: could not update invoices.json.\n";
    }
}