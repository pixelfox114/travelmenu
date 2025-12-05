#ifndef VALIDATE_INT_H
#define VALIDATE_INT_H

#include <string>

int validateInt(const std::string& message, int min, int max);
std::string validateString(const std::string& message);
std::string validateEmailAddress(const std::string& email);
std::string validatePassword(const std::string& password);
#endif