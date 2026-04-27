#ifndef REFUNDMETHOD_H
#define REFUNDMETHOD_H

#include <string>

using namespace std;

class RefundMethod {
public:
    virtual ~RefundMethod() {}
    virtual bool refund(double amount, string& msg) = 0;
    virtual string methodName() const = 0;
};

class CreditCardRefund : public RefundMethod {
public:
    bool refund(double amount, string& msg) override;
    string methodName() const override;
};

class CashRefund : public RefundMethod {
public:
    bool refund(double amount, string& msg) override;
    string methodName() const override;
};

class OnlineRefund : public RefundMethod {
public:
    bool refund(double amount, string& msg) override;
    string methodName() const override;
};

#endif