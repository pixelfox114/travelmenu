#include <iostream>
#include "flight.h"
#include "user.h"
#include "string"
#include "reservation.h"
#include "testing.cpp"
#include "validateInt.h"
#include <algorithm>
#include <regex>
#include "system.h"
#include <limits>
using std::string;
using std::cout;
using std::cin;
using std::endl;
using std::array;
using std::ignore;
using std::getline;

System::System(){}

void System::systemStart(){
        int selection = 0;
        while (true) {
            cout<<"\n---Menu De Viaje--" << endl;
            cout<<"Selecciona una opcion:"<<endl;
            cout<<"1) Dar de alta vuelo."<<endl;
            cout<<"2) Mostrar vuelos."<<endl;
            cout<<"3) Mostrar informacion de un vuelo"<<endl;
            cout<<"4) Eliminar vuelo."<<endl;
            cout<<"5) Dar de alta usuario."<<endl;
            cout<<"6) Mostrar usuarios."<<endl;
            cout<<"7) Mostrar informacion de un usuario"<<endl;
            cout<<"8) Eliminar usuario."<<endl;
            cout<<"9) Mostrar reservaciones."<<endl;
            cout<<"10) Realizar reservacion."<<endl;
            cout<<"11) Confirmar reservacion."<<endl;
            cout<<"12) Cancelar reservacion."<<endl;
            cout<<"13) Eliminar reservacion."<<endl;
            cout << "14) Buscar vuelo entre fechas."<<endl;
            cout << "15) Modificar informacion de un vuelo."<<endl;
            cout << "16) Modificar informacion de un usuario."<<endl;
            cout<<"17) Salir."<<endl;
            cout<<"-"<<endl;
            cin >> selection;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                cout << "Entrada invalida, por favor ingresa un numero." << endl;
                continue;
            }
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            switch (selection) {
                case 1: createFlight(); break;
                case 2: showFlights(); break;
                case 3: showFlightAttribute(); break;
                case 4: deleteFlight(); break;
                case 5: createUser(); break;
                case 6: showUsers(); break;
                case 7: showUserAttribute(); break;
                case 8: deleteUser(); break;
                case 9: showReservations(); break;
                case 10: createReservation(); break;
                case 11: confirmReservation();break;
                case 12: cancelReservation();break;
                case 13: deleteReservation();break;
                case 14: searchFlightByDates();break;
                case 15: changeFlightAttribute();break;
                case 16: changeUserAttribute();break;

                case 17: cout << "Saliendo del sistema." << endl; return;
                default: cout << "Opcion invalida, intenta de nuevo." << endl;
            }
        }
    }

    Flight* System::getFlights() {
        return flights;
    }
    User* System::getUsers() {
        return users;
    }
    Reservation* System::getReservations() {
        return reservations;
    }
    void System::createFlight() {
        if (flightcount >= 10){
            cout << "Hey! numero maximo de vuelos alcanzado, tienes que borrar uno." <<endl;
            return;
        }
        int kilometers, ecoprice,vipprice,day,month,year;
        string destination, origin, company,id,size;
        cout << "---Creando vuelo, proporcione la informacion necesaria---" <<endl;
        kilometers = validateInt("Kilometros de recorrido: ", 0, 1000000);
        origin = validateString("Origen: ");
        destination = validateString("Destino: ");
        company = validateString("Aerolinea: ");
        do {
            size = validateString("Tamano del avion (s/m/l): ");

            if (size != "s" && size != "m" && size != "l" &&
                size != "S" && size != "M" && size != "L") {
                cout << "Error: tamano invalido. Solo usa: s, m o l." << endl;
                }

        } while (
            size != "s" && size != "m" && size != "l" &&
            size != "S" && size != "M" && size != "L"
        );
        ecoprice = validateInt("Precio del asiento economico: ",0,1000000);
        vipprice = validateInt("Precio del asiento VIP: ",0,1000000);
        day = validateInt("Dia del vuelo 0-31: ",0,31);
        month = validateInt("Mes del vuelo 0-12:  ",0,12);
        year = validateInt("Year del vuelo: 2000-3000: ",2000,3000);
        int index = -1;
        for (int i = 0; i < 10; i++) {
            if (!flightsused[i]) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Error: no hay espacio disponible.(por alguna razon, en realidad este mensaje de error no deberia "
                    "ser mostrado, que hiciste?."<<endl;
            return;
        }
        id = std::to_string(index +1);
        flights[index].setAll(kilometers,origin,destination,
            company,id,size,ecoprice,vipprice,day,month,year);
        cout << "Vuelo creado! " <<"Numero total de vuelos: " << flightcount+1<<endl;
        flights[index].getAll();
        flightsused[index] = true;
        flightcount++;


    }
    void System::deleteFlight() {
        if (flightcount <= 0) {
            cout << "No hay vuelos para eliminar." << endl;
            return;
        }
        int id;
        id = validateInt("Introduce el ID del vuelo a eliminar: ", 1, 10);
        int index = id - 1;
        for (int i = 0; i < 10; i++) {
            if (reservationsused[i] && reservations[i].getFlight() == &flights[index]) {
                cout << "No se puede eliminar este vuelo, tiene reservaciones activas!" << endl;
                return;
            }
        }

        if (!flightsused[index]) {
            cout << "Ese vuelo ya ha sido eliminado o no existe." << endl;
            return;
        }
        flights[index] = Flight();
        flightsused[index] = false;
        flightcount--;
        cout << "---Vuelo con ID " << id << " eliminado correctamente.---" << endl;
    }
    void System::showFlights() {
        if (flightcount <1) {
            cout << "---No hay vuelos para mostrar!"<<endl;
            return;
        }
        cout << "---Mostrando todos los vuelos guardados---"<<endl;
        for (int i = 0; i < 10; i++) {
            if (!flightsused[i]) continue;
            cout << i+1 << ") ";
            flights[i].getFlightInfo();
            cout << endl;
        }
    }

    void System::createUser() {
        if (usercount >= 10){
            cout << "Hey! numero maximo de usuarios alcanzado, tienes que borrar uno." <<endl;
            return;
        }
        string id,name,email,password;
        cout << "---Creando usuario, proporcione la informacion necesaria---" << endl;

        name = validateString("Ingrese su nombre: ");
        email = validateEmailAddress("Ingrese su email: ");
        password = validatePassword("Ingrese su password: ");
        id = std::to_string(usercount +1);int index = -1;
        for (int i = 0; i < 10; i++) {
            if (!usersused[i]) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Error: no hay espacio disponible.(por alguna razon, en realidad este mensaje de error no deberia "
                    "ser mostrado, que hiciste?."<<endl;
            return;
        }
        id = std::to_string(index +1);
        users[index].setAll(id, name, email, password);
        cout << "Usuario creado! " <<"Numero total de usuarios: " << usercount+1<<endl;
        users[index].getUserInfo();
        usersused[index] = true;
        usercount++;

    }
    void System::deleteUser() {
        if (usercount <= 0) {
                cout << "No hay usuarios para eliminar." << endl;
                return;
            }

            int id;
            id = validateInt("Introduce el ID del usuario a eliminar: ", 1, 10);
            int index = id - 1;
        for (int i = 0; i < 10; i++) {
            if (reservationsused[i] && reservations[i].getUser() == &users[index]) {
                cout << "No se puede eliminar este usuario, tiene reservaciones activas!" << endl;
                return;
            }
        }
            if (!usersused[index]) {
                cout << "Ese usuario ya ha sido eliminado o no existe." << endl;
                return;
            }
            users[index] = User();
            usersused[index] = false;
            usercount--;
            cout << "---Usuario con ID " << id << " eliminado correctamente.---" << endl;
        }

    void System::showUsers() {
        if (usercount <1) {
            cout << "---No hay usuarios para mostrar!"<<endl;
            return;
        }
        cout << "---Mostrando todos los usuarios guardados---"<<endl;
        for (int i = 0; i < 10; i++) {
            if (!usersused[i]) continue;
            cout << i+1 << ") ";
            users[i].getUserInfo();
            cout << endl;
        }
    }

    void System::createReservation() {
        if (reservationcount >= 10){
            cout << "Hey! numero maximo de reservaciones alcanzado, tienes que borrar uno!" <<endl;
            return;
        }
        if (usercount<=0) {
            cout<<"Hey! No hay usuarios para reservar!"<<endl;
            return;
        }
        if (flightcount<=0) {
            cout<<"Hey! No hay vuelos para reservar!"<<endl;
            return;
        }

        string userid,flightid,typeofseat,decision;
        cout << "---Creando reservacion, proporcione la informacion necesaria---" << endl;
        int userindex = validateInt("ID del usuario para la reserva: ", 1, 10)-1;
        int flightindex = validateInt("ID del vuelo para la reserva: ", 1, 10)-1;
        if (!usersused[userindex]) {
            cout << "ID De usuario invalido!" << endl;
            return;
        }
        if (!flightsused[flightindex]) {
            cout << "ID De vuelo invalido!" << endl;
            return;
        }

        while (true) {
            cout << "Economica o VIP? E/V" << endl;
            getline(cin, typeofseat);
            if (typeofseat == "E" || typeofseat == "e") {
                typeofseat = "economica";
                break;
            }

            if (typeofseat == "v" || typeofseat == "V") {
                typeofseat = "vip";
                break;
            }
            cout << "Respuesta invalida, usa E o V." << endl;
        }
        int index = -1;
        for (int i = 0; i < 10; i++) {
            if (!reservationsused[i]) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Error: no hay espacio disponible.(por alguna razon, en realidad este mensaje de error no deberia "
                    "ser mostrado, que hiciste?."<<endl;
            return;
        }
        string id;
        id = std::to_string(index +1);
        reservations[index].setAll(&users[userindex],&flights[flightindex], typeofseat);
        cout << "Reservacion creada! " <<"Numero total de reservaciones: " << reservationcount+1<<endl;
        reservations[index].getReservationInfo();
        reservationsused[index] = true;
        reservationcount++;

        while (true) {
            cout << "Quieres confirmar tu reservacion? Y/N" << endl;
            getline(cin, decision);

            if (decision == "Y" || decision == "y") {
                reservations[index].confirmReservation();
                break;
            }

            if (decision == "N" || decision == "n") {
                cout << "Reservacion pendiente." << endl;
                break;
            }

            cout << "Respuesta invalida, usa Y o N." << endl;
        }



    }
    void System::deleteReservation() {
        if (reservationcount <= 0) {
            cout << "No hay reservaciones para eliminar." << endl;
            return;
        }
        int id;
        id = validateInt("Introduce el ID de la reservacion a eliminar: ", 1, 10);
        int index = id - 1;
        if (!reservationsused[index]) {
            cout << "Esa reservacion ya ha sido eliminado o no existe." << endl;
            return;
        }
        reservations[index] = Reservation();
        reservationsused[index] = false;
        reservationcount--;
        cout << "---Reservacion con ID " << id << " eliminada correctamente.---" << endl;
    }
    void System::showReservations() {
        if (reservationcount <1) {
            cout << "---No hay reservaciones para mostrar!"<<endl;
            return;
        }
        cout << "---Mostrando todas las reservaciones guardadas---"<<endl;
        for (int i = 0; i < 10; i++) {
            if (!reservationsused[i]) continue;
            cout << i+1 << ") ";
            reservations[i].getReservationInfo();
            cout << endl;
        }
    }
    void System::confirmReservation() {
        string decision;
        int index;
        index = validateInt("Ingresa el ID de reservacion a confirmar:", 1, 10)-1;
        if (!reservationsused[index]) {
            cout << "Reservacion no existe!" << endl;
            return;
        }

        while (true) {
            cout << "Quieres confirmar tu reservacion? Y/N" << endl;
            getline(cin, decision);

            if (decision == "Y" || decision == "y") {
                reservations[index].confirmReservation();
                break;
            }

            if (decision == "N" || decision == "n") {
                cout << "Reservacion pendiente." << endl;
                break;
            }

            cout << "Respuesta invalida, usa Y o N." << endl;
        }

    }

    void System::cancelReservation() {
        string decision;
        int index;
        index = validateInt("Ingresa el ID de reservacion a cancelar:", 1, 10)-1;
        if (!reservationsused[index]) {
            cout << "Reservacion no existe!" << endl;
            return;
        }

        while (true) {
            cout << "Quieres cancelar tu reservacion? Y/N" << endl;
            getline(cin, decision);

            if (decision == "Y" || decision == "y") {
                reservations[index].cancelReservation();
                break;
            }

            if (decision == "N" || decision == "n") {
                cout << "Reservacion no cancelada." << endl;
                break;
            }

            cout << "Respuesta invalida, usa Y o N." << endl;
        }

    }


    void System::searchFlightByDates() {
        cout << "Buscando vuelo entre dos fechas, primero ingrese la informacion de la fecha inicial:"<<endl;
        int firstday, firstmonth, firstyear, secondday,secondmonth,secondyear;
        firstday = validateInt("Ingrese dia de la primera fecha: ",0,31);
        firstmonth = validateInt("Ingrese mes de la primera fecha: ",0,12);
        firstyear = validateInt("Ingrese year de la primera fecha: ",2000,3000);
        secondday = validateInt("Ingrese dia de la segunda fecha: ",0,31);
        secondmonth = validateInt("Ingrese mes de la segunda fecha: ", 0,12);
        secondyear = validateInt("Ingrese year de la segundo fecha: ",2000,3000);
        int startDate = firstyear*10000 + firstmonth*100 + firstday;
        int endDate   = secondyear*10000 + secondmonth*100 + secondday;
        if (startDate > endDate) {
            cout << "Rango de fechas invalido!" << endl;
            return;
        }

        int index = -1;
        for (int i = 0; i < 10; i++) {
            if (flightsused[i]) {
                flights[i].getFlightInfo();
                cout <<"Fecha de salida: "<<flights[i].getDate()<<endl;

                break;
            }
            else {
                cout << "Ningun vuelo encontrado!"<<endl;
            }
        }
    }
    void System::showFlightAttribute() {
        int id = validateInt("ID del vuelo: ", 1, 10);
        int index = id - 1;

        if (!flightsused[index]) {
            cout << "Ese vuelo no existe." << endl;
            return;
        }

        cout << "Que atributo deseas ver?" << endl;
        cout << "1) Fecha\n2) Origen\n3) Destino\n4) Compania\n5) Precio\n6) Kilometros\n7) Salir\n";
        int choice = validateInt("Selecciona: ", 1, 7);
        cout << "\n--- Atributo solicitado ---\n";
        Flight* f = &flights[index];

        switch (choice) {
            case 1: cout << "Fecha: " << f->getDate() << endl; break;
            case 2: cout << "Origen: " << f->getOrigin() << endl; break;
            case 3: cout << "Destino: " << f->getDestination() << endl; break;
            case 4: cout << "Compania: " << f->getCompany() << endl; break;
            case 5: f->getPrices(); break;
            case 6: cout << "Kilometros:" << f->getKilometers()<<endl; break;
            case 7: return;
        }
    }
    void System::showUserAttribute() {
        int id = validateInt("ID del usuario: ", 1, 10);
        int index = id - 1;

        if (!usersused[index]) {
            cout << "Ese usuario no existe." << endl;
            return;
        }

        cout << "\n¿Que atributo deseas ver?" << endl;
        cout << "1) ID" << endl;
        cout << "2) Nombre" << endl;
        cout << "3) Email" << endl;
        cout << "4) Kilometros acumulados" << endl;
        cout << "5) Informacion completa" << endl;

        int choice = validateInt("Selecciona: ", 1, 5);

        User* u = &users[index];
        cout << "\n--- Atributo solicitado ---\n";
        switch (choice) {
            case 1:
                cout << "ID: " << u->getId() << endl;
                break;

            case 2:
                cout << "Nombre: " << u->getName() << endl;
                break;

            case 3:
                cout << "Email: " << u->getEmail() << endl;
                break;

            case 4:
                cout << "Kilometros acumulados: " << u->getAcckilometers() << endl;
                break;

            case 5:
                u->getUserInfo();
                break;
        }
        cout << "---------------------------\n";
    }

    void System::changeFlightAttribute() {
    int id = validateInt("ID del vuelo a modificar: ", 1, 10);
    int index = id - 1;
    if (!flightsused[index]) {
        cout << "Ese vuelo no existe." << endl;
        return;
    }
    Flight* f = &flights[index];
    cout << "\n--- ¿Que atributo deseas modificar? ---" << endl;
    cout << "1) Kilometros" << endl;
    cout << "2) Origen" << endl;
    cout << "3) Destino" << endl;
    cout << "4) Compania" << endl;
    cout << "5) Fecha" << endl;
    cout << "6) Precios" << endl;
    cout << "7) Mostrar informacion completa antes de editar" << endl;
        cout << "8) Salir" << endl;
    int choice = validateInt("Selecciona opcion: ", 1, 8);
    switch (choice) {
        case 1: {
            int km = validateInt("Nuevos kilometros: ", 0, 1000000);
            f->setKilometers(km);
            cout << "Kilometros actualizados." << endl;
            break;
        }
        case 2: {
            string orig;
            cout << "Nuevo origen: ";
            getline(cin, orig);
            f->setOrigin(orig);
            cout << "Origen actualizado." << endl;
            break;
        }
        case 3: {
            string dest;
            cout << "Nuevo destino: ";
            getline(cin, dest);
            f->setDestination(dest);
            cout << "Destino actualizado." << endl;
            break;
        }
        case 4: {
            string comp;
            cout << "Nueva compania: ";
            getline(cin, comp);
            f->setCompany(comp);
            cout << "Compania actualizada." << endl;
            break;
        }
        case 5: {
            int d = validateInt("Nuevo dia: ", 1, 31);
            int m = validateInt("Nuevo mes: ", 1, 12);
            int y = validateInt("Nuevo year: ", 2000, 3000);
            f->setDate(d, m, y);
            cout << "Fecha actualizada." << endl;
            break;
        }
        case 6: {
            int eco = validateInt("Nuevo precio economico: ", 0, 1000000);
            int vip = validateInt("Nuevo precio VIP: ", 0, 1000000);
            f->setPrices(eco, vip);
            cout << "Precios actualizados." << endl;
            break;
        }
        case 7:
            f->getFlightInfo();
            return;
        case 8: {
            return;
        }
    }
    cout << "Cambio realizado con exito.\n";
}
    void System::changeUserAttribute() {

        int id,choice;
        id = validateInt("Ingrese el ID del usuario a modificar: ", 1, 10);
        if (!usersused[id-1]) {
            cout << "Ese usuario no existe." << endl;
            return;
        }
        string email, pass, newvalue;
        email = validateEmailAddress("Ingrese su email: ");
        pass = validatePassword("Ingrese su password: ");

        if (!users[id-1].login(email, pass)) {
            cout << "Inicio de sesion fallido, credenciales incorrectas!.\n";
            return;
        }

        cout << "Sesion iniciada correctamente!\n";

        cout << "\nQue atributo quieres cambiar?\n";
        cout << "1) Nombre\n";
        cout << "2) Email\n";
        cout << "3) Contrasena\n";
        cout << "4) Salir\n";
        choice = validateInt("Selecciona:",1,4);
        switch (choice) {
            case 1:
                newvalue = validateString("Ingrese nombre nuevo:");
                users[id-1].setName(newvalue);
                break;
            case 2:
                newvalue = validateEmailAddress("Ingrese email nuevo:");
                users[id-1].setEmail(newvalue);
                break;
            case 3:
                newvalue = validatePassword("Ingrese password nuevo:");
                users[id-1].setPassword(newvalue);
                break;
            case 4:
                cout << "Saliendo.\n";
                return;
        }

        cout << "Atributo actualizado correctamente!.\n";
    }






