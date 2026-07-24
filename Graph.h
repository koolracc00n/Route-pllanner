#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>

using namespace std;

class Graph {

private:

    unordered_map<
        string,
        vector<pair<string, double>>
    > adj;

    unordered_map<
        string,
        pair<double, double>
    > coordinates;

public:

    void addEdge(
        string u,
        string v,
        double weight
    );

    void addNode(
        string name,
        double x,
        double y
    );

    void printGraph();

    void dijkstra(
        string source,
        string destination
    );

    double heuristic(
        string a,
        string b
    );

    bool hasNode(string node);

    pair<double, vector<string>> aStar(
        string source,
        string destination
    );

    pair<double, vector<string>> findRoute(
        string source,
        string destination
    );
};

#endif