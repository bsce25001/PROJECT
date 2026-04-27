#ifndef REFUNDRULESENGINE_H
#define REFUNDRULESENGINE_H

#include <string>
#include "Invoice.h"
#include "ReturnRequest.h"

using namespace std;

class RefundRulesEngine {
private:
    double minAmountEligible;
    double refundCap;

public:
    RefundRulesEngine(double minEligible = 1.0, double cap = 500000.0);

    bool isEligible(const Invoice& inv, const ReturnRequest& req, string& msg) const;
    double calculateRefundAmount(const Invoice& inv, const ReturnRequest& req) const;
};

#endif