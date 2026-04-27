#include "InvoiceRepository.h"

InvoiceRepository::InvoiceRepository(const string& path) : filePath(path) {}

Storage<Invoice> InvoiceRepository::loadAll() const {
    Storage<Invoice> invoices;

    ifstream in(filePath.c_str());
    if (!in.is_open()) return invoices;
    if (in.peek() == ifstream::traits_type::eof()) return invoices;

    try {
        json data;
        in >> data;
        if (!data.is_array()) return invoices;

        for (size_t i = 0; i < data.size(); ++i) {
            Invoice inv;
            if (Invoice::tryParse(data[i], inv)) invoices.add(inv);
        }
    } catch (...) {
        // ignore
    }

    return invoices;
}

bool InvoiceRepository::saveAll(const Storage<Invoice>& invoices) const {
    json out = json::array();
    for (int i = 0; i < invoices.getSize(); ++i) {
        out.push_back(invoices.get(i).toJson());
    }

    ofstream o(filePath.c_str());
    if (!o.is_open()) return false;

    o << out.dump(4) << "\n"; // no iomanip
    return true;
}

bool InvoiceRepository::findFirstByUserID(int userID, Invoice& outInvoice) const {
    Storage<Invoice> invoices = loadAll();
    for (int i = 0; i < invoices.getSize(); ++i) {
        Invoice inv = invoices.get(i);
        if (inv.getUserID() == userID) {
            outInvoice = inv;
            return true;
        }
    }
    return false;
}

bool InvoiceRepository::updateStatusByOrderID(int orderID, const string& newStatus) {
    Storage<Invoice> invoices = loadAll();
    bool updated = false;

    for (int i = 0; i < invoices.getSize(); ++i) {
        if (invoices[i].getOrderID() == orderID) {
            invoices[i].setStatus(newStatus);
            updated = true;
        }
    }

    if (!updated) return false;
    return saveAll(invoices);
}