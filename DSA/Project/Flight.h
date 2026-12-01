#ifndef FLIGHT_H
#define FLIGHT_H
#include <iostream>
#include <string>
using namespace std;
enum RelationType { GREATER, LESS, EQUAL };
class Flight {
public:
    int id;
    string source, destination, airline;
    string departureTime, arrivalTime;
    string duration;
    float ticketPrice;
    string status;
    int delayMinutes;
    int priorityScore;
    RelationType ComparedTo(Flight item) {
        if (priorityScore > item.priorityScore) {
            return GREATER;
        }
        else if (priorityScore < item.priorityScore) {
            return LESS;
        }
        else if (departureTime < item.departureTime) {
            return GREATER;
        }
        else if (departureTime > item.departureTime) {
            return LESS;
        }
        else if (id < item.id) {
            return GREATER;
        }
        else if (id > item.id) {
            return LESS;
        }
        else {
            return EQUAL;
        }
    }
    bool IsWaiting() {
        return status == "Scheduled" || status == "Delayed" || status == "Emergency";
    }
    void Print() {
        cout << endl << "Flight ID: " << id;
        cout << endl << "Source: " << source;
        cout << endl << "Destination: " << destination;
        cout << endl << "Airline: " << airline;
        cout << endl << "Departure Time: " << departureTime;
        cout << endl << "Arrival Time: " << arrivalTime;
        cout << endl << "Duration: " << duration << " hours";
        cout << endl << "Ticket Price: " << ticketPrice;
        cout << endl << "Status: " << status;
        cout << endl << "Delay Minutes: " << delayMinutes;
        cout << endl << "Priority Score: " << priorityScore;
        cout << endl << "--------------------------";
    }
};
#endif
