#include <iostream>
#include <cassert>
#include "Flight.h"
#include "EmergencyLanding.h"

using namespace std;

void testNormalQueue() {
    cout << "[TEST] Running Normal Queue tests...\n";
    NormalQueue q(4);
    assert(q.isEmpty());
    assert(q.getCount() == 0);

    Flight* f1 = new Flight("PK101", "B737", "PIA", "KHI", "ISB", 150, 15, "North", "Runway 09", 1, 9);
    Flight* f2 = new Flight("PK102", "A320", "AirBlue", "LHE", "ISB", 140, 14, "East", "Runway 04", 2, 9);
    Flight* f3 = new Flight("PK103", "B777", "PIA", "DXB", "ISB", 250, 20, "West", "Runway 12", 3, 9);

    q.enqueue(f1);
    q.enqueue(f2);
    q.enqueue(f3);
    assert(q.getCount() == 3);
    assert(q.front() == f1);

    // FIFO order test
    assert(q.dequeue() == f1);
    assert(q.front() == f2);
    assert(q.dequeue() == f2);
    assert(q.dequeue() == f3);
    assert(q.isEmpty());
    assert(q.dequeue() == nullptr);

    // Test circular wrap and removal
    q.enqueue(f1);
    q.enqueue(f2);
    q.enqueue(f3);
    assert(q.removeFlight("PK102"));
    assert(q.getCount() == 2);
    assert(q.dequeue() == f1);
    assert(q.dequeue() == f3);
    assert(q.isEmpty());

    delete f1;
    delete f2;
    delete f3;
    cout << "       -> Normal Queue tests passed!\n";
}

void testEmergencyHeap() {
    cout << "[TEST] Running Emergency Min Heap tests...\n";
    EmergencyMinHeap heap(8);
    assert(heap.isEmpty());

    // Priority: 1=War, 2=Hijack, 5=Fuel, 6=Medical, 8=Mechanical, 9=Normal
    Flight* fWar = new Flight("WAR01", "F16", "PAF", "UNK", "ISB", 1, 10, "Alpha", "Runway 12", 5, 1);
    Flight* fHijack = new Flight("HIJ01", "B737", "PIA", "DXB", "ISB", 150, 12, "Syntax", "Runway 12", 3, 2);
    Flight* fFuelEarly = new Flight("FUL01", "A320", "AirBlue", "LHE", "ISB", 140, 4, "Cache", "Runway 04", 1, 5);
    Flight* fFuelLate = new Flight("FUL02", "A320", "AirBlue", "KHI", "ISB", 140, 4, "Air", "Runway 09", 4, 5);
    Flight* fMedical = new Flight("MED01", "B787", "Emirates", "DXB", "ISB", 200, 15, "Cache", "Runway 04", 2, 6);

    // Insert in disordered sequence
    heap.insert(fMedical);
    heap.insert(fFuelLate);
    heap.insert(fHijack);
    heap.insert(fFuelEarly);
    heap.insert(fWar);

    assert(heap.getSize() == 5);

    // Min priority should be fWar (priority 1)
    assert(heap.peekMin() == fWar);
    assert(heap.extractMin() == fWar);

    // Next is fHijack (priority 2)
    assert(heap.extractMin() == fHijack);

    // Equal priority 5: FuelEarly arrived tick 1, FuelLate arrived tick 4 -> FuelEarly first!
    assert(heap.extractMin() == fFuelEarly);
    assert(heap.extractMin() == fFuelLate);

    // Next is Medical (priority 6)
    assert(heap.extractMin() == fMedical);

    assert(heap.isEmpty());

    delete fWar;
    delete fHijack;
    delete fFuelEarly;
    delete fFuelLate;
    delete fMedical;
    cout << "       -> Emergency Min Heap tests passed!\n";
}

void testDispatchRule() {
    cout << "[TEST] Running Dispatch Rule tests...\n";
    EmergencyLanding el;

    Flight* fNormal = new Flight("PK_NORM", "A320", "PIA", "LHE", "ISB", 100, 15, "Air", "Runway 09", 1, 9);
    Flight* fEmerg = new Flight("PK_EMERG", "B777", "PIA", "DXB", "ISB", 200, 10, "Cache", "Runway 04", 2, 2);

    el.enqueueNormal(fNormal);
    el.insertEmergency(fEmerg);

    // Assignment Dispatch Rule:
    // If the normal landing queue is not empty, process its front flight!
    Flight* dispatched1 = el.dispatchNext();
    assert(dispatched1 == fNormal);

    // Normal queue is now empty, next dispatch is the emergency
    Flight* dispatched2 = el.dispatchNext();
    assert(dispatched2 == fEmerg);

    assert(el.dispatchNext() == nullptr);

    delete fNormal;
    delete fEmerg;
    cout << "       -> Dispatch Rule tests passed!\n";
}

int main() {
    cout << "==========================================\n";
    cout << "       RUNNING STAGE 2 UNIT TESTS         \n";
    cout << "==========================================\n";
    testNormalQueue();
    testEmergencyHeap();
    testDispatchRule();
    cout << "==========================================\n";
    cout << "   ALL STAGE 2 UNIT TESTS PASSED (100%)   \n";
    cout << "==========================================\n";
    return 0;
}
