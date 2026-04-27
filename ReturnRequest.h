#ifndef RETURNREQUEST_H
#define RETURNREQUEST_H

#include <string>

using namespace std;

class ReturnRequest {
private:
    int requestID;
    int userID;
    int orderID;
    double invoiceAmount; // comes from invoices.json (created by PriceCalculator in M4)
    int reasonCode;       // 1..4 (no enum)
    string note;

public:
    ReturnRequest(int requestID, int userID, int orderID, double invoiceAmount,
                  int reasonCode, const string& note);

    int getRequestID() const;
    int getUserID() const;
    int getOrderID() const;
    double getInvoiceAmount() const;
    int getReasonCode() const;
    string getNote() const;
};

#endif