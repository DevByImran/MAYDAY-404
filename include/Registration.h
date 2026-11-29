#ifndef REGISTRATION_H
#define REGISTRATION_H

#include <string>
#include <iostream>
#include "Flight.h"
#include "Crew.h"

using namespace std;

struct FlightNode {
    Flight* flight;
    FlightNode* next;

    FlightNode(Flight* f) : flight(f), next(nullptr) {}
};

class Registration {
private:
    FlightNode* head;
    FlightNode* tail;
    int flightCount;

    // Crew storage using dynamic array (no vectors)
    Crew* crewList;
    int crewCapacity;
    int crewCount;

    void resizeCrewArray();

public:
    Registration();
    ~Registration();

    // Prevent copying
    Registration(const Registration&) = delete;
    Registration& operator=(const Registration&) = delete;

    // Singly Linked List operations
    void addFlight(Flight* flight);
    bool removeFlight(const string& callsign);
    Flight* findFlight(const string& callsign) const;
    void updateAllFlights();
    void displayAllFlights() const;
    void destroyList();

    int getFlightCount() const { return flightCount; }
    FlightNode* getHead() const { return head; }

    // Crew management
    bool addCrew(const Crew& crew);
    void clearCrew() { crewCount = 0; }
    void displayAllCrew() const;
    void displayCrewForFlight(const string& callsign) const;
    int getCrewCount() const { return crewCount; }
};

#endif // REGISTRATION_H
