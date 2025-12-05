#include "reservation.h"
Reservation::Reservation()
    : user(nullptr), flight(nullptr), typeofseat("no type of seat"), status("Pendiente") {}


Reservation::Reservation(User* u, Flight* f, const std::string& typeofseat)
    : user(u), flight(f), typeofseat(typeofseat)
{
    std::cout << "Se creo una reserva a nombre de: " << user->getName()
    << " en el vuelo " << flight->getId()
    << ", no olvides confirmarla!" << std::endl;
}

void Reservation::setAll(User* u, Flight* f, const std::string& Typeofseat) {
    user = u;
    flight = f;
    typeofseat = Typeofseat;

}
void Reservation::getReservationInfo() {
    cout << "Reservacion para: " << this->user->getName() << " para el vuelo con ID #"<< this->flight->getId()
    << " Estado: "<<this->status<<endl;
}

void Reservation::confirmReservation() {
    string tryemail;
    string trypassword;
    int price =0;

    while (true) {
        cout << "Para reservar introduce tu email: ";
        getline(cin, tryemail);
        if (tryemail == "EXIT") {
            cout << "Reservacion pendiente!" << endl;
            return;
        }
        cout << "Introduce tu contrasena: ";
        getline(cin, trypassword);
        if (trypassword == "EXIT") {
            cout << "Reservacion pendiente!" << endl;
            return;
        }
        if (user->login(tryemail, trypassword)) {
            cout << "Identidad verificada" << endl;
            break;
        }

        cout << "Credenciales incorrectas. Intenta de nuevo o escribe EXIT para cancelar." << endl;
    }
        if (this->status == "confirmada") {
            cout << "Reservacion ya confirmada!"<<endl;
            return;
        }
        user->addKilometers(flight->getKilometers());

        this -> status = "confirmada";
        if (typeofseat == "vip") {
            flight->removeVIPSeats();
            price = flight->getVipPrices();
            if (user->getAcckilometers() > 50000){
                price = price *0.6;
            }
        }
        else if (typeofseat == "economica") {
            flight->removeEcoSeats();
            price = flight->getEcoPrices();
            if (user->getAcckilometers() > 50000){
                price = price *0.6;
            }
        }

        std::cout << "Reservacion " << this->typeofseat << " para "
        << user->getName() << " confirmada, se agregaron "
        << flight->getKilometers() << " kilometros, con un total de "
        << user->getAcckilometers() << " kilometros acumulados." << " El precio fue de: $"
        << price << std::endl;
    }



void Reservation::cancelReservation() {
    string tryemail;
    string trypassword;
    std::cout << "Para reservar, porfavor ingrese su email: ";
    std::cin>>tryemail;
    std::cout << "Contrasena: ";
    std::cin>>trypassword;
    if (user->login(tryemail,trypassword)) {
        cout << "Identidad verificada"<<endl;
        if (this->status == "confirmada") {
            user->addKilometers((flight->getKilometers() * -1));
            this->status = "cancelada";

            if (typeofseat == "vip") {
                flight->addVIPSeats();
            }
            else if (typeofseat == "economica") {
                flight->addEcoSeats();
            }

            std::cout << "Reservacion " << this->typeofseat << " para "
            << user->getName() << " cancelada, se removieron "
            << flight->getKilometers() << " kilometros, con un total de "
            << user->getAcckilometers() << " kilometros acumulados."
            << std::endl;
        }
        else {
            std::cout << "Hey! No puedes cancelar una reserva que no esta confirmada!"
            << std::endl;
        }
    }
    else {
        std::cout<<"Credenciales incorrectas, porfavor intente de nuevo.";
    }
}
    User* Reservation::getUser() {
        return this->user;
    }
Flight* Reservation::getFlight() {
    return this->flight;
}




