#include "RefundMethodFactory.h"

RefundMethod* RefundMethodFactory::create(const string& paymentMethod) {
    if (paymentMethod == "Credit Card") return new CreditCardRefund();
    if (paymentMethod == "Cash")        return new CashRefund();
    if (paymentMethod == "Online")      return new OnlineRefund();
    return new OnlineRefund(); // default
}