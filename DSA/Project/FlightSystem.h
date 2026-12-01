#ifndef FLIGHTSYSTEM_H
#define FLIGHTSYSTEM_H
#include <iostream>
#include <string>
#include "FlightManagementSystem.h"
#include "RunwayCommandSystem.h"
#include "AirportNetworkSystem.h"
using namespace std;
class FlightSystem {
public:
    BST tree;
    RunwayCommand runway;
    Graph network;
    FlightSystem();
    void RebuildQueue(node* temp);
    void AddFlight();
    void CancelFlight();
    void ShowRoute(string from, string to);
    void FewestStopsFeature();
    void SaveAll();
    void Run();
};
#endif
