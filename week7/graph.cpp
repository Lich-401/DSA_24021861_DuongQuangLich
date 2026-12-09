#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int graph[100][100];
int neighborCount[100];
int vertexCount = 0;
int edgeCount = 0;

// Tao graph rong co V dinh, danh so tu 0 den V - 1.
void createGraph(int V) {
    vertexCount = V;
    edgeCount = 0;
    for (int i = 0; i < V; i++) {
        neighborCount[i] = 0;
    }
}

void addEdge(int v, int w);

// Doc V, E va E cap dinh tu input.
void readGraph(istream& input) {
    int V, E;
    input >> V >> E;
    createGraph(V);

    for (int i = 0; i < E; i++) {
        int v, w;
        input >> v >> w;
        addEdge(v, w);
    }
}

// Them canh vo huong v - w.
void addEdge(int v, int w) {
    graph[v][neighborCount[v]] = w;
    neighborCount[v]++;

    graph[w][neighborCount[w]] = v;
    neighborCount[w]++;

    edgeCount++;
}

// Tra ve mang cac dinh ke voi v.
int* adj(int v) {
    return graph[v];
}

// Tra ve so dinh.
int V() {
    return vertexCount;
}

// Tra ve so canh.
int E() {
    return edgeCount;
}

// Tao chuoi mo ta graph va cac dinh ke.
string toString() {
    ostringstream output;
    output << V() << " dinh, " << E() << " canh\n";

    for (int v = 0; v < V(); v++) {
        output << v << ": ";
        int* neighbors = adj(v);
        for (int i = 0; i < neighborCount[v]; i++) {
            output << neighbors[i] << " ";
        }
        output << '\n';
    }

    return output.str();
}

int main() {
    cout << "Nhap V, E, sau do nhap E cap dinh:\n";
    readGraph(cin);

    cout << "\nGraph vua nhap:\n";
    cout << toString();

    cout << "\nCac dinh ke:\n";
    for (int v = 0; v < V(); v++) {
        int* neighbors = adj(v);
        for (int i = 0; i < neighborCount[v]; i++) {
            cout << v << " - " << neighbors[i] << '\n';
        }
    }

    return 0;
}
