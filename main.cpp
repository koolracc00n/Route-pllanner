#include "Graph.h"
#include <climits>

int main() {

    Graph g;

    int n;
    cin >> n;

    for(int i = 0; i < n; i++) {

        string name;
        double x, y;

        cin >> name >> x >> y;

        g.addNode(name, x, y);
    }

    int e;
    cin >> e;

    for(int i = 0; i < e; i++) {

        string u, v;
        double w;

        cin >> u >> v >> w;

        g.addEdge(u, v, w);
    }

    string source, destination;

    cin >> source >> destination;

    auto result =
        g.findRoute(source, destination);

    if(result.first == INT_MAX) {

        cout << "No route";

        return 0;
    }

    for(auto node : result.second) {
        cout << node << " ";
    }

    return 0;
}