#ifndef AIRPORTNETWORKSYSTEM_H
#define AIRPORTNETWORKSYSTEM_H
#include <iostream>
#include <string>
#include <fstream>
using namespace std;
struct EdgeNode {
    int to;
    int km;
    EdgeNode* next;
};
class Graph {
public:
    static const int MAX_AIRPORTS = 20;
    static const int MAX_ROUTES = 100;
    string names[MAX_AIRPORTS];
    EdgeNode* adj[MAX_AIRPORTS];
    int count;
    bool visited[MAX_AIRPORTS];
    int path[MAX_AIRPORTS];
    int allPaths[MAX_ROUTES][MAX_AIRPORTS];
    int pathLens[MAX_ROUTES];
    int pathKm[MAX_ROUTES];
    int routeCount;
    Graph();
    int FindAirport(string name);
    int AddAirport(string name);
    int GetDistance(int a, int b);
    bool HasRoute(string a, string b);
    void AddEdge(int a, int b, int km);
    bool AddRoute(string a, string b, int km);
    void AddRouteFeature();
    void Display();
    void BFS(int s, int color[], int d[], int parent[], int queue[], int& queueSize);
    void BFSReachable(string start);
    void ReachableFeature();
    int BFSPath(int s, int t, int result[]);
    void FewestStops(string from, string to);
    void FewestStopsFeature();
    void DFSRoutes(int u, int t, int len, int km);
    void AllRoutes(string from, string to);
    void AllRoutesFeature();
    void SaveToFile();
    void LoadFromFile();
};
#endif
