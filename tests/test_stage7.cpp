#include <iostream>
#include <cassert>
#include "SpaceGraph.h"
#include "RouteFinder.h"
#include "RadarMST.h"

using namespace std;

void testRouteFinder() {
    cout << "[TEST] Running RouteFinder (Dijkstra) tests...\n";
    SpaceGraph g;
    g.initializeDefaultAirspace();
    RouteFinder rf(&g);

    // 1. Alpha Tree to Runway 12
    RouteResult r1 = rf.findFastestRoute("Alpha Tree", "Runway 12");
    assert(r1.reachable);
    assert(r1.pathLength >= 2);
    assert(r1.path[0] == "Alpha Tree");
    assert(r1.path[r1.pathLength - 1] == "Runway 12");
    // Path: Alpha Tree -> Control Tower (5) -> Syntax Sector (3) -> Runway 12 (3) = 11
    // Or Alpha Tree -> Syntax Sector (6) -> Runway 12 (3) = 9!
    assert(r1.totalCost == 9);

    // 2. Restricted Zone to Runway 12
    // Restricted Zone -> Alpha Tree (7) -> Syntax Sector (6) -> Runway 12 (3) = 16
    RouteResult r2 = rf.findFastestRoute("Restricted Zone", "Runway 12");
    assert(r2.reachable);
    assert(r2.totalCost == 16);
    assert(r2.path[0] == "Restricted Zone");
    assert(r2.path[1] == "Alpha Tree");

    // 3. Dynamic reroute when Syntax Sector <-> Runway 12 is disabled
    g.removeCorridor("Syntax Sector", "Runway 12");
    RouteResult r3 = rf.findFastestRoute("Alpha Tree", "Runway 12");
    // Now Runway 12 is disconnected because Syntax Sector is its only entrance!
    assert(!r3.reachable);

    g.restoreCorridor("Syntax Sector", "Runway 12", 3);
    RouteResult r4 = rf.findFastestRoute("Alpha Tree", "Runway 12");
    assert(r4.reachable);

    cout << "       -> RouteFinder tests passed!\n";
}

void testRadarMST() {
    cout << "[TEST] Running RadarMST (Kruskal with Union-Find) tests...\n";
    SpaceGraph g;
    g.initializeDefaultAirspace();
    RadarMST mst(&g);

    bool connected = mst.computeMST();
    assert(connected);
    // 10 sectors -> 9 MST corridors
    assert(mst.getMSTEdgeCount() == 9);
    assert(mst.getTotalMSTCost() > 0);

    // Connectivity verification
    assert(mst.verifyConnectivity());

    cout << "       -> RadarMST tests passed!\n";
}

int main() {
    cout << "==========================================\n";
    cout << "       RUNNING STAGE 7 UNIT TESTS         \n";
    cout << "==========================================\n";
    testRouteFinder();
    testRadarMST();

    cout << "\n[TEST] Running RouteFinder demonstrations:\n";
    SpaceGraph g;
    g.initializeDefaultAirspace();
    RouteFinder rf(&g);
    rf.runDemonstrations(g);

    cout << "[TEST] Displaying MST:\n";
    RadarMST mst(&g);
    mst.computeMST();
    mst.displayMST();

    cout << "==========================================\n";
    cout << "   ALL STAGE 7 UNIT TESTS PASSED (100%)   \n";
    cout << "==========================================\n";
    return 0;
}
