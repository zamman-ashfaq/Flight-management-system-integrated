 Integrated Flight Management System

This is a C++ Data Structures and Algorithms (DSA) project that connects three modules in one console program.

 Modules
1. Flight Records (BST): Uses a Binary Search Tree to add, search, cancel, and display flights, find flights within an ID range, and count flights going to a specific destination.
2. Runway Control (Priority Queue / Max-Heap): Uses a Max-Heap to manage waiting flights on the runway. Flights with emergencies or delays get higher priority and take off first.
3. Airport Network (Graph / Adjacency List): Uses a Graph to connect airports and routes. It displays the network, checks reachable airports (BFS), finds the route with the fewest stops (BFS), and lists all possible routes between two airports (DFS).

 Project Files
1. Flight.h
2. FlightManagementSystem.h and FlightManagementSystem.cpp
3. RunwayCommandSystem.h and RunwayCommandSystem.cpp
4. AirportNetworkSystem.h and AirportNetworkSystem.cpp
5. FlightSystem.h (if used) and FlightSystem.cpp
6. flights.txt and routes.txt
7. README.md
8. Project_Documentation.pdf

 How to Compile and Run (Visual Studio)
1. Open FlightSystem.slnx (or FlightSystem.sln) in Visual Studio.
2. Make sure all .cpp files are under Source Files and all .h files are under Header Files.
3. Keep flights.txt and routes.txt in the project folder (FlightSystem/) where .vcxproj is located.
4. Press Ctrl + F5 to build and run the program.
5. At startup, verify it shows Airports: 8, Flights: 9, and Waiting flights: 7.
6. Enter 7 to view the Departure Board and check the priority order: 205, 203, 206, 202, 201, 204, 207.
7. Enter 0 to save and exit the program.
   
Performance Testing

The project uses the C++ <chrono> library to measure the execution time of selected operations. The measured results are recorded in microseconds (µs).

Note: The program updates flights.txt and routes.txt when you exit. Always keep an original backup copy of both text files before testing.
