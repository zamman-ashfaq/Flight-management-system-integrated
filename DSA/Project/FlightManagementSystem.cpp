#include <chrono>
#include "FlightManagementSystem.h"
string ToLower(string text) {
    for (int i = 0; i < text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] + 32;
    }
    return text;
}
string CalculateETA(string departure, string duration) {
    int hour = (departure[0] - '0') * 10 +
        (departure[1] - '0');
    int minute = (departure[3] - '0') * 10 +
        (departure[4] - '0');
    int colon = duration.find(':');
    int durHours = stoi(duration.substr(0, colon));
    int durMinutes = stoi(duration.substr(colon + 1));
    int total = hour * 60 + minute +
        durHours * 60 + durMinutes;
    hour = (total / 60) % 24;
    minute = total % 60;
    string result = "";
    if (hour < 10)
        result += "0";
    result += to_string(hour) + ":";
    if (minute < 10)
        result += "0";
    result += to_string(minute);
    return result;
}
BST::BST() {
    root = NULL;
    total = 0;
}
Flight* BST::Insert(Flight item) {
    node* z = new node;
    z->data = item;
    z->left = NULL;
    z->right = NULL;
    node* y = NULL;
    node* x = root;
    while (x != NULL) {
        y = x;
        if (item.id < x->data.id)
            x = x->left;
        else if (item.id > x->data.id)
            x = x->right;
        else {
            delete z;
            return NULL;
        }
    }
    if (y == NULL)
        root = z;
    else if (item.id < y->data.id)
        y->left = z;
    else
        y->right = z;
    total++;
    return &z->data;
}
node* BST::Search(node* temp, int key) {
    if (temp == NULL || temp->data.id == key)
        return temp;
    if (key < temp->data.id)
        return Search(temp->left, key);
    return Search(temp->right, key);
}
Flight* BST::Find(int id) {
    node* temp = Search(root, id);
    if (temp == NULL)
        return NULL;
    return &temp->data;
}
void BST::SearchFlight() {
    int id;
    cout << endl << "Enter Flight ID: ";
    cin >> id;

    auto start = chrono::steady_clock::now();
    Flight* f = Find(id);
    auto end = chrono::steady_clock::now();

    auto timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    cout << endl << "BST Search Time: " << timeTaken << " microseconds";

    if (f == NULL)
        cout << endl << "Flight not found!";
    else
        f->Print();
}
void BST::Inorder(node* temp) {
    if (temp != NULL) {
        Inorder(temp->left);
        temp->data.Print();
        Inorder(temp->right);
    }
}
void BST::Display() {
    if (root == NULL)
        cout << endl << "No flights available!";
    else
        Inorder(root);
}
void BST::RangeSearch(node* temp, int low, int high, int& count) {
    if (temp == NULL)
        return;
    if (low < temp->data.id)
        RangeSearch(temp->left, low, high, count);
    if (temp->data.id >= low && temp->data.id <= high) {
        temp->data.Print();
        count++;
    }
    if (high > temp->data.id)
        RangeSearch(temp->right, low, high, count);
}
void BST::RangeFeature() {
    int low, high, count = 0;
    cout << endl << "Enter Lowest Flight ID: ";
    cin >> low;
    cout << "Enter Highest Flight ID: ";
    cin >> high;
    RangeSearch(root, low, high, count);
    if (count == 0)
        cout << endl << "No flights found in this range!";
    else
        cout << endl << "Total Flights Found: " << count;
}
void BST::CountDestination(node* temp, string names[], int counts[], int& n) {
    if (temp == NULL)
        return;
    CountDestination(temp->left, names, counts, n);
    int i = 0;
    while (i < n && names[i] != temp->data.destination)
        i++;
    if (i == n) {
        names[n] = temp->data.destination;
        counts[n] = 1;
        n++;
    }
    else
        counts[i]++;
    CountDestination(temp->right, names, counts, n);
}
void BST::DestinationFeature() {
    string names[100];
    int counts[100];
    int count = 0;
    if (root == NULL) {
        cout << endl << "No flights available!";
        return;
    }
    CountDestination(root, names, counts, count);
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (names[j] > names[j + 1]) {
                string tempName = names[j];
                names[j] = names[j + 1];
                names[j + 1] = tempName;
                int tempCount = counts[j];
                counts[j] = counts[j + 1];
                counts[j + 1] = tempCount;
            }
        }
    }
    for (int i = 0; i < count; i++)
        cout << endl << names[i] << ": " << counts[i];
}
void BST::ShowETA(node* temp) {
    if (temp == NULL)
        return;
    ShowETA(temp->left);
    string eta = CalculateETA(temp->data.departureTime,
        temp->data.duration);
    cout << endl << "Flight ID: " << temp->data.id;
    cout << endl << "Flight Duration: " << temp->data.duration;
    cout << endl << "Calculated ETA: " << eta;
    if (eta == temp->data.arrivalTime)
        cout << endl << "Status: On-Time";
    else if (eta < temp->data.arrivalTime)
        cout << endl << "Status: Early";
    else
        cout << endl << "Status: Delayed";
    cout << endl << "--------------------------";
    ShowETA(temp->right);
}
void BST::SearchAirline(node* temp, string name, int& count) {
    if (temp != NULL) {
        SearchAirline(temp->left, name, count);
        if (ToLower(temp->data.airline) == name) {
            temp->data.Print();
            count++;
        }
        SearchAirline(temp->right, name, count);
    }
}
void BST::AirlineFeature() {
    string name;
    int count = 0;
    cout << endl << "Enter Airline Name: ";
    cin.ignore();
    getline(cin, name);
    SearchAirline(root, ToLower(name), count);
    if (count == 0)
        cout << endl << "No flights found for this airline!";
    else
        cout << endl << "Total Flights Found: " << count;
}
void BST::WriteToFile(node* temp, ofstream& file) {
    if (temp != NULL) {
        file << temp->data.id << ","
            << temp->data.source << ","
            << temp->data.destination << ","
            << temp->data.airline << ","
            << temp->data.departureTime << ","
            << temp->data.arrivalTime << ","
            << temp->data.duration << ","
            << temp->data.ticketPrice << ","
            << temp->data.status << ","
            << temp->data.delayMinutes << ","
            << temp->data.priorityScore << endl;
        WriteToFile(temp->left, file);
        WriteToFile(temp->right, file);
    }
}
void BST::SaveToFile() {
    ofstream file("flights.txt");
    if (!file) {
        cout << endl << "File could not be opened!";
        return;
    }
    WriteToFile(root, file);
    file.close();
    cout << endl << "Flights saved successfully!";
}
void BST::LoadFromFile() {
    ifstream file("flights.txt");
    if (!file) {
        cout << endl << "flights.txt not found!";
        return;
    }
    string idText, priceText, delayText, scoreText;
    Flight item;
    while (getline(file, idText, ',')) {
        if (!getline(file, item.source, ','))
            break;
        if (!getline(file, item.destination, ','))
            break;
        if (!getline(file, item.airline, ','))
            break;
        if (!getline(file, item.departureTime, ','))
            break;
        if (!getline(file, item.arrivalTime, ','))
            break;
        if (!getline(file, item.duration, ','))
            break;
        if (!getline(file, priceText, ','))
            break;
        if (!getline(file, item.status, ','))
            break;
        if (!getline(file, delayText, ','))
            break;
        if (!getline(file, scoreText))
            break;
        item.id = stoi(idText);
        item.ticketPrice = stof(priceText);
        item.delayMinutes = stoi(delayText);
        item.priorityScore = stoi(scoreText);
        Insert(item);
    }
    file.close();
}
