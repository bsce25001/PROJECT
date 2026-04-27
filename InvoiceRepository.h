#ifndef INVOICEREPOSITORY_H
#define INVOICEREPOSITORY_H

#include <string>
#include <fstream>
#include "json.hpp"
#include "bsce25001.h"     // Storage<T>
#include "Invoice.h"

using json = nlohmann::json;
using namespace std;

class InvoiceRepository {
private:
    string filePath;

public:
    explicit InvoiceRepository(const string& path = "invoices.json");

    Storage<Invoice> loadAll() const;
    bool saveAll(const Storage<Invoice>& invoices) const;

    bool findFirstByUserID(int userID, Invoice& outInvoice) const;
    bool updateStatusByOrderID(int orderID, const string& newStatus);
};

#endif