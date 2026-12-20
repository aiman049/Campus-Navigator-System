#pragma once
#include "Graph.h"
#include "PriorityQueues.h"
#include <climits>
#include <chrono>
using namespace std;
struct DijkstraResult
{
    long long* distance;
    int* previous;
    int count;
    double milliseconds;
    size_t queueMemoryBytes;
    int extractedVertices;
    explicit DijkstraResult(int n)
    {
        count = n;
        distance = new long long[n];
        previous = new int[n];
        milliseconds = 0;
        queueMemoryBytes = 0;
        extractedVertices = 0;
        for (int i = 0; i < n; i++)
        {
            distance[i] = LLONG_MAX;
            previous[i] = -1;
        }
    }
    ~DijkstraResult()
    {
        delete[] distance;
        delete[] previous;
    }
    DijkstraResult(const DijkstraResult&) = delete;
    DijkstraResult& operator=(const DijkstraResult&) = delete;
};
template <typename PriorityQueue>
DijkstraResult* runDijkstra(const Graph& graph,int source)
{
    int n = graph.getVertexCount();
    if (source < 0 || source >= n)
        return nullptr;
    DijkstraResult* result = new DijkstraResult(n);
    PriorityQueue pq(n);
    bool* settled = new bool[n];
    for (int i = 0; i < n; i++)
        settled[i] = false;
    result->distance[source] = 0;
    auto start = chrono::steady_clock::now();
    pq.insert(source, 0);
    while (!pq.empty())
    {
        PQItem current = pq.extractMin();
        int u = current.vertex;
        if (u < 0 || u >= n)
            break;
        if (settled[u])
            continue;
        if (current.distance != result->distance[u])
            continue;
        settled[u] = true;
        result->extractedVertices++;
        EdgeNode* edge = graph.getAdjacency(u);
        while (edge != nullptr)
        {
            int v = edge->to;
            if (!settled[v] &&result->distance[u] != LLONG_MAX)
            {
                if (result->distance[u] <= LLONG_MAX - edge->distance)
                {
                    long long newDistance = result->distance[u] + edge->distance;
                    if (newDistance < result->distance[v])
                    {
                        result->distance[v] = newDistance;
                        result->previous[v] = u;
                        pq.decreaseKey(v, newDistance);
                    }}}
            edge = edge->next;
        }
    }
    auto end = chrono::steady_clock::now();
    result->milliseconds = chrono::duration<double, milli>(end - start).count();
    result->queueMemoryBytes = pq.memoryBytes();
    delete[] settled;
    return result;
}
inline DijkstraResult* dijkstraDynamicArray(const Graph& graph,int source)
{
    return runDijkstra<DynamicArrayPQ>(graph, source);
}
inline DijkstraResult* dijkstraSortedLinkedList(const Graph& graph,int source)
{
    return runDijkstra<SortedLinkedListPQ>(graph, source);
}
inline DijkstraResult* dijkstraBinaryHeap(const Graph& graph,int source)
{
    return runDijkstra<BinaryMinHeapPQ>(graph, source);
}
inline DijkstraResult* dijkstraStdReference(const Graph& graph,int source)
{
    return runDijkstra<StdReferencePQ>(graph, source);
}