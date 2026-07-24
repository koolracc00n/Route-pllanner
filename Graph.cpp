#include "Graph.h"
#include <queue>
#include <climits>
#include <cmath>
#include <algorithm>

using namespace std;

void Graph::addEdge(string u, string v, double weight) {

    // Prevent duplicate edges
    for (auto &neighbor : adj[u]) {
        if (neighbor.first == v) {
            return;
        }
    }

    adj[u].push_back({v, weight});
    adj[v].push_back({u, weight});
}

void Graph::printGraph() {

    for (auto &node : adj) {

        cout << node.first << " -> ";

        for (auto &neighbor : node.second) {
            cout << "("
                 << neighbor.first
                 << ", "
                 << neighbor.second
                 << ") ";
        }

        cout << endl;
    }
}

void Graph::dijkstra(string source, string destination) {

    unordered_map<string, double> dist;
    unordered_map<string, string> parent;

    for (auto &node : adj) {
        dist[node.first] = INT_MAX;
    }

    dist[source] = 0;

    priority_queue<
        pair<double, string>,
        vector<pair<double, string>>,
        greater<pair<double, string>>
    > pq;

    pq.push({0, source});

    while (!pq.empty()) {

        auto current = pq.top();
        pq.pop();

        double currentDist = current.first;
        string currentNode = current.second;

        if (currentNode == destination) {
            break;
        }

        for (auto &neighbor : adj[currentNode]) {

            string nextNode = neighbor.first;
            double weight = neighbor.second;

            if (dist[nextNode] > currentDist + weight) {

                dist[nextNode] = currentDist + weight;

                parent[nextNode] = currentNode;

                pq.push({dist[nextNode], nextNode});
            }
        }
    }

    cout << "\nShortest path from "
         << source
         << " to "
         << destination
         << ":\n";

    if (dist[destination] == INT_MAX) {
        cout << "No path exists.\n";
        return;
    }

    cout << "Distance: "
         << dist[destination]
         << endl;

    cout << "Path: ";

    vector<string> path;
    string node = destination;

    while (node != source) {

        path.push_back(node);

        if (parent.find(node) == parent.end()) {
            cout << "Invalid path.\n";
            return;
        }

        node = parent[node];
    }

    path.push_back(source);

    for (int i = path.size() - 1; i >= 0; i--) {

        cout << path[i];

        if (i != 0)
            cout << " -> ";
    }

    cout << endl;
}

pair<double, vector<string>> Graph::aStar(
    string source,
    string destination
) {

    unordered_map<string, double> gScore;
    unordered_map<string, string> parent;
    unordered_set<string> visited;

    for (auto &node : adj) {
        gScore[node.first] = INT_MAX;
    }

    gScore[source] = 0;

    priority_queue<
        pair<double, string>,
        vector<pair<double, string>>,
        greater<pair<double, string>>
    > pq;

    pq.push({0, source});

    while (!pq.empty()) {

        auto current = pq.top();
        pq.pop();

        string currentNode = current.second;

        if (visited.count(currentNode)) {
            continue;
        }

        visited.insert(currentNode);

        if (currentNode == destination) {
            break;
        }

        for (auto &neighbor : adj[currentNode]) {

            string nextNode = neighbor.first;
            double weight = neighbor.second;

            double tentative =
                gScore[currentNode] + weight;

            if (tentative < gScore[nextNode]) {

                gScore[nextNode] = tentative;

                parent[nextNode] = currentNode;

                double fScore =
                    tentative +
                    heuristic(nextNode, destination);

                pq.push({fScore, nextNode});
            }
        }
    }

    if (gScore[destination] == INT_MAX) {
        return {INT_MAX, {}};
    }

    vector<string> path;

    string node = destination;

    while (true) {

        path.push_back(node);

        if (node == source)
            break;

        if (parent.find(node) == parent.end()) {
            return {INT_MAX, {}};
        }

        node = parent[node];
    }

    reverse(path.begin(), path.end());

    return {gScore[destination], path};
}

void Graph::addNode(
    string name,
    double x,
    double y
) {

    coordinates[name] = {x, y};
}

double Graph::heuristic(
    string a,
    string b
) {

    double x1 = coordinates[a].first;
    double y1 = coordinates[a].second;

    double x2 = coordinates[b].first;
    double y2 = coordinates[b].second;

    return sqrt(
        (x1 - x2) * (x1 - x2) +
        (y1 - y2) * (y1 - y2)
    );
}

bool Graph::hasNode(string node) {

    return coordinates.find(node)
           != coordinates.end();
}

pair<double, vector<string>> Graph::findRoute(
    string source,
    string destination
) {

    if (!hasNode(source) ||
        !hasNode(destination)) {

        return {INT_MAX, {}};
    }

    if (source == destination) {
        return {0, {source}};
    }

    return aStar(source, destination);
}