#ifndef RUNWAYCOMMANDSYSTEM_H
#define RUNWAYCOMMANDSYSTEM_H
#include <iostream>
#include <string>
#include <iomanip>
#include "Flight.h"
using namespace std;
class RunwayCommand {
public:
    static const int MAX_FLIGHTS = 100;
    Flight* heap[MAX_FLIGHTS];
    int heapSize;
    RunwayCommand();
    int getBaseScore(string status);
    int calculatePriority(Flight* f);
    bool higherPriority(Flight* a, Flight* b);
    int findFlight(int flightID);
    void heapIncreaseKey(int index, int newPriority);
    void maxHeapify(Flight* arr[], int size, int index);
    bool isFull();
    bool insertFlight(Flight* f);
    bool removeFlight(int flightID);
    void clearFlightForTakeoff();
    void declareEmergency();
    void reportFlightDelay();
    void displayDepartureBoard();
};
#endif
