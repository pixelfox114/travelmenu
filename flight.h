#ifndef FLIGHT_H
#define FLIGHT_H

#include <iostream>
using std::string;
using std::cout;
using std::cin;
using std::endl;

class Flight {
private:
    std::string origin, destination, company, id, size;
    int kilometers, vipseats, ecoseats, vipprice, ecoprice, month, day, year;

public:
    Flight();
    Flight(int kilometers, const std::string& origin, const std::string& destination,
           const std::string& company, const std::string& id, const std::string& size,
           int ecoprice, int vipprice, int day, int month, int year);

    void getAll() const;
    int getKilometers() const;
    std::string getOrigin() const;
    std::string getDestination() const;
    std::string getCompany() const;
    std::string getId() const;
    int getSeats() const;
    int getVipPrices() const;
    int getEcoPrices() const;
    std::string getDate() const;
    void getFlightInfo() const;
    void setAll(int Kilometros, string Origen, string Destination, string Company,
        string Id, string Size, int Ecoprice, int VIPPrice, int day, int month, int year );
    void setKilometers(int Kilometros);
    void setOrigin(std::string Origen);
    void setDestination(std::string Destino);
    void setCompany(std::string Company);
    void setId(std::string Id);
    void addVIPSeats();
    void addEcoSeats();
    void removeVIPSeats();
    void removeEcoSeats();
    void setPrices(int Ecoprice, int Vipprice);
    void setDate(int Day, int Month, int Year);
    void getPrices();
};

#endif
