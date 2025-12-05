#include <iostream>
#include <ostream>

#include "User.h"
User::User(){
    id = "empty";
    name = "empty name";
    email = "empty email";
    password = "empty password";
    acckilometers = 0;

}
User::User(const string& id, const string& name, const string& email, string password)
    : id(id), name(name), email(email),password(password), acckilometers(0) {}
string User::getId() const { return id; }
string User::getName() const { return name; }
string User::getEmail() const { return email; }
int User::getAcckilometers() const { return acckilometers; }
void User::setName(const string& name) { this->name = name; }
void User::setEmail(const string& email) { this->email = email; }
void User::addKilometers(int amount) { acckilometers += amount; }
void User::getUserInfo()const{
    std::cout << "Usuario con ID #" << this->id << " con nombre " << this->name
    << " y con email "<< this->email<< ", con un total de " << acckilometers << " kilometros acumulados." << std::endl;
    return;
}
void User::setPassword(const string& Password) { this->password = Password; }

void User::setAcckilometers(int acckilometers) { this->acckilometers = acckilometers; }
void User::setAll(const string &Id, const string &Name, const string &Email, const string &Password) {
    id = Id;
    name = Name;
    email = Email;
    password = Password;
}

bool User::login(string email, string password) {
    std::cout << "Intentando iniciar sesion como: " << name <<std::endl;
    if (email == this->email && password == this->password) {
        return true;
    }

    return false;
}
