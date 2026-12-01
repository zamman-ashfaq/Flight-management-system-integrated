#include "RunwayCommandSystem.h"
RunwayCommand::RunwayCommand() {
    heapSize = 0;
}
int RunwayCommand::getBaseScore(string status) {
    if (status == "Emergency") {
        return 300;
    }
    else if (status == "Delayed") {
        return 200;
    }
    else {
        return 100;
    }
}
int RunwayCommand::calculatePriority(Flight* f) {
    return getBaseScore(f->status) + f->delayMinutes;
}
bool RunwayCommand::higherPriority(Flight* a, Flight* b) {
    return a->ComparedTo(*b) == GREATER;
}
int RunwayCommand::findFlight(int flightID) {
    for (int i = 0; i < heapSize; i++) {
        if (heap[i]->id == flightID) {
            return i;
        }
    }
    return -1;
}
void RunwayCommand::heapIncreaseKey(int index, int newPriority) {
    heap[index]->priorityScore = newPriority;
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (higherPriority(heap[index], heap[parent])) {
            Flight* temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;
            index = parent;
        }
        else {
            break;
        }
    }
}
void RunwayCommand::maxHeapify(Flight* arr[], int size, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    if (left < size && higherPriority(arr[left], arr[largest])) {
        largest = left;
    }
    if (right < size && higherPriority(arr[right], arr[largest])) {
        largest = right;
    }
    if (largest != index) {
        Flight* temp = arr[index];
        arr[index] = arr[largest];
        arr[largest] = temp;
        maxHeapify(arr, size, largest);
    }
}
bool RunwayCommand::isFull() {
    return heapSize == MAX_FLIGHTS;
}
bool RunwayCommand::insertFlight(Flight* f) {
    if (heapSize == MAX_FLIGHTS) {
        cout << endl << "Flight queue is full!";
        return false;
    }
    heap[heapSize] = f;
    int index = heapSize;
    heapSize++;
    heapIncreaseKey(index, f->priorityScore);
    return true;
}
bool RunwayCommand::removeFlight(int flightID) {
    int index = findFlight(flightID);
    if (index == -1) {
        return false;
    }
    heap[index] = heap[heapSize - 1];
    heapSize--;
    if (index < heapSize) {
        heapIncreaseKey(index, heap[index]->priorityScore);
        maxHeapify(heap, heapSize, index);
    }
    return true;
}
void RunwayCommand::clearFlightForTakeoff() {
    if (heapSize == 0) {
        cout << endl << "No flights to clear. Queue is empty!";
        return;
    }
    Flight* f = heap[0];
    cout << endl << "Flight cleared for takeoff:";
    f->Print();
    heap[0] = heap[heapSize - 1];
    heapSize--;
    if (heapSize > 0) {
        maxHeapify(heap, heapSize, 0);
    }
    f->status = "Departed";
    f->delayMinutes = 0;
    f->priorityScore = 0;
}
void RunwayCommand::declareEmergency() {
    int flightID;
    cout << endl << "Enter Flight ID: ";
    cin >> flightID;
    int index = findFlight(flightID);
    if (index == -1) {
        cout << endl << "Flight ID not found in waiting flights!";
        return;
    }
    if (heap[index]->status == "Emergency") {
        cout << endl << "This flight is already an Emergency!";
        return;
    }
    heap[index]->status = "Emergency";
    int newScore = calculatePriority(heap[index]);
    heapIncreaseKey(index, newScore);
    cout << endl << "Emergency declared successfully!";
    cout << endl << "New Priority Score: " << newScore;
}
void RunwayCommand::reportFlightDelay() {
    int flightID;
    int extraMinutes;
    cout << endl << "Enter Flight ID: ";
    cin >> flightID;
    int index = findFlight(flightID);
    if (index == -1) {
        cout << endl << "Flight ID not found in waiting flights!";
        return;
    }
    cout << "Enter additional delay minutes: ";
    cin >> extraMinutes;
    if (extraMinutes < 1) {
        cout << endl << "Delay must be at least 1 minute!";
        return;
    }
    if (heap[index]->delayMinutes + extraMinutes > 99) {
        cout << endl << "Total delay cannot exceed 99 minutes!";
        return;
    }
    heap[index]->delayMinutes =
        heap[index]->delayMinutes + extraMinutes;
    if (heap[index]->status == "Scheduled") {
        heap[index]->status = "Delayed";
    }
    int newScore = calculatePriority(heap[index]);
    heapIncreaseKey(index, newScore);
    cout << endl << "Delay reported successfully!";
    cout << endl << "New Priority Score: " << newScore;
}
void RunwayCommand::displayDepartureBoard() {
    if (heapSize == 0) {
        cout << endl << "No flights on the departure board!";
        return;
    }
    Flight* tempHeap[MAX_FLIGHTS];
    int tempSize = heapSize;
    for (int i = 0; i < heapSize; i++) {
        tempHeap[i] = heap[i];
    }
    cout << endl << "====================== DEPARTURE BOARD ======================";
    cout << endl;
    cout << left << setw(10) << "Position" << setw(8) << "ID"
        << setw(14) << "Destination" << setw(12) << "Airline"
        << setw(12) << "Status" << "Score" << endl;
    int position = 1;
    while (tempSize > 0) {
        cout << left << setw(10) << position;
        cout << setw(8) << tempHeap[0]->id;
        cout << setw(14) << tempHeap[0]->destination;
        cout << setw(12) << tempHeap[0]->airline;
        cout << setw(12) << tempHeap[0]->status;
        cout << tempHeap[0]->priorityScore << endl;
        tempHeap[0] = tempHeap[tempSize - 1];
        tempSize--;
        if (tempSize > 0) {
            maxHeapify(tempHeap, tempSize, 0);
        }
        position++;
    }
    cout << "==========================================================";
}
