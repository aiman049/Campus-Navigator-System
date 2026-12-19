#include "../Include/Graph.h"
Graph::Graph(int vertices)
{
    if (vertices < 0)
        vertices = 0;
    vertexCount = vertices;
    edgeCount = 0;
    locations = new Location[vertexCount];
    heads = new EdgeNode*[vertexCount];
    for (int i = 0; i < vertexCount; i++)
        heads[i] = nullptr;
}
Graph::~Graph()
{
    for (int i = 0; i < vertexCount; i++)
    {
        EdgeNode* current = heads[i];
        while (current != nullptr)
        {
            EdgeNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] heads;
    delete[] locations;
}
int Graph::getVertexCount() const
{
    return vertexCount;
}
int Graph::getEdgeCount() const
{
    return edgeCount;
}
bool Graph::setLocation(int id,const string& name,const string& category,const string& building)
{
    if (id < 0 || id >= vertexCount)
        return false;
    locations[id].id = id;
    locations[id].name = name;
    locations[id].category = category;
    locations[id].building = building;
    return true;
}
bool Graph::addUndirectedEdge(
    int u, int v, int distance)
{
    if (u < 0 || u >= vertexCount || v < 0 || v >= vertexCount || u == v || distance <= 0)
    {
        return false;
    }
    EdgeNode* first = new EdgeNode;
    first->to = v;
    first->distance = distance;
    first->next = heads[u];
    heads[u] = first;
    EdgeNode* second = new EdgeNode;
    second->to = u;
    second->distance = distance;
    second->next = heads[v];
    heads[v] = second;
    edgeCount++;
    return true;
}
const Location& Graph::getLocation(int id) const
{
    static const Location invalid = {-1, "Invalid", "", ""};
    if (id < 0 || id >= vertexCount)
        return invalid;
    return locations[id];
}
EdgeNode* Graph::getAdjacency(int id) const
{
    if (id < 0 || id >= vertexCount)
        return nullptr;
    return heads[id];
}
size_t Graph::estimatedMemoryBytes() const
{
    size_t total = 0;
    total += sizeof(Location) * vertexCount;
    total += sizeof(EdgeNode*) * vertexCount;
    for (int i = 0; i < vertexCount; i++)
    {
        total += locations[i].name.capacity();
        total += locations[i].category.capacity();
        total += locations[i].building.capacity();
        EdgeNode* current = heads[i];
        while (current != nullptr)
        {
            total += sizeof(EdgeNode);
            current = current->next;
        }
    }
    return total;
}
