#ifndef EMERGENCY_LANDING_H
#define EMERGENCY_LANDING_H

#include <string>
#include <iostream>
#include "Flight.h"

using namespace std;

// Custom Queue for Normal Arrivals (Circular Array based, no vectors)
class NormalQueue {
private:
    Flight** queueArray;
    int capacity;
    int frontIdx;
    int rearIdx;
    int count;

    void resize();

public:
    explicit NormalQueue(int initialCap = 32);
    ~NormalQueue();

    NormalQueue(const NormalQueue&) = delete;
    NormalQueue& operator=(const NormalQueue&) = delete;

    void enqueue(Flight* f);
    Flight* dequeue();
    Flight* front() const;
    bool isEmpty() const { return count == 0; }
    int getCount() const { return count; }
    void display() const;
    bool removeFlight(const string& callsign);
    void clear();
};

// Custom Min Heap for Emergency Arrivals (Array based, no vectors)
class EmergencyMinHeap {
private:
    Flight** heapArray;
    int capacity;
    int size;

    void resize();
    void heapifyUp(int index);
    void heapifyDown(int index);
    bool isHigherPriority(Flight* a, Flight* b) const;

public:
    explicit EmergencyMinHeap(int initialCap = 32);
    ~EmergencyMinHeap();

    EmergencyMinHeap(const EmergencyMinHeap&) = delete;
    EmergencyMinHeap& operator=(const EmergencyMinHeap&) = delete;

    void insert(Flight* f);
    Flight* extractMin();
    Flight* peekMin() const;
    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    void display() const;
    bool removeFlight(const string& callsign);
    void clear();
};

// Module 2 Orchestrator
class EmergencyLanding {
private:
    NormalQueue normalQueue;
    EmergencyMinHeap emergencyHeap;

public:
    EmergencyLanding();
    ~EmergencyLanding();

    // Normal queue operations
    void enqueueNormal(Flight* f);
    Flight* dequeueNormal();
    Flight* frontNormal() const;
    bool isEmptyNormal() const;
    void displayNormalQueue() const;

    // Emergency heap operations
    void insertEmergency(Flight* f);
    Flight* extractMin();
    Flight* peekMin() const;
    bool isEmptyHeap() const;
    void displayHeap() const;

    // Combined dispatch rule
    Flight* dispatchNext();

    // Removal across both queues when a flight is landed/cancelled
    void removeFlightFromAll(const string& callsign);

    void clear() { normalQueue.clear(); emergencyHeap.clear(); }

    int getNormalCount() const { return normalQueue.getCount(); }
    int getEmergencyCount() const { return emergencyHeap.getSize(); }
    void displayAllQueues() const;
};

#endif // EMERGENCY_LANDING_H
