CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -DSEPARATE_COMPILATION

SRCS = src/Registration.cpp \
       src/HashTable.cpp \
       src/EmergencyLanding.cpp \
       src/CommandHistory.cpp \
       src/BSTflight.cpp \
       src/AVLflight.cpp \
       src/SpaceGraph.cpp \
       src/RadarSweep.cpp \
       src/RouteFinder.cpp \
       src/RadarMST.cpp \
       src/LeaderBoard.cpp \
       src/GameEngine.cpp

OBJS = $(SRCS:.cpp=.o)

TEST_EXECS = tests_stage1 tests_stage2 tests_stage3 tests_stage4 tests_stage5_6 tests_stage7 tests_stage8 tests_integration

all: atc_sim main

atc_sim: $(OBJS) main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

main: $(OBJS) main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

tests: $(TEST_EXECS)

tests_stage1: src/Registration.o src/HashTable.o tests/test_stage1.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_stage2: src/EmergencyLanding.o tests/test_stage2.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_stage3: src/CommandHistory.o tests/test_stage3.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_stage4: src/BSTflight.o src/AVLflight.o tests/test_stage4.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_stage5_6: src/SpaceGraph.o src/RadarSweep.o tests/test_stage5_6.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_stage7: src/SpaceGraph.o src/RouteFinder.o src/RadarMST.o tests/test_stage7.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_stage8: $(OBJS) tests/test_stage8.o
	$(CXX) $(CXXFLAGS) -o $@ $^

tests_integration: $(OBJS) tests/test_integration.o
	$(CXX) $(CXXFLAGS) -o $@ $^

run_tests: tests
	@echo "=========================================="
	@echo "        RUNNING COMPLETE TEST SUITE       "
	@echo "=========================================="
	./tests_stage1
	./tests_stage2
	./tests_stage3
	./tests_stage4
	./tests_stage5_6
	./tests_stage7
	./tests_stage8
	./tests_integration
	@echo "=========================================="
	@echo "   ALL AUTOMATED UNIT TESTS PASSED (100%) "
	@echo "=========================================="

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o tests/*.o main.o $(TEST_EXECS) atc_sim main
