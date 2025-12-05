#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <iostream>
#include "flight.h"
#include "user.h"

class Reservation {
private:
    User* user;
    Flight* flight;
    std::string typeofseat;
    std::string status = "pendiente";

public:
    Reservation();
    Reservation(User* u, Flight* f, const std::string& typeofseat);
    User* getUser();
    Flight* getFlight();
    void getReservationInfo();
    void confirmReservation();
    void cancelReservation();
    void setAll(User* u, Flight* f, const std::string& Typeofseat);

    User* getuser();

};

#endif
