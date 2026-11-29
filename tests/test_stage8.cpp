#include <iostream>
#include <cassert>
#include "LeaderBoard.h"

using namespace std;

void testFilePersistence() {
    cout << "[TEST] Running LeaderBoard and File Loaders tests...\n";

    // 1. Load Rules
    GameRules rules;
    bool rulesLoaded = LeaderBoard::loadRules("data/rules.txt", rules);
    assert(rulesLoaded);
    assert(rules.startingCredibility == 100);
    assert(rules.maxTicks == 30);
    assert(rules.actionsPerTurn == 2);

    // 2. Load Airspace
    SpaceGraph g;
    int sectors = LeaderBoard::loadAirspace("data/airspace.txt", g);
    assert(sectors >= 10);
    assert(g.getSectorIndex("Control Tower") != -1);
    assert(g.getWeight("Control Tower", "Air Segment") == 3);

    // 3. Load Registration & Flights
    Registration reg;
    HashTable ht(101);
    BSTflight bst;
    AVLflight avl;
    EmergencyLanding el;

    int flights = LeaderBoard::loadFlights("data/flights.txt", reg, ht, bst, avl, el);
    assert(flights >= 8);
    assert(reg.getFlightCount() == flights);
    assert(ht.getOccupiedCount() == flights);
    assert(bst.getNodeCount() == flights);
    assert(avl.getNodeCount() == flights);
    assert(ht.find("PK101") != nullptr);
    assert(ht.find("PK303") != nullptr);

    // 4. Load Crew
    int crewCount = LeaderBoard::loadCrew("data/crew.txt", reg);
    assert(crewCount >= 20);
    assert(reg.getCrewCount() == crewCount);

    // 5. Load Scenario
    ScenarioEvent events[MAX_SCENARIO_EVENTS];
    int eventCount = LeaderBoard::loadScenario("data/scenario.txt", events, MAX_SCENARIO_EVENTS);
    assert(eventCount >= 10);

    // 6. Test Leaderboard Append
    LeaderboardRecord rec;
    rec.dateTime = "2026-11-14 10:00:00";
    rec.croName = "TEST_OFFICER";
    rec.finalTick = 30;
    rec.credibility = 100;
    rec.flightsLanded = 12;
    rec.emergenciesResolved = 4;
    rec.outcome = "VICTORY";
    rec.reason = "Unit test simulation complete";

    assert(LeaderBoard::appendLeaderboard("data/leaderboard.txt", rec));

    cout << "       -> LeaderBoard and File Loaders tests passed!\n";
}

int main() {
    cout << "==========================================\n";
    cout << "       RUNNING STAGE 8 UNIT TESTS         \n";
    cout << "==========================================\n";
    testFilePersistence();
    cout << "==========================================\n";
    cout << "   ALL STAGE 8 UNIT TESTS PASSED (100%)   \n";
    cout << "==========================================\n";
    return 0;
}
