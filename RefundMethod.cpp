#include "RefundMethod.h"

bool CreditCardRefund::refund(double amount, string& msg) {
    msg = "Refunded to Credit Card. Amount: Rs. " + to_string(amount);
    return true;
}
string CreditCardRefund::methodName() const { return "Credit Card"; }

bool CashRefund::refund(double amount, string& msg) {
    msg = "Refunded in Cash. Amount: Rs. " + to_string(amount);
    return true;
}
string CashRefund::methodName() const { return "Cash"; }

bool OnlineRefund::refund(double amount, string& msg) {
    msg = "Refunded to Online account. Amount: Rs. " + to_string(amount);
    return true;
}
string OnlineRefund::methodName() const { return "Online"; }