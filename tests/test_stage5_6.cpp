#include <iostream>
#include <cassert>
#include "SpaceGraph.h"
#include "RadarSweep.h"

using namespace std;

void testSpaceGraph() {
    cout << "[TEST] Running SpaceGraph tests...\n";
    SpaceGraph g;
    g.initializeDefaultAirspace();
    assert(g.getSectorCount() == 10);

    // Verify weights in O(1) from matrix
    assert(g.getWeight("Control Tower", "Air Segment") == 3);
    assert(g.getWeight("Control Tower", "Alpha Tree") == 5);
    assert(g.getWeight("Alpha Tree", "Restricted Zone") == 7);
    assert(g.getWeight("Air Segment", "Restricted Zone") == GRAPH_INF);

    // Test corridor removal and synchronization
    assert(g.removeCorridor("Control Tower", "Air Segment"));
    assert(g.getWeight("Control Tower", "Air Segment") == GRAPH_INF);

    // Restore corridor
    assert(g.restoreCorridor("Control Tower", "Air Segment", 3));
    assert(g.getWeight("Control Tower", "Air Segment") == 3);

    cout << "       -> SpaceGraph tests passed!\n";
}

void testRadarSweep() {
    cout << "[TEST] Running RadarSweep (BFS / DFS / Missing Flight) tests...\n";
    SpaceGraph g;
    g.initializeDefaultAirspace();
    RadarSweep radar(&g);

    // BFS test
    int visitedBFS = radar.bfsFrom("Control Tower", false);
    assert(visitedBFS == 10);

    // DFS test
    int visitedDFS = radar.dfsFrom("Control Tower", false);
    assert(visitedDFS == 10);

    // Reachability
    assert(radar.isReachable("Alpha Tree", "Restricted Zone"));
    assert(radar.isReachable("Air Segment", "Runway 04"));

    // Required Demonstration: Runway 27
    assert(!radar.isReachable("Alpha Tree", "Runway 27"));
    radar.runRunway27Demonstration();

    // Missing Flight search
    radar.addMissingFlight("MS880", "EgyptAir", "Alpha Tree", 10, 14);
    assert(radar.getActiveMissingCount() == 1);

    string msg;
    bool found = radar.searchMissingFlight("MS880", 11, msg);
    assert(found);
    assert(radar.getActiveMissingCount() == 0);

    cout << "       -> RadarSweep tests passed!\n";
}

int main() {
    cout << "==========================================\n";
    cout << "      RUNNING STAGE 5 & 6 UNIT TESTS      \n";
    cout << "==========================================\n";
    testSpaceGraph();
    testRadarSweep();
    cout << "==========================================\n";
    cout << "  ALL STAGE 5 & 6 TESTS PASSED (100%)     \n";
    cout << "==========================================\n";
    return 0;
}
