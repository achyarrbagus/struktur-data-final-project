CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
patient_queue: main.cpp queue.cpp graph.cpp queue.h graph.h
	$(CXX) $(CXXFLAGS) main.cpp queue.cpp graph.cpp -o patient_queue

test: patient_queue
	python3 tests/test_cli.py

clean:
	rm -f patient_queue
.PHONY: test clean
