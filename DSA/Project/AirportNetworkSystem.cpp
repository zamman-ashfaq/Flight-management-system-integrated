#include "AirportNetworkSystem.h"
Graph::Graph() {
    count = 0;
    routeCount = 0;
    for (int i = 0; i < MAX_AIRPORTS; i++)
        adj[i] = NULL;
}
int Graph::FindAirport(string name) {
    for (int i = 0; i < count; i++) {
        if (names[i] == name)
            return i;
    }
    return -1;
}
int Graph::AddAirport(string name) {
    if (count == MAX_AIRPORTS)
        return -1;
    names[count] = name;
    adj[count] = NULL;
    count++;
    return count - 1;
}
int Graph::GetDistance(int a, int b) {
    EdgeNode* e = adj[a];
    while (e != NULL) {
        if (e->to == b)
            return e->km;
        e = e->next;
    }
    return 0;
}
bool Graph::HasRoute(string a, string b) {
    int x = FindAirport(a);
    int y = FindAirport(b);
    if (x == -1 || y == -1)
        return false;
    return GetDistance(x, y) > 0;
}
void Graph::AddEdge(int a, int b, int km) {
    EdgeNode* e = new EdgeNode;
    e->to = b;
    e->km = km;
    e->next = NULL;
    if (adj[a] == NULL)
        adj[a] = e;
    else {
        EdgeNode* last = adj[a];
        while (last->next != NULL)
            last = last->next;
        last->next = e;
    }
}
bool Graph::AddRoute(string a, string b, int km) {
    if (a == b) {
        cout << endl << "Route to the same airport is not allowed!";
        return false;
    }
    if (km <= 0) {
        cout << endl << "Distance must be greater than 0!";
        return false;
    }
    int x = FindAirport(a);
    int y = FindAirport(b);
    if (x != -1 && y != -1 && GetDistance(x, y) > 0) {
        cout << endl << "This route already exists!";
        return false;
    }
    if (x == -1)
        x = AddAirport(a);
    if (y == -1)
        y = AddAirport(b);
    if (x == -1 || y == -1) {
        cout << endl << "Airport limit reached!";
        return false;
    }
    AddEdge(x, y, km);
    AddEdge(y, x, km);
    return true;
}
void Graph::AddRouteFeature() {
    string a, b;
    int km;
    cout << endl << "Enter First Airport: ";
    cin >> a;
    cout << "Enter Second Airport: ";
    cin >> b;
    cout << "Enter Distance (km): ";
    cin >> km;
    if (AddRoute(a, b, km))
        cout << endl << "Route added successfully!";
}
void Graph::Display() {
    if (count == 0) {
        cout << endl << "No airports available!";
        return;
    }
    for (int i = 0; i < count; i++) {
        cout << endl << names[i] << " -> ";
        EdgeNode* e = adj[i];
        while (e != NULL) {
            cout << names[e->to] << " (" << e->km << " km)";
            if (e->next != NULL)
                cout << ", ";
            e = e->next;
        }
    }
}
void Graph::BFS(int s, int color[], int d[], int parent[], int queue[], int& queueSize) {
    for (int i = 0; i < count; i++) {
        color[i] = 0;
        d[i] = -1;
        parent[i] = -1;
    }
    color[s] = 1;
    d[s] = 0;
    int head = 0;
    int tail = 0;
    queue[tail] = s;
    tail++;
    while (head < tail) {
        int u = queue[head];
        head++;
        EdgeNode* e = adj[u];
        while (e != NULL) {
            int v = e->to;
            if (color[v] == 0) {
                color[v] = 1;
                d[v] = d[u] + 1;
                parent[v] = u;
                queue[tail] = v;
                tail++;
            }
            e = e->next;
        }
        color[u] = 2;
    }
    queueSize = tail;
}
void Graph::BFSReachable(string start) {
    int s = FindAirport(start);
    if (s == -1) {
        cout << endl << "Airport not found!";
        return;
    }
    int color[MAX_AIRPORTS], d[MAX_AIRPORTS], parent[MAX_AIRPORTS], queue[MAX_AIRPORTS];
    int queueSize;
    BFS(s, color, d, parent, queue, queueSize);
    if (queueSize == 1) {
        cout << endl << "No airports reachable from " << names[s];
        return;
    }
    cout << endl << "Airports reachable from " << names[s] << ":";
    for (int i = 1; i < queueSize; i++)
        cout << endl << names[queue[i]];
    cout << endl << "Total: " << queueSize - 1;
}
void Graph::ReachableFeature() {
    string start;
    cout << endl << "Enter Start Airport: ";
    cin >> start;
    BFSReachable(start);
}
int Graph::BFSPath(int s, int t, int result[]) {
    int color[MAX_AIRPORTS], d[MAX_AIRPORTS], parent[MAX_AIRPORTS], queue[MAX_AIRPORTS];
    int queueSize;
    BFS(s, color, d, parent, queue, queueSize);
    if (d[t] == -1)
        return 0;
    int len = d[t] + 1;
    int v = t;
    for (int i = len - 1; i >= 0; i--) {
        result[i] = v;
        v = parent[v];
    }
    return len;
}
void Graph::FewestStops(string from, string to) {
    int s = FindAirport(from);
    int t = FindAirport(to);
    if (s == -1 || t == -1) {
        cout << endl << "Airport not found!";
        return;
    }
    if (s == t) {
        cout << endl << "Source and destination are the same!";
        return;
    }
    int result[MAX_AIRPORTS];
    int len = BFSPath(s, t, result);
    if (len == 0) {
        cout << endl << "No route between " << names[s] << " and " << names[t];
        return;
    }
    int km = 0;
    cout << endl << "Fewest-stops route: ";
    for (int i = 0; i < len; i++) {
        cout << names[result[i]];
        if (i < len - 1) {
            cout << " -> ";
            km = km + GetDistance(result[i], result[i + 1]);
        }
    }
    cout << endl << "Legs: " << len - 1;
    cout << endl << "Distance: " << km << " km";
}
void Graph::FewestStopsFeature() {
    string from, to;
    cout << endl << "Enter Source Airport: ";
    cin >> from;
    cout << "Enter Destination Airport: ";
    cin >> to;
    FewestStops(from, to);
}
void Graph::DFSRoutes(int u, int t, int len, int km) {
    visited[u] = true;
    path[len] = u;
    len++;
    if (u == t) {
        if (routeCount < MAX_ROUTES) {
            for (int i = 0; i < len; i++)
                allPaths[routeCount][i] = path[i];
            pathLens[routeCount] = len;
            pathKm[routeCount] = km;
            routeCount++;
        }
    }
    else {
        EdgeNode* e = adj[u];
        while (e != NULL) {
            if (!visited[e->to])
                DFSRoutes(e->to, t, len, km + e->km);
            e = e->next;
        }
    }
    visited[u] = false;
}
void Graph::AllRoutes(string from, string to) {
    int s = FindAirport(from);
    int t = FindAirport(to);
    if (s == -1 || t == -1) {
        cout << endl << "Airport not found!";
        return;
    }
    if (s == t) {
        cout << endl << "Source and destination are the same!";
        return;
    }
    for (int i = 0; i < count; i++)
        visited[i] = false;
    routeCount = 0;
    DFSRoutes(s, t, 0, 0);
    if (routeCount == 0) {
        cout << endl << "No route between " << names[s] << " and " << names[t];
        return;
    }
    int shortest = pathKm[0];
    for (int i = 1; i < routeCount; i++) {
        if (pathKm[i] < shortest)
            shortest = pathKm[i];
    }
    cout << endl << "All possible routes from " << names[s] << " to " << names[t] << ":";
    for (int i = 0; i < routeCount; i++) {
        cout << endl << i + 1 << ". ";
        for (int j = 0; j < pathLens[i]; j++) {
            cout << names[allPaths[i][j]];
            if (j < pathLens[i] - 1)
                cout << " -> ";
        }
        cout << " | Legs: " << pathLens[i] - 1 << " | " << pathKm[i] << " km";
        if (pathKm[i] == shortest)
            cout << "  <-- Shortest";
    }
    cout << endl << "Total routes: " << routeCount;
}
void Graph::AllRoutesFeature() {
    string from, to;
    cout << endl << "Enter Source Airport: ";
    cin >> from;
    cout << "Enter Destination Airport: ";
    cin >> to;
    AllRoutes(from, to);
}
void Graph::SaveToFile() {
    ofstream file("routes.txt");
    if (!file) {
        cout << endl << "File could not be opened!";
        return;
    }
    for (int i = 0; i < count; i++) {
        EdgeNode* e = adj[i];
        while (e != NULL) {
            if (e->to > i)
                file << names[i] << "," << names[e->to] << "," << e->km << endl;
            e = e->next;
        }
    }
    file.close();
    cout << endl << "Routes saved successfully!";
}
void Graph::LoadFromFile() {
    ifstream file("routes.txt");
    if (!file) {
        cout << endl << "File not found!";
        return;
    }
    string a, b, kmText;
    while (getline(file, a, ',')) {
        if (!getline(file, b, ','))
            break;
        if (!getline(file, kmText))
            break;
        AddRoute(a, b, stoi(kmText));
    }
    file.close();
    cout << endl << "Routes loaded successfully!";
}
