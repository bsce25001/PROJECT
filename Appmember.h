#pragma once
#ifndef APPMEMBER_H
#define APPMEMBER_H

#include <string>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

// Abstract base class for all users in the system
class AppMember {
protected:
    int    id;
    string username;
    string password;
    string email;
    string currentDate; // changed from int → string (YYYY-MM-DD)

public:
    AppMember();
    AppMember(int id, const string& username, const string& password,
              const string& email, const string& currentDate);
    virtual ~AppMember();

    // Getters
    int         getId()          const;
    string      getUsername()    const;
    string      getEmail()       const;
    string      getCurrentDate() const;

    // Setters
    void setUsername(const string& username);
    void setPassword(const string& password);
    void setEmail(const string& email);
    void setCurrentDate(const string& date);

    // Password check
    bool checkPassword(const string& pwd) const;

    // Pure virtual – every role must implement these
    virtual string getRole()     const = 0;
    virtual void   displayInfo() const = 0;

    // Serialisation helpers
    virtual json   toJson()         const = 0;
    virtual void   fromJson(const json& j)  = 0;

    // Operator overloads
    bool operator==(const AppMember& other) const;
    friend ostream& operator<<(ostream& os, const AppMember& member);
};

#endif // APPMEMBER_H