#include <chrono>
#include "FlightSystem.h"
FlightSystem::FlightSystem() {
    network.LoadFromFile();
    tree.LoadFromFile();
    RebuildQueue(tree.root);
    cout << endl << "Airports: " << network.count;
    cout << endl << "Flights: " << tree.total;
    cout << endl << "Waiting flights: " << runway.heapSize;
}
void FlightSystem::RebuildQueue(node* temp) {
    if (temp == NULL)
        return;
    RebuildQueue(temp->left);
    if (temp->data.IsWaiting()) {
        temp->data.priorityScore = runway.calculatePriority(&temp->data);
        runway.insertFlight(&temp->data);
    }
    RebuildQueue(temp->right);
}
void FlightSystem::AddFlight() {
    Flight f;
    cout << endl << "Enter Flight ID: ";
    cin >> f.id;
    if (tree.Find(f.id) != NULL) {
        cout << endl << "Flight ID already exists!";
        return;
    }
    cout << "Enter Source: ";
    cin >> f.source;
    cout << "Enter Destination: ";
    cin >> f.destination;
    if (!network.HasRoute(f.source, f.destination)) {
        cout << endl << "Flight rejected! No direct route between "
            << f.source << " and " << f.destination << ".";
        cout << endl << "Connecting route instead:";
        ShowRoute(f.source, f.destination);
        return;
    }
    if (runway.isFull()) {
        cout << endl << "Flight queue is full!";
        return;
    }
    cout << "Enter Airline: ";
    cin >> f.airline;
    cout << "Enter Departure Time (HH:MM): ";
    cin >> f.departureTime;
    cout << "Enter Arrival Time (HH:MM): ";
    cin >> f.arrivalTime;
    cout << "Enter Duration (hours): ";
    cin >> f.duration;
    cout << "Enter Ticket Price: ";
    cin >> f.ticketPrice;
    cout << "Enter Status (Scheduled/Delayed): ";
    cin >> f.status;
    if (f.status != "Scheduled" && f.status != "Delayed") {
        cout << endl << "Invalid status!";
        return;
    }
    if (f.status == "Delayed") {
        cout << "Enter Delay Minutes (1-99): ";
        cin >> f.delayMinutes;
        if (f.delayMinutes < 1 || f.delayMinutes > 99) {
            cout << endl << "Invalid delay minutes!";
            return;
        }
    }
    else {
        f.delayMinutes = 0;
    }
    f.priorityScore = runway.calculatePriority(&f);
    Flight* saved = tree.Insert(f);
    runway.insertFlight(saved);
    cout << endl << "Flight added successfully!";
    cout << endl << "Priority Score: " << f.priorityScore;
}
void FlightSystem::CancelFlight() {
    int id;
    cout << endl << "Enter Flight ID to cancel: ";
    cin >> id;
    Flight* f = tree.Find(id);
    if (f == NULL) {
        cout << endl << "Flight not found!";
        return;
    }
    if (f->status == "Cancelled") {
        cout << endl << "Flight is already cancelled!";
        return;
    }
    if (!f->IsWaiting()) {
        cout << endl << "Flight has already " << f->status << " and cannot be cancelled!";
        return;
    }
    runway.removeFlight(id);
    f->status = "Cancelled";
    f->delayMinutes = 0;
    f->priorityScore = 0;
    cout << endl << "Flight cancelled successfully!";
}
void FlightSystem::ShowRoute(string from, string to) {
    network.FewestStops(from, to);
    int s = network.FindAirport(from);
    int t = network.FindAirport(to);
    if (s == -1 || t == -1 || s == t)
        return;
    int result[Graph::MAX_AIRPORTS];
    int len = network.BFSPath(s, t, result);
    if (len == 0)
        return;
    cout << endl << "Waiting flights on each leg:";
    for (int i = 0; i < len - 1; i++) {
        string a = network.names[result[i]];
        string b = network.names[result[i + 1]];
        cout << endl << a << " -> " << b << ": ";
        int found = 0;
        for (int j = 0; j < runway.heapSize; j++) {
            if (runway.heap[j]->source == a && runway.heap[j]->destination == b) {
                if (found > 0)
                    cout << ", ";
                cout << runway.heap[j]->id;
                found++;
            }
        }
        if (found == 0)
            cout << "none";
    }
}
void FlightSystem::FewestStopsFeature() {
    string from, to;
    cout << endl << "Enter Source Airport: ";
    cin >> from;
    cout << "Enter Destination Airport: ";
    cin >> to;
    ShowRoute(from, to);
}
void FlightSystem::SaveAll() {
    tree.SaveToFile();
    network.SaveToFile();
}
void FlightSystem::Run() {
    int choice;
    do {
        cout << endl << endl << "========== FLIGHT MANAGEMENT SYSTEM ==========";
        cout << endl << "FLIGHT RECORDS (BST)";
        cout << endl << "1. Add Flight";
        cout << endl << "2. Search Flight";
        cout << endl << "3. Cancel Flight";
        cout << endl << "4. Display All Flights";
        cout << endl << "5. Flights in ID Range";
        cout << endl << "6. Count per Destination";
        cout << endl << "RUNWAY (PRIORITY QUEUE)";
        cout << endl << "7. Departure Board";
        cout << endl << "8. Clear Next for Takeoff";
        cout << endl << "9. Declare Emergency";
        cout << endl << "10. Report Delay";
        cout << endl << "AIRPORT NETWORK (GRAPH)";
        cout << endl << "11. Add Route";
        cout << endl << "12. Display Network";
        cout << endl << "13. Reachable Airports (BFS)";
        cout << endl << "14. Fewest-Stops Route (BFS)";
        cout << endl << "15. All Possible Routes (DFS)";
        cout << endl << "0. Save and Exit";
        cout << endl << "==============================================";
        cout << endl << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }
        if (choice == 1)
            AddFlight();
        else if (choice == 2)
            tree.SearchFlight();
        else if (choice == 3)
            CancelFlight();
        else if (choice == 4)
            tree.Display();
        else if (choice == 5)
            tree.RangeFeature();
        else if (choice == 6)
            tree.DestinationFeature();
        else if (choice == 7)
            runway.displayDepartureBoard();
        else if (choice == 8) {
            auto start = chrono::steady_clock::now();
            runway.clearFlightForTakeoff();
            auto end = chrono::steady_clock::now();
            auto timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            cout << endl << "Max-Heap Takeoff Time: " << timeTaken << " microseconds";
        }
        else if (choice == 9)
            runway.declareEmergency();
        else if (choice == 10)
            runway.reportFlightDelay();
        else if (choice == 11)
            network.AddRouteFeature();
        else if (choice == 12)
            network.Display();
        else if (choice == 13) {
            auto start = chrono::steady_clock::now();
            network.ReachableFeature();
            auto end = chrono::steady_clock::now();
            auto timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            cout << endl << "BFS Reachable Airports Time: " << timeTaken << " microseconds";
        }
        else if (choice == 14)
            FewestStopsFeature();
        else if (choice == 15) {
            auto start = chrono::steady_clock::now();
            network.AllRoutesFeature();
            auto end = chrono::steady_clock::now();
            auto timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            cout << endl << "DFS All Possible Routes Time: " << timeTaken << " microseconds";
        }
        else if (choice == 0) {
            SaveAll();
            cout << endl << "Exiting Program...";
        }
        else
            cout << endl << "Invalid Choice!";
    } while (choice != 0);
}
int main() {
    FlightSystem system;
    system.Run();
    return 0;
}
