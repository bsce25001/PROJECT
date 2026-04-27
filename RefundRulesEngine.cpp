#include "RefundRulesEngine.h"

RefundRulesEngine::RefundRulesEngine(double minEligible, double cap)
    : minAmountEligible(minEligible), refundCap(cap) {}

bool RefundRulesEngine::isEligible(const Invoice& inv, const ReturnRequest& req, string& msg) const {
    if (inv.getUserID() != req.getUserID()) {
        msg = "Refund denied: User ID mismatch.";
        return false;
    }

    if (inv.getAmount() < minAmountEligible) {
        msg = "Refund denied: Invalid invoice amount.";
        return false;
    }

    if (inv.getStatus() == "CANCELLED") {
        msg = "Refund denied: Order is CANCELLED.";
        return false;
    }

    if (inv.getStatus() == "REFUNDED") {
        msg = "Refund denied: Already REFUNDED.";
        return false;
    }

    // reasonCode 4 = Other => note required
    if (req.getReasonCode() == 4 && req.getNote().empty()) {
        msg = "Refund denied: Note is required for OTHER reason.";
        return false;
    }

    msg = "Eligible for refund.";
    return true;
}

double RefundRulesEngine::calculateRefundAmount(const Invoice& inv, const ReturnRequest& /*req*/) const {
    // refund amount = the billed final amount saved by PriceCalculator into invoices.json
    double refund = inv.getAmount();
    if (refund > refundCap) refund = refundCap;
    return refund;
}