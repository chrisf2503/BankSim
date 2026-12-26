CXX = g++
CXXFLAGS = -std=c++20 -g3

all: doctest objtest

doctest: doctest_test

objtest: objtest_test

doctest_test: doctest.o
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

objtest_test: objtest.o customer.o
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

doctest.o: doctest/doctest.cpp doctest/doctest.h src/functions.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

objtest.o: doctest/obj_test.cpp doctest/doctest.h include/Customer.h src/functions.cpp
	$(CXX) $(CPPFLAGS) -Iinclude -Isrc $(CXXFLAGS) -c $< -o $@

customer.o: src/Customer.cpp include/Customer.h
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) doctest.o objtest.o customer.o doctest_test objtest_test

.PHONY: all doctest objtest clean
