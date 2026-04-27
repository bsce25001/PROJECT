#ifndef RETURN_H
#define RETURN_H

#include <iostream>
#include <string>

class Return {
protected:
    int returnID;
    float amount;

public:
    Return();
    Return(int, float);
    virtual ~Return();

    virtual void processReturn();
    virtual void saveToJSON(const std::string& filename);
    virtual void loadFromJSON(const std::string& filename);

    void setAmount(float a);
    float getAmount() const;
    int getReturnID() const;

    Return operator+(const Return &obj);
    friend std::ostream& operator<<(std::ostream&, const Return&);
};

#endif