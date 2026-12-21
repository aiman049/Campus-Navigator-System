#include "../Include/Graph.h"
#include "../Include/PriorityQueues.h"
#include "../Include/Dijkstra.h"
#include "../Include/Dataset.h"
#include <cstdlib>
#include <cstddef>
#include <new>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <string>
#include <filesystem>
#include <climits>
#include <cctype>
using namespace std;
namespace fs = std::filesystem;
// REAL HEAP MEMORY TRACKER (counts every new/delete)
static size_t g_currentBytes = 0;
static size_t g_peakBytes = 0;
void* operator new(std::size_t size)
{
    void* raw = std::malloc(size + 16);
    if (raw == nullptr)
        throw std::bad_alloc();
    *(std::size_t*)raw = size;
    g_currentBytes += size;
    if (g_currentBytes > g_peakBytes)
        g_peakBytes = g_currentBytes;
    return (char*)raw + 16;
}
void operator delete(void* ptr) noexcept
{
    if (ptr == nullptr)
        return;
    char* raw = (char*)ptr - 16;
    g_currentBytes -= *(std::size_t*)raw;
    std::free(raw);
}
void operator delete(void* ptr, std::size_t) noexcept
{
    operator delete(ptr);
}
static size_t memCurrent() { return g_currentBytes; }
static size_t memPeak() { return g_peakBytes; }
static void memResetPeak() { g_peakBytes = g_currentBytes; }
// INPUT HELPERS
int readInt(const string& message)
{
    string line;
    int value;
    while (true)
    {
        cout << message;
        if (!getline(cin, line))
            return 0;
        stringstream input(line);
        if (input >> value)
        {
            input >> ws;
            if (input.eof())
                return value;
        }
        cout << "Invalid input. Enter a valid number.\n";
    }
}
string readText(const string& message)
{
    string text;
    cout << message;
    if (!getline(cin, text))
        return "";
    return text;
}
string lowerText(const string& text)
{
    string result = text;
    for (char& ch : result)
        ch = (char)tolower((unsigned char)ch);
    return result;
}
// SEARCH LOCATION
int chooseLocation(const Graph& graph, const string& text)
{
    string cleaned = lowerText(text);
    while (!cleaned.empty() && cleaned.back() == ' ') cleaned.pop_back();
    if (cleaned.empty()) return -1;
    bool numeric = true;
    for (char ch : cleaned)
        if (!isdigit((unsigned char)ch)) numeric = false;
    if (numeric) return findLocation(graph, cleaned);
    int* matches = new int[graph.getVertexCount()];
    int total = searchLocations(graph, cleaned, matches);
    int result = -1;
    for (int i = 0; i < total && result == -1; i++)      // exact name wins
        if (lowerText(graph.getLocation(matches[i]).name) == cleaned)
            result = matches[i];
    if (result == -1 && total == 1) result = matches[0];
    if (result == -1 && total > 1)
    {
        cout << "\n" << total << " matches found.\n";
        printColumns(graph, matches, total, "Search results");
        int id = readInt("Enter the ID you want (-1 to cancel): ");
        if (id >= 0 && id < graph.getVertexCount()) result = id;
    }
    delete[] matches;
    return result;
}
void searchLocation(const Graph& graph)
{
    string keyword = readText("\nEnter location ID, name or keywords (e.g. cs lab, boys hostel 03): ");
    int id = chooseLocation(graph, keyword);
    if (id == -1) { cout << "\nLocation not found.\n"; return; }
    const Location& location = graph.getLocation(id);
    cout << "\n========== LOCATION FOUND ==========\n";
    cout << "ID       : " << location.id << "\n";
    cout << "Name     : " << location.name << "\n";
    cout << "Category : " << location.category << "\n";
    cout << "Building : " << location.building << "\n";
    cout << "Roads    : ";
    int shown = 0;
    for (EdgeNode* e = graph.getAdjacency(id); e != nullptr && shown < 5; e = e->next, shown++)
        cout << graph.getLocation(e->to).name << " (" << e->distance << " m)  ";
    cout << "\n====================================\n";
}
// DISPLAY ROUTE
void displayRoute(const Graph& graph, const DijkstraResult& result,int source,int destination)
{
    if (result.distance[destination] == LLONG_MAX)
    {
        cout << "\nNo route exists between these locations.\n";
        return;
    }
    int n = graph.getVertexCount();
    int* path = new int[n];
    int count = 0;
    int current = destination;
    while (current != -1 && count < n)
    {
        path[count++] = current;
        if (current == source)
            break;
        current = result.previous[current];
    }
    if (count == 0 || path[count - 1] != source)
    {
        cout << "\nRoute reconstruction failed.\n";
        delete[] path;
        return;
    }
    cout << "\n========== SHORTEST ROUTE ==========\n";
    for (int i = count - 1; i >= 0; i--)
    {
        const Location& location =
            graph.getLocation(path[i]);
        cout << location.name << " [ID: " << location.id << "]";
        if (i > 0)
        {
            long long leg = result.distance[path[i - 1]] - result.distance[path[i]];
            cout << "\n       | " << leg << " m\n       v\n";
        }
    }
    long long distance =
        result.distance[destination];
    // Assumed walking speed: 80 metres/minute.
    double walkingMinutes = distance / 80.0;
    cout << "\n\nTotal Distance: "<< distance << " metres\n";
    cout << "Estimated Walking Time: "<< fixed << setprecision(1)<< walkingMinutes << " minutes\n";
    cout << "====================================\n";
    delete[] path;
}
// NAVIGATION
void navigate(const Graph& graph)
{
    cout << "\n========== CAMPUS NAVIGATION ==========\n";
    string startText = readText(
        "Enter starting location ID or name: "
    );
    int source = chooseLocation(graph, startText);
    if (source == -1)
    {
        cout << "\nStarting location not found.\n";
        return;
    }
    string destinationText = readText(
        "Enter destination ID or name: "
    );
    int destination = chooseLocation(graph, destinationText);
    if (destination == -1)
    {
        cout << "\nDestination not found.\n";
        return;
    }
    cout << "\nStart: " << graph.getLocation(source).name << "\n";
    cout << "Destination: " << graph.getLocation(destination).name << "\n";
    cout << "\nCalculating shortest route...\n";
    DijkstraResult* result =
        dijkstraBinaryHeap(graph, source);
    if (result == nullptr)
    {
        cout << "Unable to calculate route.\n";
        return;
    }
    displayRoute(
        graph, *result, source, destination
    );
    delete result;
}
// ==========================================
// RESULT COMPARISON
// ==========================================
bool compareResults(
    const DijkstraResult& first,
    const DijkstraResult& second)
{
    if (first.count != second.count)
        return false;
    if (first.extractedVertices !=
        second.extractedVertices)
    {
        return false;
    }
    for (int i = 0; i < first.count; i++)
    {
        if (first.distance[i] != second.distance[i])
            return false;
    }
    return true;
}
// ==========================================
// PRIORITY QUEUE STRESS TESTS
// ==========================================
static int nextRandom(unsigned long long& state)
{
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return (int)((state >> 33) % 1000000);
}
template <typename Queue>
bool stressQueue(int n, double& milliseconds, size_t& memory)
{
    unsigned long long seed = 20261224ULL;
    size_t base = memCurrent();
    memResetPeak();
    Queue pq(n);
    auto start = chrono::steady_clock::now();
    for (int v = 0; v < n; v++)
        pq.insert(v, 500000 + nextRandom(seed));
    for (int i = 0; i < n / 2; i++)
        pq.decreaseKey(nextRandom(seed) % n, nextRandom(seed));
    long long previous = -1;
    int extracted = 0;
    bool sorted = true;
    while (!pq.empty())
    {
        PQItem item = pq.extractMin();
        if (item.distance < previous) sorted = false;
        previous = item.distance;
        extracted++;
    }
    auto end = chrono::steady_clock::now();
    milliseconds = chrono::duration<double, milli>(end - start).count();
    memory = memPeak() - base;          // real measured peak heap bytes
    return sorted && extracted == n;
}
template <typename Queue>
void stressRow(ofstream& csv, const string& name, int n)
{
    double ms = 0;
    size_t memory = 0;
    bool ok = stressQueue<Queue>(n, ms, memory);
    int operations = n + n / 2 + n;
    cout << left << setw(22) << name << setw(10) << n << setw(12) << operations << setw(14) << fixed << setprecision(3) << ms << setw(12) << memory << (ok ? "PASSED" : "FAILED") << "\n";
    csv << name << "," << n << "," << operations << "," << ms << "," << memory << "," << (ok ? "YES" : "NO") << "\n";
}
void runStressTests()
{
    fs::create_directories("results");
    ofstream csv("results/stress_test.csv");
    csv << "Structure,Elements,Operations,Time_ms,QueueMemory_bytes,Passed\n";
    cout << "\n========== PRIORITY QUEUE STRESS TEST ==========\n";
    cout << "Per size: n inserts + n/2 decrease-keys + n extractions\n\n";
    cout << left << setw(22) << "Structure" << setw(10) << "Elements" << setw(12) << "Operations" << setw(14) << "Time (ms)" << setw(12) << "Memory (B)" << "Result\n" << string(78, '-') << "\n";
    const int sizes[] = {10000, 25000, 50000};
    for (int s = 0; s < 3; s++)
    {
        stressRow<DynamicArrayPQ>(csv, "Dynamic Array", sizes[s]);
        stressRow<SortedLinkedListPQ>(csv, "Sorted Linked List", sizes[s]);
        stressRow<BinaryMinHeapPQ>(csv, "Binary Min Heap", sizes[s]);
        cout << "\n";
    }
    cout << "Saved to results/stress_test.csv\n";
}
// ==========================================
// RUN ONE ALGORITHM MULTIPLE TIMES
// ==========================================
typedef DijkstraResult* (*DijkstraFunction)(
    const Graph&, int
);
DijkstraResult* runRepeated(
    const Graph& graph,
    DijkstraFunction function,
    double& averageTime,
    size_t& peakBytes)
{
    const int repetitions = 5;
    int n = graph.getVertexCount();
    double totalTime = 0;
    DijkstraResult* result = nullptr;
    averageTime = 0;
    peakBytes = 0;
    // Untimed warm-up run (removes cold-cache noise).
    DijkstraResult* warm = function(graph, 0);
    delete warm;
    for (int i = 0; i < repetitions; i++)
    {
        size_t base = memCurrent();
        memResetPeak();
        // five different sources spread across the graph
        DijkstraResult* current = function(graph, (n / repetitions) * i);
        size_t peak = memPeak() - base;
        if (current == nullptr)
        {
            delete result;
            averageTime = 0;
            return nullptr;
        }
        totalTime += current->milliseconds;
        if (peak > peakBytes)
            peakBytes = peak;
        delete result;
        result = current;
    }
    averageTime = totalTime / repetitions;
    return result;
}
void runBenchmark()
{
    const int sizes[] = {10000, 25000, 50000, 100000};
    const int numberOfSizes = 4;
    const int A = 3;                       
    const char* names[A] =
    {
        "Dynamic Array", "Sorted Linked List", "Binary Min Heap"
    };
    DijkstraFunction functions[A] =
    {
        dijkstraDynamicArray,
        dijkstraSortedLinkedList,
        dijkstraBinaryHeap
    };
    fs::create_directories("results");
    ofstream csv("results/benchmark.csv");
    if (!csv.is_open())
    {
        cout << "Unable to create benchmark.csv\n";
        return;
    }
    csv << "Vertices,Roads,Algorithm,Average_Time_ms,PeakHeap_MB," << "QueueTheory_bytes,GraphMemory_bytes," << "ExtractedVertices,Correct\n";
    cout << "\n========== MULTI-SIZE BENCHMARK ==========\n";
    cout << "Each algorithm: 1 warm-up + 5 timed runs from 5 different sources.\n";
    cout << "Time = average of the 5 runs. RAM = real peak heap during one run.\n";
    cout << "Correctness: all three structures must produce identical distances.\n";
    for (int s = 0; s < numberOfSizes; s++)
    {
        int vertices = sizes[s];
        int roads = vertices + vertices / 5;
        cout << "\n----------------------------------------\n";
        cout << "Generating graph with " << vertices << " locations and " << roads << " roads...\n";
        Graph* testGraph = nullptr;
        if (!generateUniversityDataset(testGraph, vertices, roads))
        {
            cout << "Dataset generation failed.\n";
            delete testGraph;
            csv.close();
            return;
        }
        size_t graphMemory = testGraph->estimatedMemoryBytes();
        DijkstraResult* results[A] = {nullptr, nullptr, nullptr};
        double average[A] = {0, 0, 0};
        size_t peak[A] = {0, 0, 0};
        bool failed = false;
        for (int a = 0; a < A && !failed; a++)
        {
            cout << "Running " << names[a] << "...\n";
            results[a] = runRepeated(*testGraph, functions[a], average[a], peak[a]);
            if (results[a] == nullptr)
                failed = true;
        }
        if (failed)
        {
            cout << "Benchmark calculation failed.\n";
            for (int a = 0; a < A; a++)
                delete results[a];
            delete testGraph;
            csv.close();
            return;
        }
        bool allMatch = true;
        for (int a = 1; a < A; a++)
            if (!compareResults(*results[0], *results[a]))
                allMatch = false;
        bool correct[A];
        for (int a = 0; a < A; a++)
            correct[a] = allMatch && results[a]->extractedVertices == vertices;
        cout << "\nResults for " << vertices << " locations:\n\n";
        cout << left << setw(25) << "Algorithm" << setw(15) << "Avg time (ms)" << setw(15) << "Peak RAM (MB)" << setw(18) << "Queue theory (B)" << "Correct\n";
        for (int a = 0; a < A; a++)
        {
            double megabytes = peak[a] / (1024.0 * 1024.0);
            cout << left << fixed << setw(25) << names[a] << setw(15) << setprecision(3) << average[a] << setw(15) << setprecision(3) << megabytes << setw(18) << results[a]->queueMemoryBytes << (correct[a] ? "YES" : "NO") << "\n";
            csv << vertices << "," << roads << "," << names[a] << ","<< average[a] << "," << megabytes << ","<< results[a]->queueMemoryBytes << ","<< graphMemory << ","<< results[a]->extractedVertices << ","<< (correct[a] ? "YES" : "NO") << "\n";
        }
        cout << "\nDistance comparison across all three structures: " << (allMatch ? "ALL MATCH" : "MISMATCH DETECTED") << "\n";
        for (int a = 0; a < A; a++)
            delete results[a];
        delete testGraph;
    }
    csv.close();
    cout << "\nBenchmark completed.\n";
    cout << "Saved to results/benchmark.csv\n";
}
int countReachable(const Graph& graph, int start)
{
    int n = graph.getVertexCount();
    bool* seen = new bool[n];
    int* queue = new int[n];
    for (int i = 0; i < n; i++) seen[i] = false;
    int head = 0, tail = 70;
    queue[tail++] = start;
    seen[start] = true;
    while (head < tail)
    {
        int u = queue[head++];
        for (EdgeNode* e = graph.getAdjacency(u); e != nullptr; e = e->next)
            if (!seen[e->to]) { seen[e->to] = true; queue[tail++] = e->to; }
    }
    delete[] seen;
    delete[] queue;
    return tail;
}
// MAIN MENU
void showMenu()
{
    cout << "\n\n========================================\n";
    cout << "          CAMPUS NAVIGATOR\n";
    cout << "========================================\n";
    cout << "1. Display All Locations\n";
    cout << "2. Search Location\n";
    cout << "3. Browse By Category\n";
    cout << "4. Find Shortest Route\n";
    cout << "5. Run Priority Queue Stress Test\n";
    cout << "6. Run Multi-Size Benchmark\n";
    cout << "7. Export Dataset\n";
    cout << "8. Display Graph Information\n";
    cout << "9. Import Dataset From CSV\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
}
// MAIN FUNCTION
int main()
{
    fs::create_directories("data");
    fs::create_directories("results");
    fs::create_directories("bin");
    Graph* graph = nullptr;
    cout << "========================================\n";
    cout << "       CAMPUS NAVIGATOR SYSTEM\n";
    cout << "========================================\n";
    cout << "\nGenerating main campus dataset...\n";
    if (!generateUniversityDataset(graph, 50000, 60000))
    {
        cout << "Dataset generation failed.\n";
        delete graph;
        return 1;
    }
    cout << "\nDataset generated successfully.\n";
    cout << "Locations: "<< graph->getVertexCount() << "\n";
    cout << "Roads: "<< graph->getEdgeCount() << "\n";
    int choice;
    do
    {
        showMenu();
        choice = readInt("\nEnter your choice: ");
        switch (choice)
        {
            case 1:
                displayLocations(*graph);
                break;
            case 2:
                searchLocation(*graph);
                break;
            case 3:
                browseByCategory(*graph);
                break;
            case 4:
                navigate(*graph);
                break;
            case 5:
                runStressTests();
                break;
            case 6:
            {
                cout << "\nWARNING: The Sorted Linked List "
                     << "benchmark may take considerably "
                     << "longer on large graphs.\n";
                string confirm = lowerText(
                    readText("Continue with all four sizes? (y/n): ")
                );
                if (confirm == "yes" || confirm == "y")
                    runBenchmark();
                else
                    cout << "Benchmark cancelled.\n";
                break;
            }
            case 7:
                if (!exportDataset(*graph, "data"))
                    cout << "Dataset export failed.\n";
                break;
            case 8:
                cout << "\n========== GRAPH INFORMATION ==========\n";
                cout << "Vertices: "<< graph->getVertexCount() << "\n";
                cout << "Undirected Roads: "<< graph->getEdgeCount() << "\n";
                cout << "Connected: "<< (countReachable(*graph, 0) == graph->getVertexCount()? "YES (every location reachable from Main Gate)": "NO")<< "\n";
                cout << "Estimated Graph Memory: "<< graph->estimatedMemoryBytes()<< " bytes\n";
                cout << "=======================================\n";
                break;
            case 9:
                if (!importDataset(graph, "data"))
                    cout << "Dataset import failed.\n";
                break;
            case 0:
                cout << "\nExiting Campus Navigator...\n";
                break;
            default:
                cout << "\nInvalid menu option.\n";
        }
    } while (choice != 0);
    delete graph;
    return 0;
}
