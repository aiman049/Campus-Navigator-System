
#pragma once

#include "Graph.h"
#include <string>
using namespace std;

bool generateUniversityDataset(
    Graph*& graph,
    int vertices = 50000,
    int roads = 60000
);

bool exportDataset(
    const Graph& graph,
    const string& folder
);

void displayLocations(const Graph& graph);

void browseByCategory(const Graph& graph);

int findLocation(const Graph& graph,const string& keyword);
void printColumns(const Graph& graph, const int* ids, int total, const string& title);
int searchLocations(const Graph& graph, const string& keyword, int* out);
bool importDataset(Graph*& graph, const string& folder);