# Campus Navigator
# Comparing Priority Queue Implementations for Shortest-Path Finding in a University Road Network
Campus Navigator is a Data Structures semester project that models a university campus as a weighted, undirected graph. It helps users search for campus locations and calculate the shortest walking route between two locations. The main purpose of this project is not just to find a route. It is to study how different priority queue implementations affect the performance of Dijkstra's shortest path algorithm when the same problem is solved using different data structures.
## Project Overview
A university campus contains many locations, including departments, classrooms, laboratories, offices, libraries, cafeterias, and hostels. Finding a suitable route between two locations can be represented as a graph problem. In Campus Navigator:
- Each location represents a graph vertex.
- Each road represents an undirected weighted edge.
- Road distance is stored as the edge weight.
- Dijkstra's algorithm calculates the shortest route.
- Three custom priority queues are compared using the same shortest path algorithm.
The dataset is synthetically generated to represent a large university style campus.
## Project Objectives
- Generate and process at least 50,000 structured location records.
- Represent campus connections using an adjacency list graph.
- Implement Dijkstra's shortest-path algorithm.
- Compare three priority queue implementations under the same graph and routing conditions.
- Evaluate execution time and memory usage.
- Perform stress testing with 10,000+ operations.
- Export datasets and experimental results in CSV format.
## Dataset
The main generated dataset contains:
| **Dataset component** | **Records** |
|---|---:|
| Locations (vertices) | 50,000 |
| Roads (undirected edges) | 60,000 |
The benchmark program also generates graphs of different sizes:
- 10,000 locations and 12,000 roads
- 25,000 locations and 30,000 roads
- 50,000 locations and 60,000 roads
- 100,000 locations and 120,000 roads
### Dataset fields
**locations.csv**
| **Field** | **Description** |
|---|---|
| ID | Unique location identifier |
| Name | Location name |
| Category | Location type |
| Building | Associated building or block |
**roads.csv**
| **Field** | **Description** |
|---|---|
| Source | Starting vertex ID |
| Destination | Connected vertex ID |
| Distance | Road distance in metres |
The dataset generator is implemented in `Source/Dataset.cpp`. The system also supports importing and exporting the CSV files.
## Data Structures Compared
The project compares three priority queues implemented manually in C++.
### 1. Unsorted Dynamic Array Priority Queue
Stores priority queue elements in an unsorted array.
- Insertion: O(1)
- Decrease-key: O(1)
- Extract minimum: O(n)
- Space: O(n)
It offers simple insertion and updates, but extracting the minimum requires scanning the elements.
### 2. Sorted Linked List Priority Queue
Stores elements in ascending order of distance using linked-list nodes.
- Insertion: O(n)
- Decrease-key: O(n)
- Extract minimum: O(1)
- Space: O(n)
The minimum element is available at the head, but maintaining sorted order requires traversal.
### 3. Binary Min Heap Priority Queue
Stores elements in a binary min heap using an array and a position array.
- Insertion: O(log n)
- Decrease-key: O(log n)
- Extract minimum: O(log n)
- Space: O(n)
It maintains the minimum element at the root and uses heap operations to restore the heap property.
## Complexity Comparison
The following table describes the theoretical worst case complexity of the priority queue operations.
| **Operation** | **Dynamic Array** | **Sorted Linked List** | **Binary Min Heap** |
|---|---|---|---|
| Insert | O(1) | O(n) | O(log n) |
| Decrease-key | O(1) | O(n) | O(log n) |
| Extract minimum | O(n) | O(1) | O(log n) |
| Queue space | O(n) | O(n) | O(n) |
For a graph with V vertices and E edges, the corresponding worst-case Dijkstra bounds are:
| **Implementation** | **Dijkstra time complexity** |
|---|---|
| Dynamic Array | O(V² + E) |
| Sorted Linked List | O(V² + E) |
| Binary Min Heap | O((V + E) log V) |
These are theoretical bounds. Actual performance is evaluated experimentally using the generated datasets.
## Compilation and Execution

Requirements
1. C++ compiler supporting C++17
2. GCC / MinGW or MSYS2
3. Visual Studio Code (recommended)
Compile & Run the following command from the project root directory:
g++ -std=c++17 -O2 -Wall -Wextra -pedantic Source/Graph.cpp Source/Dataset.cpp Source/main.cpp -o bin/CampusNavigator.exe
Execute On Windows PowerShell.
.\bin\CampusNavigator.exe

Make sure the required project folders exist before running the application.
## System Features
The interactive command line interface provides:
1. Display all campus locations with pagination.
2. Search locations by ID, name, or keyword.
3. Browse locations by category.
4. Find the shortest route between two locations.
5. Run priority queue stress tests.
6. Run multi-size performance benchmarks.
7. Export the campus dataset.
8. Display graph information and connectivity.
9. Import a dataset from CSV files.
