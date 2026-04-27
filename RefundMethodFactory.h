#ifndef REFUNDMETHODFACTORY_H
#define REFUNDMETHODFACTORY_H

#include <string>
#include "RefundMethod.h"

using namespace std;

class RefundMethodFactory {
public:
    static RefundMethod* create(const string& paymentMethod);
};

#endif