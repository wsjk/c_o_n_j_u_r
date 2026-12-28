test: test_logic
	./test_logic

test_logic: test_logic.cpp ../src/frameStats.h ../src/playbackSpeed.h
	$(CXX) -std=c++11 -Wall -Wextra -UNDEBUG -o $@ test_logic.cpp

.PHONY: test
