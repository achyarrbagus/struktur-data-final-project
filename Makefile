CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SRC = main.cpp rumahsakit.cpp queue.cpp graph.cpp riwayat.cpp
HDR = rumahsakit.h queue.h graph.h riwayat.h

patient_queue: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o patient_queue

test: patient_queue
	python3 tests/test_cli.py

clean:
	rm -f patient_queue
.PHONY: test clean
