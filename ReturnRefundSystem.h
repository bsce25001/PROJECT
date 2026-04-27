#ifndef RETURNREFUND_SYSTEM_H
#define RETURNREFUND_SYSTEM_H

#include <iostream>
#include <limits>
#include <string>

#include "InvoiceRepository.h"
#include "RefundRulesEngine.h"
#include "RefundProcessor.h"
#include "ReturnRequest.h"

using namespace std;

class ReturnRefundSystem {
private:
    InvoiceRepository repo;
    RefundRulesEngine rules;
    RefundProcessor processor;
    int nextRequestID;

public:
    explicit ReturnRefundSystem(const string& invoiceFile = "invoices.json");
    void run();
};

#endif