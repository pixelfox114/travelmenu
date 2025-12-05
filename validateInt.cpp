#include "validateInt.h"
#include <iostream>
#include <algorithm>
#include <regex>
int validateInt(const std::string& message, int min, int max) {
    std::string input;

    while (true) {
        std::cout << message;
        std::getline(std::cin, input);

        bool valid = !input.empty() && std::all_of(input.begin(), input.end(),
            [](char c) { return std::isdigit(c); });

        if (!valid) {
            std::cout << "Por favor ingresa un numero valido.\n";
            continue;
        }
        int value = std::stoi(input);
        if (input.size() > 10) {
            std::cout << "Numero demasiado grande.\n";
            continue;
        }

        if (value < min || value > max) {
            std::cout << "El numero debe estar entre " << min << " y " << max << ".\n";
            continue;

        }
        return value;
    }
}


std::string validateString(const std::string& message) {
    std::string input;

    while (true) {
        std::cout << message;
        std::getline(std::cin, input);
        if (input.size() <= 0) {
            std::cout << "Nombre demasiado corto." <<std::endl;
            continue;
        }
        if (input.size() > 100) {
            std::cout << "Nombre demasiado grande."<<std::endl;
            continue;
        }
        bool valid = !input.empty() && std::all_of(input.begin(), input.end(),
            [](char c) { return std::isalpha(c)||c== ' '; });
        if (!valid) {
            std::cout << "Por favor ingrese un nombre valido.\n";
            continue;
        }

        return input;
    }
}

std::string validateEmailAddress(const std::string& message) {
    std::string email;
    const std::regex pattern(R"((^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$))");
    while (true) {
        std::cout << message;
        std::getline(std::cin, email);

        if (std::regex_match(email, pattern)) {
            return email;
        }
        std::cout << "Email invalido, por favor intente nuevamente.\n";
    }
}

std::string validatePassword(const std::string& message) {
    std::string input;
    while (true) {
        std::cout << message;
        std::getline(std::cin, input);
        if (input.size() < 8) {
            std::cout << "Password demasiado corto. Minimo 8 caracteres! " <<std::endl;
            continue;
        }
        if (input.size() > 100) {
            std::cout << "Password demasiado grande. Maximo 100 caracteres. nomames ya me quiero dormir zzz"<<std::endl;
            continue;
        }
        bool valid = !input.empty() && std::all_of(input.begin(), input.end(),
            [](char c) { return std::isalpha(c)||std::isdigit(c)||std::ispunct(c); });
        if (!valid) {
            std::cout << "Por favor ingrese un nombre valido.\n";
            continue;
        }

        return input;
    }
}
