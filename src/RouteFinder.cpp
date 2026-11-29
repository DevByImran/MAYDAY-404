#include "RouteFinder.h"
#include <iomanip>

using namespace std;



void DijkstraMinHeap::heapifyUp(int idx) {
    while (idx > 0) {
        int p = (idx - 1) / 2;
        if (heapArray[idx].dist < heapArray[p].dist) {
            DijkstraHeapNode temp = heapArray[idx];
            heapArray[idx] = heapArray[p];
            heapArray[p] = temp;
            idx = p;
        } else {
            break;
        }
    }
}

void DijkstraMinHeap::heapifyDown(int idx) {
    while (true) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;

        if (left < size && heapArray[left].dist < heapArray[smallest].dist) {
            smallest = left;
        }
        if (right < size && heapArray[right].dist < heapArray[smallest].dist) {
            smallest = right;
        }

        if (smallest != idx) {
            DijkstraHeapNode temp = heapArray[idx];
            heapArray[idx] = heapArray[smallest];
            heapArray[smallest] = temp;
            idx = smallest;
        } else {
            break;
        }
    }
}

void DijkstraMinHeap::push(int v, int d) {
    if (size >= MAX_SECTORS * 4) return;
    heapArray[size] = DijkstraHeapNode(v, d);
    heapifyUp(size);
    size++;
}

DijkstraHeapNode DijkstraMinHeap::pop() {
    if (size == 0) return DijkstraHeapNode(-1, -1);
    DijkstraHeapNode topNode = heapArray[0];
    heapArray[0] = heapArray[size - 1];
    size--;
    if (size > 0) {
        heapifyDown(0);
    }
    return topNode;
}



RouteFinder::RouteFinder(const SpaceGraph* g) : graph(g) {}
RouteFinder::~RouteFinder() {}

RouteResult RouteFinder::findFastestRoute(const string& sourceSector, const string& destinationRunway) const {
    RouteResult res;
    if (graph == nullptr) return res;

    int src = graph->getSectorIndex(sourceSector);
    int dest = graph->getSectorIndex(destinationRunway);
    if (src == -1 || dest == -1) return res;

    int n = graph->getSectorCount();
    const int INF = 1000000000;
    int dist[MAX_SECTORS];
    int parent[MAX_SECTORS];
    bool visited[MAX_SECTORS] = {false};

    for (int i = 0; i < n; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }

    DijkstraMinHeap pq;
    dist[src] = 0;
    pq.push(src, 0);

    while (!pq.isEmpty()) {
        DijkstraHeapNode topNode = pq.pop();
        int u = topNode.vertex;
        int d = topNode.dist;

        if (u == -1 || visited[u]) continue;
        if (d > dist[u]) continue;
        visited[u] = true;

        if (u == dest) break;

        for (int v = 0; v < n; ++v) {
            int weight = graph->getWeight(u, v);
            if (weight != GRAPH_INF && !visited[v]) {
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push(v, dist[v]);
                }
            }
        }
    }

    if (dist[dest] == INF) {
        res.reachable = false;
        res.totalCost = -1;
        res.pathLength = 0;
        return res;
    }

    res.reachable = true;
    res.totalCost = dist[dest];

    // Reconstruct path from parent pointers
    int tempPath[MAX_ROUTE_HOPS];
    int count = 0;
    int curr = dest;
    while (curr != -1 && count < MAX_ROUTE_HOPS) {
        tempPath[count++] = curr;
        if (curr == src) break;
        curr = parent[curr];
    }

    // Reverse path so it goes from src -> dest
    res.pathLength = count;
    for (int i = 0; i < count; ++i) {
        res.path[i] = graph->getSectorName(tempPath[count - 1 - i]);
    }

    return res;
}

void RouteFinder::printRoute(const RouteResult& res) const {
    if (!res.reachable) {
        cout << "[ATC Route Finder] No valid corridor path found to destination.\n";
        return;
    }
    cout << "Path: ";
    for (int i = 0; i < res.pathLength; ++i) {
        cout << res.path[i];
        if (i < res.pathLength - 1) cout << " ===> ";
    }
    cout << "\nTotal Travel Time: " << res.totalCost << " ticks (simulated minutes: "
         << (res.totalCost * 30.0 / 60.0) << " mins)\n";
    cout << "Total Corridor Hops: " << (res.pathLength - 1) << "\n";
}

void RouteFinder::runDemonstrations(SpaceGraph& mutableGraph) const {
    cout << "\n================================================================================\n";
    cout << "             MODULE 8 DEMONSTRATIONS: FASTEST INTERCEPT ROUTES                  \n";
    cout << "================================================================================\n";

    // Demo 1: Fastest route from Alpha Tree to Runway 12
    cout << "[DEMO 1] Fastest route from Alpha Tree to Runway 12:\n";
    RouteResult r1 = findFastestRoute("Alpha Tree", "Runway 12");
    printRoute(r1);
    cout << "--------------------------------------------------------------------------------\n";

    // Demo 2: Fastest route from Restricted Zone to Runway 12 (Emergency Runway)
    cout << "[DEMO 2] Fastest route from Restricted Zone to Runway 12 (Emergency Runway):\n";
    RouteResult r2 = findFastestRoute("Restricted Zone", "Runway 12");
    printRoute(r2);
    cout << "--------------------------------------------------------------------------------\n";

    // Demo 3: Dynamic reroute after Cyber Alert disables corridor Syntax Sector <-> Runway 12
    cout << "[DEMO 3] Simulating CYBER ALERT: Disabling corridor between Syntax Sector and Runway 12...\n";
    mutableGraph.removeCorridor("Syntax Sector", "Runway 12");
    cout << "Adjacency matrix edge updated to GRAPH_INF.\n";
    cout << "Re-running Dijkstra for Alpha Tree to Runway 12 under cyber threat:\n";
    RouteResult r3 = findFastestRoute("Alpha Tree", "Runway 12");
    printRoute(r3);

    // Restore corridor
    mutableGraph.restoreCorridor("Syntax Sector", "Runway 12", 3);
    cout << "[Restoration] Corridor Syntax Sector <-> Runway 12 restored.\n";
    cout << "================================================================================\n\n";
}
