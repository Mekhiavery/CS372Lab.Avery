#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <stdexcept>

using namespace std;

template <typename T>
class Graph
{
private:
    vector<T> nodes;
    vector<vector<int>> edges;

public:
    void addNode(T value)
    {
        nodes.push_back(value);
        edges.push_back(vector<int>());
    }

    void addEdge(int from, int to)
    {
        edges[from].push_back(to);
    }

    vector<int> neighbors(int vertex) const
    {
        return edges[vertex];
    }

    int size() const
    {
        return static_cast<int>(nodes.size());
    }
};

template <typename T>
vector<int> shortestPath(Graph<T>& aGraph, int start, int destination)
{
    int size = aGraph.size();

    if (start < 0 || destination < 0 ||
        start >= size || destination >= size)
    {
        throw out_of_range("Vertex is out of range");
    }

    if (start == destination)
    {
        return { start };
    }

    vector<bool> visited(size, false);
    vector<int> parent(size, -1);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        vector<int> nextNodes = aGraph.neighbors(current);

        for (int next : nextNodes)
        {
            if (!visited[next])
            {
                visited[next] = true;
                parent[next] = current;
                q.push(next);
            }
        }
    }

    if (!visited[destination])
    {
        return {};
    }

    vector<int> path;
    int current = destination;

    while (current != -1)
    {
        path.push_back(current);

        if (current == start)
        {
            break;
        }

        current = parent[current];
    }

    reverse(path.begin(), path.end());

    return path;
}

int main()
{
    Graph<int> graph;

    for (int i = 0; i <= 8; i++)
    {
        graph.addNode(i);
    }

    graph.addEdge(0, 3);
    graph.addEdge(3, 7);
    graph.addEdge(7, 8);

    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 4);

    vector<int> path = shortestPath(graph, 0, 8);

    cout << "Shortest path: ";

    for (int vertex : path)
    {
        cout << vertex << " ";
    }

    cout << endl;

    return 0;
}