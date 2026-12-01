#ifndef FLIGHTMANAGEMENTSYSTEM_H
#define FLIGHTMANAGEMENTSYSTEM_H
#include <iostream>
#include <string>
#include <fstream>
#include "Flight.h"
using namespace std;
struct node {
    Flight data;
    node* left;
    node* right;
};
string ToLower(string text);
string CalculateETA(string departure, string duration);
class BST {
public:
    node* root;
    int total;
    BST();
    Flight* Insert(Flight item);
    node* Search(node* temp, int key);
    Flight* Find(int id);
    void SearchFlight();
    void Inorder(node* temp);
    void Display();
    void RangeSearch(node* temp, int low, int high, int& count);
    void RangeFeature();
    void CountDestination(node* temp, string names[], int counts[], int& n);
    void DestinationFeature();
    void ShowETA(node* temp);
    void SearchAirline(node* temp, string name, int& count);
    void AirlineFeature();
    void WriteToFile(node* temp, ofstream& file);
    void SaveToFile();
    void LoadFromFile();
};
#endif
