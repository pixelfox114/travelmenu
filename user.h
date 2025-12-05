#ifndef USER_H
#define USER_H

#include <string>

using std::string;

class User {
private:
    string id, name, email, password;
    int acckilometers;

public:
    User();
    User(const string& id, const string& name, const string& email, string password);

    string getId() const;
    string getName() const;
    string getEmail() const;
    int getAcckilometers() const;
    void setAll(const string& Id, const string& Name, const string& Email, const string& Password);
    void setName(const string& name);
    void setPassword(const string& Password);
    void setEmail(const string& email);
    void addKilometers(int amount);
    void getUserInfo() const;
    void setAcckilometers(int acckilometers);
    bool login(string email, string password);
};

#endif
