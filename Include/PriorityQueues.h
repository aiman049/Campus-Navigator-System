#pragma once
#include <climits>
using namespace std;
struct PQItem
{
    int vertex;
    long long distance;
};
class DynamicArrayPQ
{
private:
    PQItem* items;
    int* position;
    int size;
    int capacity;
    int vertices;
    int peakSize;
public:
    explicit DynamicArrayPQ(int n)
    {
        vertices = (n > 0) ? n : 0;
        capacity = vertices;
        size = 0;
        peakSize = 0;
        items = new PQItem[capacity];
        position = new int[vertices];
        for (int i = 0; i < vertices; i++)
            position[i] = -1;
    }
    ~DynamicArrayPQ()
    {
        delete[] items;
        delete[] position;
    }
    DynamicArrayPQ(const DynamicArrayPQ&) = delete;
    DynamicArrayPQ& operator=(const DynamicArrayPQ&) = delete;
    bool empty() const
    {
        return size == 0;
    }
    void insert(int vertex, long long distance)
    {
        if (vertex < 0 || vertex >= vertices)
            return;
        if (position[vertex] != -1)
        {
            decreaseKey(vertex, distance);
            return;
        }
        if (size >= capacity)
            return;
        items[size].vertex = vertex;
        items[size].distance = distance;
        position[vertex] = size;
        size++;
        if (size > peakSize)
        peakSize = size;
    }
    void decreaseKey(int vertex, long long distance)
    {
        if (vertex < 0 || vertex >= vertices)
            return;
        int index = position[vertex];
        if (index == -1)
        {
            insert(vertex, distance);
            return;
        }
        if (distance < items[index].distance)
            items[index].distance = distance;
    }
    PQItem extractMin()
    {
        if (empty())
            return {-1, LLONG_MAX};
        int minIndex = 0;
        for (int i = 1; i < size; i++)
        {
            if (items[i].distance < items[minIndex].distance)
                minIndex = i;
        }
        PQItem result = items[minIndex];
        position[result.vertex] = -1;
        size--;
        if (minIndex < size)
        {
            items[minIndex] = items[size];
            position[items[minIndex].vertex] = minIndex;
        }
        return result;
    }
    size_t memoryBytes() const
    {
        return sizeof(PQItem) * peakSize + sizeof(int) * vertices;
    }
};
struct PQNode
{
    PQItem item;
    PQNode* next;
};
class SortedLinkedListPQ
{
private:
    PQNode* head;
    int* present;
    int vertices;
    int currentNodes;
    int peakNodes;

    void insertSorted(int vertex, long long distance)
    {
        PQNode* node = new PQNode;
        node->item.vertex = vertex;
        node->item.distance = distance;
        node->next = nullptr;

        if (head == nullptr || distance < head->item.distance)
        {
            node->next = head;
            head = node;
        }
        else
        {
            PQNode* current = head;
            while (current->next != nullptr && current->next->item.distance <= distance)
            {
                current = current->next;
            }
            node->next = current->next;
            current->next = node;
        }
        present[vertex] = 1;
        currentNodes++;
        if (currentNodes > peakNodes)
             peakNodes = currentNodes;
    }
public:
    explicit SortedLinkedListPQ(int n)
    {
        vertices = (n > 0) ? n : 0;
        head = nullptr;
        currentNodes = 0;
        peakNodes = 0;
        present = new int[vertices];
        for (int i = 0; i < vertices; i++)
            present[i] = 0;
    }
    ~SortedLinkedListPQ()
    {
        while (head != nullptr)
        {
            PQNode* temp = head;
            head = head->next;
            delete temp;
        }
        delete[] present;
    }
    SortedLinkedListPQ(const SortedLinkedListPQ&) = delete;
    SortedLinkedListPQ& operator=(const SortedLinkedListPQ&) = delete;
    bool empty() const
    {
        return head == nullptr;
    }
    void insert(int vertex, long long distance)
    {
        if (vertex < 0 || vertex >= vertices)
            return;
        if (present[vertex])
        {
            decreaseKey(vertex, distance);
            return;
        }
        insertSorted(vertex, distance);
    }
    void decreaseKey(int vertex, long long distance)
    {
        if (vertex < 0 || vertex >= vertices)
            return;
        if (!present[vertex])
        {
            insertSorted(vertex, distance);
            return;
        }
        PQNode* current = head;
        PQNode* previous = nullptr;
        while (current != nullptr && current->item.vertex != vertex)
        {
            previous = current;
            current = current->next;
        }
        if (current == nullptr)
            return;
        if (distance >= current->item.distance)
            return;
        if (previous == nullptr)
            head = current->next;
        else
            previous->next = current->next;
        delete current;
        currentNodes--;
        present[vertex] = 0;
        insertSorted(vertex, distance);
    }
    PQItem extractMin()
    {
        if (empty())
            return {-1, LLONG_MAX};
        PQNode* temp = head;
        PQItem result = temp->item;
        head = head->next;
        present[result.vertex] = 0;
        delete temp;
        currentNodes--;
        return result;
    }
    size_t memoryBytes() const
    {
        return sizeof(int) * vertices + sizeof(PQNode) * peakNodes;
    }
};
class BinaryMinHeapPQ
{
private:
    PQItem* heap;
    int* position;
    int size;
    int capacity;
    int vertices;
    int peakSize;
    void swapItems(int a, int b)
    {
        PQItem temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
        position[heap[a].vertex] = a;
        position[heap[b].vertex] = b;
    }

    void siftUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (heap[parent].distance <= heap[index].distance)
                break;
            swapItems(parent, index);
            index = parent;
        }
    }
    void siftDown(int index)
    {
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;
            if (left < size &&
                heap[left].distance < heap[smallest].distance)
            {
                smallest = left;
            }
            if (right < size &&
                heap[right].distance < heap[smallest].distance)
            {
                smallest = right;
            }
            if (smallest == index)
                break;
            swapItems(index, smallest);
            index = smallest;
        }
    }
public:
    explicit BinaryMinHeapPQ(int n)
    {
        vertices = (n > 0) ? n : 0;
        capacity = vertices;
        size = 0;
        peakSize = 0;
        heap = new PQItem[capacity];
        position = new int[vertices];
        for (int i = 0; i < vertices; i++)
            position[i] = -1;
    }
    ~BinaryMinHeapPQ()
    {
        delete[] heap;
        delete[] position;
    }
    BinaryMinHeapPQ(const BinaryMinHeapPQ&) = delete;
    BinaryMinHeapPQ& operator=(const BinaryMinHeapPQ&) = delete;
    bool empty() const
    {
        return size == 0;
    }
    void insert(int vertex, long long distance)
    {
        if (vertex < 0 || vertex >= vertices)
            return;
        if (position[vertex] != -1)
        {
            decreaseKey(vertex, distance);
            return;
        }
        if (size >= capacity)
            return;
        heap[size].vertex = vertex;
        heap[size].distance = distance;
        position[vertex] = size;
        size++;
        if (size > peakSize)
            peakSize = size;
        siftUp(size - 1);
    }
    void decreaseKey(int vertex, long long distance)
    {
        if (vertex < 0 || vertex >= vertices)
            return;
        int index = position[vertex];
        if (index == -1)
        {
            insert(vertex, distance);
            return;
        }
        if (distance < heap[index].distance)
        {
            heap[index].distance = distance;
            siftUp(index);
        }
    }
    PQItem extractMin()
    {
        if (empty())
            return {-1, LLONG_MAX};
        PQItem result = heap[0];
        position[result.vertex] = -1;
        size--;
        if (size > 0)
        {
            heap[0] = heap[size];
            position[heap[0].vertex] = 0;
            siftDown(0);
        }
        return result;
    }
    size_t memoryBytes() const
    {
        return sizeof(PQItem) * peakSize + sizeof(int) * vertices;
    }
};