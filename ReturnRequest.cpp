#include "ReturnRequest.h"

ReturnRequest::ReturnRequest(int rid, int uid, int oid, double amt, int reason, const string& n)
    : requestID(rid), userID(uid), orderID(oid), invoiceAmount(amt), reasonCode(reason), note(n) {}

int ReturnRequest::getRequestID() const { return requestID; }
int ReturnRequest::getUserID() const { return userID; }
int ReturnRequest::getOrderID() const { return orderID; }
double ReturnRequest::getInvoiceAmount() const { return invoiceAmount; }
int ReturnRequest::getReasonCode() const { return reasonCode; }
string ReturnRequest::getNote() const { return note; }