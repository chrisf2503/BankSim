DOCTEST = doctest.o
CXXFLAGS = -g3
LDFLAGS =
CXX = g++
EXE = doctest_test

doctest: $(DOCTEST)
	$(CXX) $(LDFLAGS) -o $(EXE) $(DOCTEST)

doctest.o: ./doctest/doctest.cpp ./doctest/doctest.h
	$(CXX) $(CXXFLAGS) -c ./doctest/doctest.cpp -o doctest.o

clean:
	rm -f $(DOCTEST) $(EXE)

.PHONY: doctest clean