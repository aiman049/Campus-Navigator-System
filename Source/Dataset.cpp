#include "../Include/Dataset.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>
#include <cstdlib>
using namespace std;
static string lowerText(const string& text)
{
    string result = text;
    for (char& ch : result)
        ch = (char)tolower((unsigned char)ch);
    return result;
}
static string trimText(const string& text)
{
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}
static bool containsWholeWord(const string& text,const string& keyword)
{
    size_t position = text.find(keyword);
    while (position != string::npos)
    {
        bool leftBoundary = position == 0 || !isalnum((unsigned char)text[position - 1]);
        size_t after = position + keyword.length();
        bool rightBoundary = after >= text.length() || !isalnum((unsigned char)text[after]);
        if (leftBoundary && rightBoundary)
            return true;
        position = text.find(keyword, position + 1);
    }
    return false;
}
static string csvText(const string& text)
{
    string result = "\"";
    for (char ch : text)
    {
        if (ch == '"')
            result += "\"\"";
        else if (ch != '\n' && ch != '\r')
            result += ch;
    }
    result += "\"";
    return result;
}
static const int DEPT_COUNT = 25;
static const int HOSTELS = 24;
static const int BOYS_HOSTELS = 14;
static const int FLOOR_ROOMS = 40;
static const string DEPT_NAMES[DEPT_COUNT] =
{
    "Artificial Intelligence", "Computer Science", "Software Engineering","Data Science", "Cyber Security", "Electrical Engineering",
    "Electronic Engineering", "Mechanical Engineering", "Aerospace Engineering","Avionics Engineering", "Space Science", "Materials Science",
    "Civil Engineering", "Chemical Engineering", "Industrial Engineering","Mathematics", "Physics", "Chemistry", "Management Sciences",
    "Humanities", "Biotechnology", "Environmental Sciences","Telecommunication Engineering", "Mechatronics Engineering","Remote Sensing and GIS"
};
static const string COMMON_NAMES[] =
{
    "Main Gate", "Main Administration Office", "Central Library","Student Cafeteria", "University Auditorium", "Main Reception",
    "Finance Office", "Admissions Office", "Examination Office","Student Affairs Office", "Medical Centre", "Sports Complex", "Mosque",
    "Central Parking", "Computer Centre", "Guest House", "Faculty Lounge","Conference Hall", "Transport Office", "Security Office",
    "Vice Chancellor Office", "Pro Vice Chancellor Office", "Registrar Office", "Treasurer Office", "Dean Engineering Office", "Dean Sciences Office",
    "IT Office", "Main Cafe", "Canteen", "Mess", "Portal Cafe", "Seminar Hall A", "Seminar Hall B", "Seminar Hall C", "Bank Branch", "Post Office", "Faculty Residence Office", "Planning and Development Office"
};
static const int COMMON_COUNT = sizeof(COMMON_NAMES) / sizeof(COMMON_NAMES[0]);
static const char* GROUP_NAME[6] =
{ "Department Office", "Laboratory Room", "Faculty Office", "Classroom", "Research Room", "Seminar Room" };
static const char* GROUP_CATEGORY[6] =
{ "Department Facility", "Laboratory", "Faculty Office", "Classroom", "Laboratory", "Department Facility" };
static int deptOffice(int d, int r)
{
    return COMMON_COUNT + (r - 1) * DEPT_COUNT * 6 + d * 6;
}
bool generateUniversityDataset(Graph*& graph, int vertices, int roads)
{
    if (vertices < 2000 || roads < vertices - 1)
        return false;
    int extraRoads = roads - (vertices - 1);
    delete graph;
    graph = new Graph(vertices);
    int roundSize = DEPT_COUNT * 6;
    int rounds = (int)(((long long)(vertices - COMMON_COUNT) * 55 / 100) / roundSize);
    int hostelStart = COMMON_COUNT + rounds * roundSize;
    int hostelRooms = vertices - hostelStart;
    int perHostel = (hostelRooms + HOSTELS - 1) / HOSTELS;
    for (int i = 0; i < vertices; i++)
    {
        string name, category, building;
        if (i < COMMON_COUNT)
        {
            name = COMMON_NAMES[i];
            building = "Central Campus";
            category = (name.find("Office") != string::npos) ? "Administration" : "Student Facility";
        }
        else if (i < hostelStart)
        {
            int local = i - COMMON_COUNT;
            int d = (local / 6) % DEPT_COUNT;
            int group = local % 6;
            int r = local / roundSize + 1;
            name = DEPT_NAMES[d] + " " + GROUP_NAME[group] + " " + to_string(r);
            if (group == 0 && r == 1)
                name = DEPT_NAMES[d] + " HOD Office";
            category = GROUP_CATEGORY[group];
            building = DEPT_NAMES[d] + " Block";
        }
        else
        {
            int local = i - hostelStart;
            int h = local / perHostel;
            int k = local % perHostel;
            bool boys = h < BOYS_HOSTELS;
            int number = boys ? h + 1 : h - BOYS_HOSTELS + 1;
            building = string(boys ? "Boys" : "Girls") + " Hostel " + (number < 10 ? "0" : "") + to_string(number);
            if (k == 0)
            {
                name = building + " Office";
                category = "Hostel Facility";
            }
            else
            {
                char wing = (char)('A' + (k - 1) / 200);
                int floor = ((k - 1) % 200) / FLOOR_ROOMS + 1;
                int room = floor * 100 + (k - 1) % FLOOR_ROOMS + 1;
                name = building + " Wing " + wing + " Room " + to_string(room);
                category = boys ? "Boys Hostel Room" : "Girls Hostel Room";
            }
        }
        graph->setLocation(i, name, category, building);
    }
    for (int i = 1; i < COMMON_COUNT; i++)
        graph->addUndirectedEdge(0, i, 70 + ((i * 17) % 140));
    for (int d = 0; d < DEPT_COUNT; d++)
        graph->addUndirectedEdge(0, deptOffice(d, 1), 180 + d * 8);
    for (int i = COMMON_COUNT; i < hostelStart; i++)
    {
        int local = i - COMMON_COUNT;
        int d = (local / 6) % DEPT_COUNT;
        int group = local % 6;
        int r = local / roundSize + 1;
        if (group == 0)
        {
            if (r > 1)
                graph->addUndirectedEdge(i, deptOffice(d, 1), 110 + (r % 8) * 15);
        }
        else
            graph->addUndirectedEdge(i, deptOffice(d, r), 25 + group * 8);
    }
    for (int i = hostelStart; i < vertices; i++)
    {
        int local = i - hostelStart;
        int h = local / perHostel;
        int k = local % perHostel;
        int hub = hostelStart + h * perHostel;
        if (k == 0)
        {
            graph->addUndirectedEdge(0, i, 450 + h * 30);
            continue;
        }
        int floorFirst = k - ((k - 1) % FLOOR_ROOMS);
        if (k == floorFirst)
            graph->addUndirectedEdge(i, hub, 15 + (((k - 1) % 200) / FLOOR_ROOMS) * 5);
        else
            graph->addUndirectedEdge(i, hub + floorFirst, 4 + k % 7);
    }
    int deptQuota = extraRoads / 2;
    int hostelQuota = extraRoads - deptQuota;
    int added = 0;
    for (int r = 1; r <= rounds && added < deptQuota; r++)
    {
        for (int d = 0; d < DEPT_COUNT && added < deptQuota; d++)
        {
            int a = deptOffice(d, r);
            if (d + 1 < DEPT_COUNT &&
                graph->addUndirectedEdge(a, deptOffice(d + 1, r), 60 + ((r + d) % 5) * 10))
                added++;
            if (r >= 2 && r < rounds && added < deptQuota &&
                graph->addUndirectedEdge(a, deptOffice(d, r + 1), 90 + (d % 4) * 10))
                added++;
        }
    }
    int hostelAdded = 0;
    for (int h = 0; h + 1 < HOSTELS && hostelAdded < hostelQuota; h++)
    {
        if (h + 1 == BOYS_HOSTELS)
            continue;
        if (graph->addUndirectedEdge(hostelStart + h * perHostel, hostelStart + (h + 1) * perHostel, 120))
            hostelAdded++;
    }
    int stride = (hostelRooms * 9 / 10) / (hostelQuota > 0 ? hostelQuota : 1);
    if (stride < 1) stride = 1;
    for (int pass = 0; pass < 2; pass++)
    {
        for (int i = hostelStart; i + 1 < vertices && hostelAdded < hostelQuota; i++)
        {
            int local = i - hostelStart;
            int k = local % perHostel;
            if (k == 0 || k + 1 >= perHostel)
                continue;
            int floorFirst = k - ((k - 1) % FLOOR_ROOMS);
            if (k == floorFirst || (k - 1) % FLOOR_ROOMS == FLOOR_ROOMS - 1)
                continue;
            if ((pass == 0) != (local % stride == 0))
                continue;
            if (graph->addUndirectedEdge(i, i + 1, 3 + k % 4))
                hostelAdded++;
        }
    }
    return graph->getVertexCount() == vertices &&
           graph->getEdgeCount() == roads;
}
void printColumns(const Graph& graph, const int* ids, int total, const string& title)
{
    int cols = 2;
    const int rows = 20;
    int page = 0;
    while (true)
    {
        int perPage = cols * rows;
        int pages = (total + perPage - 1) / perPage;
        if (pages < 1) pages = 1;
        if (page >= pages) page = pages - 1;
        int nameWidth = (118 - (cols - 1) * 3) / cols - 7;
        cout << "\n=== " << title << " | " << total << " items | page " << page + 1 << " of " << pages << " | " << cols << " columns ===\n";
        for (int r = 0; r < rows; r++)
        {
            if (page * perPage + r >= total) break;
            for (int c = 0; c < cols; c++)
            {
                int index = page * perPage + c * rows + r;
                if (index >= total) break;
                int id = (ids != nullptr) ? ids[index] : index;
                string name = graph.getLocation(id).name;
                if ((int)name.length() > nameWidth)
                    name = name.substr(0, nameWidth);
                if (c > 0) cout << " | ";
                cout << right << setw(6) << id << " " << left << setw(nameWidth) << name;
            }
            cout << "\n";
        }
        cout << "[N]ext [P]revious [G]oto page [C]olumns(2-4) [E]xit: ";
        string command;
        if (!getline(cin, command)) return;
        command = lowerText(trimText(command));
        char ch = command.empty() ? 'n' : command[0];
        if (ch == 'e' || ch == 'q') return;
        else if (ch == 'p') { if (page > 0) page--; }
        else if (ch == 'g')
        {
            cout << "Page number (1-" << pages << "): ";
            string s; getline(cin, s);
            int p = atoi(s.c_str());
            if (p >= 1 && p <= pages) page = p - 1;
        }
        else if (ch == 'c')
        {
            cout << "Columns (2-4): ";
            string s; getline(cin, s);
            int c = atoi(s.c_str());
            if (c >= 2 && c <= 4) { cols = c; page = 0; }
        }
        else if (page < pages - 1) page++;
        else cout << "(last page)\n";
    }
}
void displayLocations(const Graph& graph)
{
    printColumns(graph, nullptr, graph.getVertexCount(), "All locations");
}
void browseByCategory(const Graph& graph)
{
    const string categories[] =
    {
        "Classroom", "Laboratory", "Faculty Office", "Department Facility","Student Facility", "Administration", "Boys Hostel Room","Girls Hostel Room", "Hostel Facility"
    };
    const int categoryCount = sizeof(categories) / sizeof(categories[0]);
    cout << "\n========== LOCATION CATEGORIES ==========\n";
    for (int i = 0; i < categoryCount; i++)
        cout << i + 1 << ". " << categories[i] << "\n";

    cout << "\nEnter category number: ";
    string input;
    getline(cin, input);
    int choice = atoi(input.c_str());
    if (choice < 1 || choice > categoryCount)
    {
        cout << "Invalid category.\n";
        return;
    }
    string selected = categories[choice - 1];
    int* ids = new int[graph.getVertexCount()];
    int total = 0;
    for (int i = 0; i < graph.getVertexCount(); i++)
        if (graph.getLocation(i).category == selected)
            ids[total++] = i;

    if (total == 0) cout << "\nNo locations found in this category.\n";
    else printColumns(graph, ids, total, selected);

    delete[] ids;
}
int findLocation(
    const Graph& graph,
    const string& keyword)
{
    string searchText = lowerText(trimText(keyword));
    if (searchText.empty())
        return -1;
    bool isNumber = true;
    for (char ch : searchText)
    {
        if (!isdigit((unsigned char)ch))
        {
            isNumber = false;
            break;
        }
    }
    if (isNumber)
    {
        long long id = 0;
        for (char ch : searchText)
        {
            id = id * 10 + (ch - '0');

            if (id >= graph.getVertexCount())
                return -1;
        }
        return (int)id;
    }
    // Common abbreviations.
    if (searchText == "ai")
        searchText = "artificial intelligence";
    else if (searchText == "cs")
        searchText = "computer science";
    // First pass: exact name match.
    for (int i = 0; i < graph.getVertexCount(); i++)
    {
        string name = lowerText(graph.getLocation(i).name);
        if (name == searchText)
            return i;
    }
    // Second pass: whole-word or phrase matching.
    for (int i = 0; i < graph.getVertexCount(); i++)
    {
        const Location& location = graph.getLocation(i);
        string name = lowerText(location.name);
        string category = lowerText(location.category);
        string building = lowerText(location.building);
        if (containsWholeWord(name, searchText) || containsWholeWord(category, searchText) || containsWholeWord(building, searchText))
        {
            return i;
        }
    }
    return -1;
}
// All words must appear in the name. Returns match count; out[] needs vertexCount slots.
int searchLocations(const Graph& graph, const string& keyword, int* out)
{
    string text = lowerText(trimText(keyword));
    int found = 0;
    for (int i = 0; i < graph.getVertexCount(); i++)
    {
        string name = lowerText(graph.getLocation(i).name);
        bool all = true;
        size_t pos = 0;
        while (pos < text.length())
        {
            size_t end = text.find(' ', pos);
            if (end == string::npos) end = text.length();
            string word = text.substr(pos, end - pos);
            if (!word.empty() && name.find(word) == string::npos)
            {
                all = false;
                break;
            }
            pos = end + 1;
        }
        if (all) out[found++] = i;
    }
    return found;
}
bool exportDataset(const Graph& graph, const string& folder)
{
    string locationsPath = folder + "/locations.csv";
    string roadsPath = folder + "/roads.csv";
    ofstream locationFile(locationsPath);
    if (!locationFile)
    {
        cout << "Could not create locations.csv\n";
        return false;
    }
    locationFile << "ID,Name,Category,Building\n";
    for (int i = 0; i < graph.getVertexCount(); i++)
    {
        const Location& loc = graph.getLocation(i);
        locationFile << loc.id << ","<< csvText(loc.name) << ","<< csvText(loc.category) << ","<< csvText(loc.building) << "\n";
    }
    locationFile.close();
    ofstream roadFile(roadsPath);
    if (!roadFile)
    {
        cout << "Could not create roads.csv\n";
        return false;
    }
    roadFile << "Source,Destination,Distance\n";
    for (int i = 0; i < graph.getVertexCount(); i++)
    {
        EdgeNode* current = graph.getAdjacency(i);
        while (current != nullptr)
        {
            // Export each undirected road only once.
            if (i < current->to)
            {
                roadFile<< i << ","<< current->to << ","<< current->distance << "\n";
            }

            current = current->next;
        }
    }
    roadFile.close();
    cout << "\nDataset exported successfully!\n";
    cout << "Files: " << locationsPath << " and " << roadsPath << "\n";
    return true;
}
// IMPORT DATASET FROM CSV
static int parseCsvLine(const string& line, string* fields, int maxFields)
{
    int count = 0;
    string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); i++)
    {
        char ch = line[i];
        if (inQuotes)
        {
            if (ch == '"')
            {
                if (i + 1 < line.size() && line[i + 1] == '"')
                {
                    current += '"';
                    i++;
                }
                else
                    inQuotes = false;
            }
            else
                current += ch;
        }
        else
        {
            if (ch == '"')
                inQuotes = true;
            else if (ch == ',')
            {
                if (count < maxFields)
                    fields[count] = current;
                count++;
                current.clear();
            }
            else if (ch != '\r')
                current += ch;
        }
    }
    if (count < maxFields)
        fields[count] = current;
    count++;
    return count;
}
bool importDataset(Graph*& graph, const string& folder)
{
    ifstream locationFile(folder + "/locations.csv");
    ifstream roadFile(folder + "/roads.csv");
    if (!locationFile || !roadFile)
    {
        cout << "Could not open locations.csv / roads.csv in '" << folder << "'. Export the dataset first (option 7).\n";
        return false;
    }
    string line;
    int count = 0;
    getline(locationFile, line);                    // header
    while (getline(locationFile, line))
        if (!trimText(line).empty())
            count++;
    if (count <= 0)
    {
        cout << "locations.csv has no records.\n";
        return false;
    }
    locationFile.clear();
    locationFile.seekg(0);
    getline(locationFile, line);                    // header again
    Graph* loaded = new Graph(count);
    string fields[4];
    while (getline(locationFile, line))
    {
        if (trimText(line).empty())
            continue;
        int n = parseCsvLine(line, fields, 4);
        int id = atoi(fields[0].c_str());
        if (n < 4 || !loaded->setLocation(id, fields[1], fields[2], fields[3]))
        {
            cout << "Invalid row in locations.csv: " << line << "\n";
            delete loaded;
            return false;
        }
    }
    getline(roadFile, line);                        // header
    int skipped = 0;
    while (getline(roadFile, line))
    {
        if (trimText(line).empty())
            continue;
        int n = parseCsvLine(line, fields, 4);
        if (n < 3 || !loaded->addUndirectedEdge(atoi(fields[0].c_str()),atoi(fields[1].c_str()),atoi(fields[2].c_str())))
        {
            skipped++;
        }
    }
    if (skipped > 0)
        cout << "Warning: " << skipped << " invalid road rows skipped.\n";
    delete graph;
    graph = loaded;
    cout << "Imported " << graph->getVertexCount() << " locations and " << graph->getEdgeCount() << " roads.\n";
    return true;
}