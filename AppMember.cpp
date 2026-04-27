#include "AppMember.h"

AppMember::AppMember()
    : id(0), username(""), password(""), email(""), currentDate("") {}

AppMember::AppMember(int id, const string& username, const string& password,
                     const string& email, const string& currentDate)
    : id(id), username(username), password(password),
      email(email), currentDate(currentDate) {}

AppMember::~AppMember() {}

int AppMember::getId() const { return id; }
string AppMember::getUsername() const { return username; }
string AppMember::getEmail() const { return email; }
string AppMember::getCurrentDate() const { return currentDate; }

void AppMember::setUsername(const string& u) { username = u; }
void AppMember::setPassword(const string& p) { password = p; }
void AppMember::setEmail(const string& e) { email = e; }
void AppMember::setCurrentDate(const string& d) { currentDate = d; }

bool AppMember::checkPassword(const string& pwd) const {
    return password == pwd;
}

// FIX: was declared in header but missing => linker issues if used
bool AppMember::operator==(const AppMember& other) const {
    return id == other.id;
}

ostream& operator<<(ostream& os, const AppMember& m) {
    os << "[" << m.getRole() << "] ID:" << m.id
       << " User:" << m.username
       << " Email:" << m.email
       << " Date:" << m.currentDate;
    return os;
}