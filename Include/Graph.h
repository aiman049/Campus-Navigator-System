#pragma once
#include <iostream>
#include <string>
using namespace std;
struct Location
{
    int id;
    string name;
    string category;
    string building;
};
struct EdgeNode
{
    int to;
    int distance;
    EdgeNode* next;
};
class Graph
{
private:
    int vertexCount;
    int edgeCount;
    Location* locations;
    EdgeNode** heads;
public:
    explicit Graph(int vertices);
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
    int getVertexCount() const;
    int getEdgeCount() const;
    bool setLocation(int id,const string& name,const string& category,const string& building);
    bool addUndirectedEdge(int u, int v, int distance);
    const Location& getLocation(int id) const;
    EdgeNode* getAdjacency(int id) const;
    size_t estimatedMemoryBytes() const;
};
