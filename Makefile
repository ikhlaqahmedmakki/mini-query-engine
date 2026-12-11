CXX = g++
CXXFLAGS = -std=c++17 -O3

all: bin/query_engine bin/test_engine

bin/query_engine: src/engine.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/engine.cpp -o bin/query_engine

bin/test_engine: tests/test_engine.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) tests/test_engine.cpp -lgtest -lgtest_main -lpthread -o bin/test_engine

test: bin/test_engine
	./bin/test_engine

clean:
	rm -rf bin
