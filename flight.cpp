#include "flight.h"
Flight::Flight() {
    kilometers = 0;
    origin = "";
    destination = "";
    company = "";
    id = "";
    size = "s";
    ecoprice = 0;
    vipprice = 0;
    day = 1;
    month = 1;
    year = 2025;
    vipseats = 0;
    ecoseats = 0;
}

Flight::Flight(int kilometers, const string& origin, const string& destination,
               const string& company, const string& id, const string& size,
               int ecoprice, int vipprice, int day, int month, int year) {

    this->kilometers = kilometers;
    this->origin = origin;
    this->destination = destination;
    this->company = company;
    this->id = id;
    this->size = size;
    this->ecoprice = ecoprice;
    this->vipprice = vipprice;
    this->day = day;
    this->month = month;
    this->year = year;

    if (size == "s") {
        vipseats = 40;
        ecoseats = 10;
    }
    else if (size == "m") {
        vipseats = 120;
        ecoseats = 30;
    }
    else if (size == "l") {
        vipseats = 200;
        ecoseats = 50;
    }
}

void Flight::getAll() const {
    cout << "---Informacion acerca del vuelo " << id << "---" << endl;
    cout << "Kilometros: " << kilometers << endl;
    cout << "Origen: " << origin << endl;
    cout << "Destino: " << destination << endl;
    cout << "Aereolinea: " << company << endl;
    cout << "ID de vuelo: " << id << endl;
    cout << "Numero de asientos: " << vipseats + ecoseats << endl;
    cout << "Precio asiento normal: " << ecoprice << endl;
    cout << "Precio asiento vip: " << vipprice << endl;
    cout << "Fecha: " << day << "/" << month << "/" << year << endl;
}
void Flight::setAll(int Kilometros, string Origen, string Destination, string Company, string Id, string Size,
    int Ecoprice, int VIPPrice, int day, int month, int year) {
    this->kilometers = Kilometros;
    this -> origin = Origen;
    this -> destination = Destination;
    this->company = Company;
    this->id = Id;
    this->size = Size;
    this->ecoprice = Ecoprice;
    this->vipprice = VIPPrice;
    this->day = day;
    this->month = month;
    this->year = year;
    for (char &c : size) {
        c = tolower(c);
    }
    if (size == "s") {
        vipseats = 40;
        ecoseats = 10;
    }
    else if (size == "m") {
        vipseats = 120;
        ecoseats = 30;
    }
    else if (size == "l") {
        vipseats = 200;
        ecoseats = 50;
    }


}

void Flight::getFlightInfo() const {
    cout << "Vuelo con ID #" << this->id << " con origen en " << this->origin
    << " con destino final en "<< this->destination<<endl;
    return;
}
int Flight::getKilometers() const {
    return kilometers;
}
string Flight::getOrigin() const {
    return origin;
}
string Flight::getDestination() const {
    return destination;
}
string Flight::getCompany() const {
    return company;
}
string Flight::getId() const {
    return id;
}
int Flight::getSeats() const {
    return vipseats + ecoseats;
}
int Flight::getVipPrices() const {
    return vipprice;
}
int Flight::getEcoPrices() const {
    return ecoprice;
}

string Flight::getDate() const {
    return std::to_string(day) + "/" +
           std::to_string(month) + "/" +
           std::to_string(year);
}

void Flight::setKilometers(int Kilometros) { kilometers = Kilometros; }
void Flight::setOrigin(string Origen) { origin = Origen; }
void Flight::setDestination(string Destino) { destination = Destino; }
void Flight::setCompany(string Company) { company = Company; }
void Flight::setId(string Id) { id = Id; }


void Flight::addEcoSeats() {
    this->ecoseats += 1;
}

void Flight::addVIPSeats() {
    this->vipseats += 1;
}
void Flight::removeEcoSeats() {
    this->ecoseats -= 1;
}

void Flight::removeVIPSeats() {
    this->vipseats -= 1;
}
void Flight::setPrices(int Ecoprice, int Vipprice) {
    ecoprice = Ecoprice;
    vipprice = Vipprice;
}

void Flight::setDate(int Day, int Month, int Year) {
    day = Day;
    month = Month;
    year = Year;
}

void Flight::getPrices() {
    cout<<"Precio economico: $" << getEcoPrices() <<endl;cout<<"Precio VIP: $"<<getVipPrices()<<endl;
};
