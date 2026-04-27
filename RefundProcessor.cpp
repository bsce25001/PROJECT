#include "RefundProcessor.h"

RefundProcessor::RefundProcessor(const RefundRulesEngine& r) : rules(r) {}

bool RefundProcessor::process(const Invoice& inv, const ReturnRequest& req,
                              double& refundedAmount, string& msg) const {
    string eligibleMsg;
    if (!rules.isEligible(inv, req, eligibleMsg)) {
        refundedAmount = 0.0;
        msg = eligibleMsg;
        return false;
    }

    refundedAmount = rules.calculateRefundAmount(inv, req);

    RefundMethod* method = RefundMethodFactory::create(inv.getPaymentMethod());
    string paymentMsg;
    bool ok = method->refund(refundedAmount, paymentMsg);
    delete method;

    if (!ok) {
        refundedAmount = 0.0;
        msg = "Refund failed while processing payment.";
        return false;
    }

    msg = eligibleMsg + string(" ") + paymentMsg;
    return true;
}