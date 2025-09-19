###
### Makefile for CalcYouLater Project
###
### Author:  Hayes Stewart hstewa04

CXX      = clang++
CXXFLAGS = -g3 -Wall -Wextra -Wpedantic -Wshadow
LDFLAGS  = -g3 


CalcYouLater: main.o parser.o RPNCalc.o DatumStack.o Datum.o
	$(CXX) $(LDFLAGS) -o $@ $^

Datum+vector_example.o: Datum+vector_example.cpp Datum.h

Datum+vector_example: Datum+vector_example.o Datum.o
	${CXX} ${LDFLAGS} -o $@ $^

DatumStack.o: DatumStack.cpp DatumStack.h Datum.h
	$(CXX) $(CXXFLAGS) -c DatumStack.cpp

DStackTester: DatumStack.o 
	$(CXX) $(CXXFLAGS) -o $@ $^

parser.o: parser.cpp parser.h DatumStack.h Datum.h
	$(CXX) $(CXXFLAGS) -c parser.cpp

RPNCalc.o: RPNCalc.cpp RPNCalc.h parser.h DatumStack.h Datum.h
	$(CXX) $(CXXFLAGS) -c RPNCalc.cpp

main.o: main.cpp RPNCalc.h parser.h DatumStack.h Datum.h
	$(CXX) $(CXXFLAGS) -c main.cpp


unit_test: unit_test_driver.o parser.o DatumStack.o Datum.o
	$(CXX) $(CXXFLAGS) $^


clean:
	@find . -type f \( \
	-name '*.o' ! -name 'Datum.o' \
	\) -exec rm -f {} \;
	@rm -f *~ a.out


%.cylc:  %.cyl
	./cylc $^
