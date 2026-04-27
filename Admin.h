#pragma once
#ifndef ADMIN_H
#define ADMIN_H

#include "AppMember.h"

// Admin user role (AppMember-based) used by SystemManager (register/login/save/load)
class Admin : public AppMember {
public:
    Admin();

    Admin(int id,
          const std::string& username,
          const std::string& password,
          const std::string& email,
          const std::string& currentDate);

    std::string getRole() const override;
    void displayInfo() const override;

    json toJson() const override;
    void fromJson(const json& j) override;
};

#endif // ADMIN_H