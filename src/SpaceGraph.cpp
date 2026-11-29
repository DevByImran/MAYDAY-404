#include "SpaceGraph.h"
#include <iomanip>

using namespace std;

SpaceGraph::SpaceGraph() : sectorCount(0) {
    for (int i = 0; i < MAX_SECTORS; ++i) {
        adjList[i] = nullptr;
        for (int j = 0; j < MAX_SECTORS; ++j) {
            adjMatrix[i][j] = GRAPH_INF;
        }
    }
}

SpaceGraph::~SpaceGraph() {
    clearAdjList();
}

void SpaceGraph::clearAdjList() {
    for (int i = 0; i < MAX_SECTORS; ++i) {
        GraphEdgeNode* curr = adjList[i];
        while (curr != nullptr) {
            GraphEdgeNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        adjList[i] = nullptr;
    }
}

int SpaceGraph::addSector(const string& name, bool isRunway, const string& desc) {
    if (name.empty() || sectorCount >= MAX_SECTORS) return -1;

    // Check if sector already exists
    int existing = getSectorIndex(name);
    if (existing != -1) return existing;

    int newIdx = sectorCount++;
    sectors[newIdx] = SectorInfo(name, isRunway, desc);
    adjList[newIdx] = nullptr;
    for (int j = 0; j < MAX_SECTORS; ++j) {
        adjMatrix[newIdx][j] = GRAPH_INF;
        adjMatrix[j][newIdx] = GRAPH_INF;
    }
    return newIdx;
}

int SpaceGraph::getSectorIndex(const string& name) const {
    for (int i = 0; i < sectorCount; ++i) {
        if (sectors[i].name == name) {
            return i;
        }
    }
    return -1;
}

string SpaceGraph::getSectorName(int index) const {
    if (index >= 0 && index < sectorCount) {
        return sectors[index].name;
    }
    return "";
}

bool SpaceGraph::isRunway(int index) const {
    if (index >= 0 && index < sectorCount) {
        return sectors[index].isRunway;
    }
    return false;
}

bool SpaceGraph::addCorridor(const string& fromSector, const string& toSector, int weight) {
    int u = getSectorIndex(fromSector);
    int v = getSectorIndex(toSector);
    if (u == -1 || v == -1 || weight <= 0) return false;

    // Synchronize Adjacency Matrix
    adjMatrix[u][v] = weight;
    adjMatrix[v][u] = weight;

    
    bool foundV = false;
    for (GraphEdgeNode* curr = adjList[u]; curr != nullptr; curr = curr->next) {
        if (curr->destIndex == v) {
            curr->weight = weight;
            foundV = true;
            break;
        }
    }
    if (!foundV) {
        adjList[u] = new GraphEdgeNode(v, weight, adjList[u]);
    }

    // Add u to v's list if not already present
    bool foundU = false;
    for (GraphEdgeNode* curr = adjList[v]; curr != nullptr; curr = curr->next) {
        if (curr->destIndex == u) {
            curr->weight = weight;
            foundU = true;
            break;
        }
    }
    if (!foundU) {
        adjList[v] = new GraphEdgeNode(u, weight, adjList[v]);
    }

    return true;
}

bool SpaceGraph::removeCorridor(const string& fromSector, const string& toSector) {
    int u = getSectorIndex(fromSector);
    int v = getSectorIndex(toSector);
    if (u == -1 || v == -1) return false;

    // Update Adjacency Matrix
    adjMatrix[u][v] = GRAPH_INF;
    adjMatrix[v][u] = GRAPH_INF;

    // Update Adjacency List for u
    GraphEdgeNode* curr = adjList[u];
    GraphEdgeNode* prev = nullptr;
    while (curr != nullptr) {
        if (curr->destIndex == v) {
            if (prev == nullptr) {
                adjList[u] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    // Update Adjacency List for v
    curr = adjList[v];
    prev = nullptr;
    while (curr != nullptr) {
        if (curr->destIndex == u) {
            if (prev == nullptr) {
                adjList[v] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    return true;
}

bool SpaceGraph::restoreCorridor(const string& fromSector, const string& toSector, int weight) {
    return addCorridor(fromSector, toSector, weight);
}

int SpaceGraph::getWeight(int u, int v) const {
    if (u >= 0 && u < sectorCount && v >= 0 && v < sectorCount) {
        return adjMatrix[u][v];
    }
    return GRAPH_INF;
}

int SpaceGraph::getWeight(const string& fromSector, const string& toSector) const {
    int u = getSectorIndex(fromSector);
    int v = getSectorIndex(toSector);
    return getWeight(u, v);
}

void SpaceGraph::displayAdjacencyList() const {
    cout << "\n================================================================================\n";
    cout << "             AIRSPACE NETWORK - ADJACENCY LIST REPRESENTATION                   \n";
    cout << "================================================================================\n";
    for (int i = 0; i < sectorCount; ++i) {
        cout << "[" << i << "] " << left << setw(18) << sectors[i].name
             << (sectors[i].isRunway ? "(Runway)" : "(Sector)") << " -> ";
        GraphEdgeNode* curr = adjList[i];
        if (curr == nullptr) {
            cout << "(Isolated / No Corridors)";
        }
        while (curr != nullptr) {
            cout << sectors[curr->destIndex].name << " [wt:" << curr->weight << "]";
            if (curr->next != nullptr) cout << " -> ";
            curr = curr->next;
        }
        cout << "\n";
    }
    cout << "================================================================================\n\n";
}

void SpaceGraph::displayAdjacencyMatrix() const {
    cout << "\n================================================================================\n";
    cout << "             AIRSPACE NETWORK - ADJACENCY MATRIX REPRESENTATION                 \n";
    cout << "================================================================================\n";
    cout << "     ";
    for (int i = 0; i < sectorCount; ++i) {
        cout << setw(5) << i;
    }
    cout << "\n     ";
    for (int i = 0; i < sectorCount; ++i) {
        cout << "-----";
    }
    cout << "\n";

    for (int i = 0; i < sectorCount; ++i) {
        cout << "[" << setw(2) << i << "] ";
        for (int j = 0; j < sectorCount; ++j) {
            if (adjMatrix[i][j] == GRAPH_INF) {
                cout << setw(5) << "--";
            } else {
                cout << setw(5) << adjMatrix[i][j];
            }
        }
        cout << "  " << sectors[i].name << (sectors[i].isRunway ? " (R)" : "") << "\n";
    }
    cout << "================================================================================\n\n";
}

void SpaceGraph::displayAirspaceSummary() const {
    cout << "\n--- Airspace Sector Directory ---\n";
    for (int i = 0; i < sectorCount; ++i) {
        cout << "[" << i << "] " << left << setw(18) << sectors[i].name
             << (sectors[i].isRunway ? "Type: Runway  | " : "Type: Sector  | ")
             << sectors[i].description << "\n";
    }
}

void SpaceGraph::initializeDefaultAirspace() {
    clearAdjList();
    sectorCount = 0;

    // Sectors
    addSector("Control Tower", false, "Central Air Traffic Control Hub");
    addSector("Air Segment", false, "North Sector High Altitude Zone");
    addSector("Cache Fly", false, "East Sector Radar Vector Zone");
    addSector("Syntax Sector", false, "West Sector Mountain Approach Zone");
    addSector("Alpha Tree", false, "South Sector Coastal Vectoring Zone");
    addSector("Restricted Zone", false, "High Security Military Airspace (Restricted)");

    // Runways
    addSector("Runway 12", true, "West Emergency Runway (Rapid Arrestor Gear)");
    addSector("Runway 04", true, "East Commercial High-Traffic Runway");
    addSector("Runway 17", true, "South Standard Runway");
    addSector("Runway 09", true, "North Low-Traffic Commuter Runway");

    // Corridors
    addCorridor("Control Tower", "Air Segment", 3);
    addCorridor("Control Tower", "Cache Fly", 4);
    addCorridor("Control Tower", "Syntax Sector", 3);
    addCorridor("Control Tower", "Alpha Tree", 5);

    addCorridor("Air Segment", "Runway 09", 2);
    addCorridor("Air Segment", "Syntax Sector", 4);
    addCorridor("Air Segment", "Cache Fly", 5);

    addCorridor("Cache Fly", "Runway 04", 2);

    addCorridor("Syntax Sector", "Runway 12", 3);
    addCorridor("Syntax Sector", "Alpha Tree", 6);

    addCorridor("Alpha Tree", "Runway 17", 2);
    addCorridor("Alpha Tree", "Restricted Zone", 7);
}
