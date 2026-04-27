#ifndef REFUND_H
#define REFUND_H

#include "Return.h"
#include <string>
using namespace std;

class Refund : public Return {
private:
    string status;

public:
    Refund();
    Refund(int, float, string);
    ~Refund();

    void processReturn() override;
    void saveToJSON(const string& filename) override;
    void loadFromJSON(const string& filename) override;

    void setStatus(string s) { status = s; }
    string getStatus() const;

    // Static method to create refund from the input givin by user
    static Refund createFromUser();
    

    Refund(const Refund &obj);
};

#endif