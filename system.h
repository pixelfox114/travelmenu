#ifndef SYSTEM_H
#define SYSTEM_H

#include <iostream>
#include <string>
#include "User.h"
#include "Flight.h"
#include "Reservation.h"
#include <limits>
using namespace std;

class Flight;
class User;
class Reservation;

class System {
private:
    int nextFlightId = 1;
    int nextUserId = 1;
    int nextReservationId = 1;

    Flight flights[10];
    User users[10];
    Reservation reservations[10];

    bool flightsused[10] = {false};
    bool usersused[10] = {false};
    bool reservationsused[10] = {false};

    int flightcount = 0;
    int usercount = 0;
    int reservationcount = 0;

public:
    System();
    void systemStart();

    Flight* getFlights();
    User* getUsers();
    Reservation* getReservations();

    void createFlight();
    void deleteFlight();
    void showFlights();
    void showFlightAttribute();
    void changeFlightAttribute();
    void searchFlightByDates();

    void createUser();
    void deleteUser();
    void showUsers();
    void showUserAttribute();
    void changeUserAttribute();

    void createReservation();
    void deleteReservation();
    void showReservations();
    void confirmReservation();
    void cancelReservation();

};

#endif
