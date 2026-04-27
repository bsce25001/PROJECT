#ifndef REFUNDPROCESSOR_H
#define REFUNDPROCESSOR_H

#include <string>
#include "Invoice.h"
#include "ReturnRequest.h"
#include "RefundRulesEngine.h"
#include "RefundMethodFactory.h"

using namespace std;

class RefundProcessor {
private:
    RefundRulesEngine rules;

public:
    explicit RefundProcessor(const RefundRulesEngine& rules);

    bool process(const Invoice& inv, const ReturnRequest& req,
                 double& refundedAmount, string& msg) const;
};

#endif