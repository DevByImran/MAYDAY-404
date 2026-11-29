#include <iostream>
#include <cassert>
#include "GameEngine.h"

using namespace std;

void testEngineInitializationAndSpawning() {
    cout << "[TEST] Running GameEngine Initialization & Spawning test...\n";
    GameEngine engine;
    engine.startNewGame("CRO_TEST");
    assert(engine.getCurrentTick() == 1);
    assert(engine.getCredibility() == 100);
    assert(engine.isRunning());

    // Advance 5 ticks
    for (int t = 1; t <= 5; ++t) {
        engine.advanceOneTick();
    }
    assert(engine.getCurrentTick() == 6);
    cout << "       -> Initialization and Spawning passed!\n";
}

void testEngineActions() {
    cout << "[TEST] Running GameEngine Actions & Intercepts test...\n";
    GameEngine engine;
    engine.startNewGame("CRO_ACTION");

    // Action 1: Clear flight PK101 for runway
    bool cleared = engine.executeAction(1, "PK101");
    assert(cleared);

    // Action 2: Intercept Hijack on PK303
    bool intercepted = engine.executeAction(4, "PK303");
    assert(intercepted);
    assert(engine.getEmergenciesResolved() >= 1);

    // Turn should have automatically advanced to tick 2 after 2 actions!
    assert(engine.getCurrentTick() == 2);

    // Action 3: Reroute flight PK202 to Runway 12
    bool rerouted = engine.executeAction(2, "PK202", "Runway 12");
    assert(rerouted);

    // Action 4: Undo last action
    bool undone = engine.executeAction(7);
    assert(undone);

    cout << "       -> GameEngine Actions passed!\n";
}

void testSimulationThroughWin() {
    cout << "[TEST] Running GameEngine 30-Tick Survival Simulation...\n";
    GameEngine engine;
    engine.startNewGame("CRO_WINNER");

    // Play/Simulate through 30 ticks
    while (engine.isRunning() && engine.getCurrentTick() < 30) {
        int t = engine.getCurrentTick();

        if (t == 1) {
            engine.executeAction(4, "PK303"); // Intercept hijack
            engine.executeAction(1, "PK101"); // Clear PK101
        } else if (t == 2) {
            engine.executeAction(1, "AF707"); // Clear mechanical AF707
            engine.executeAction(1, "PK202"); // Clear PK202
        } else if (t == 3) {
            engine.executeAction(1, "QR505"); // Clear medical QR505
            engine.executeAction(1, "EK404"); // Clear EK404
        } else if (t == 4) {
            engine.executeAction(1, "BA606");
            engine.executeAction(1, "PK303");
        } else if (t == 5) {
            engine.executeAction(1, "LH808");
            engine.executeAction(1, "TG910");
        } else if (t == 6) {
            engine.executeAction(2, "SV720", "Runway 12"); // Reroute weather SV720
        } else if (t == 7) {
            engine.executeAction(5); // Counter cyber alert
        } else if (t == 8) {
            engine.executeAction(1, "SV720"); // Clear SV720 to land
        } else if (t == 9) {
            engine.executeAction(1, "TK714"); // Clear TK714 to land
        } else if (t == 11) {
            engine.executeAction(6, "MS880"); // Search missing MS880
        } else if (t == 13) {
            engine.executeAction(1, "GF512");
        } else if (t == 14) {
            engine.executeAction(2, "GF512", "Runway 12");
        } else if (t == 17) {
            engine.executeAction(1, "WY341");
        } else if (t == 19) {
            engine.executeAction(4, "WAR"); // Scramble against war threat
        } else if (t == 21) {
            engine.executeAction(1, "KU205");
        } else if (t == 25) {
            engine.executeAction(1, "EY231");
        }

        // If turn has not advanced to next tick (e.g. fewer than 2 actions consumed), advance tick
        if (engine.isRunning() && engine.getCurrentTick() == t) {
            engine.advanceOneTick();
        }
    }

    if (!engine.isVictory()) {
        cout << "[DEBUG] Test failed! Tick: " << engine.getCurrentTick()
             << ", Reason: " << engine.getTerminationReason()
             << ", Credibility: " << engine.getCredibility() << "\n";
    }
    assert(engine.getCurrentTick() >= 30);
    assert(engine.isVictory());
    cout << "       -> 30-Tick Survival passed with VICTORY!\n";
}

int main() {
    cout << "==========================================\n";
    cout << "     RUNNING INTEGRATION UNIT TESTS       \n";
    cout << "==========================================\n";
    testEngineInitializationAndSpawning();
    testEngineActions();
    testSimulationThroughWin();
    cout << "==========================================\n";
    cout << "  ALL INTEGRATION TESTS PASSED (100%)     \n";
    cout << "==========================================\n";
    return 0;
}
