#include <iostream>
#include <vector>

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
bool cycleDFS(Graph<T>& graph, int vertex, vector<int>& state)
{
    state[vertex] = 1;

    vector<int> nextNodes = graph.neighbors(vertex);

    for (int next : nextNodes)
    {
        if (state[next] == 1)
        {
            return true;
        }

        if (state[next] == 0)
        {
            if (cycleDFS(graph, next, state))
            {
                return true;
            }
        }
    }

    state[vertex] = 2;

    return false;
}

template <typename T>
bool hasDirectedCycle(Graph<T>& aDirectedGraph)
{
    vector<int> state(aDirectedGraph.size(), 0);

    for (int i = 0; i < aDirectedGraph.size(); i++)
    {
        if (state[i] == 0)
        {
            if (cycleDFS(aDirectedGraph, i, state))
            {
                return true;
            }
        }
    }

    return false;
}

int main()
{
    Graph<int> acyclic;

    acyclic.addNode(0);
    acyclic.addNode(1);
    acyclic.addNode(2);
    acyclic.addNode(3);

    acyclic.addEdge(0, 1);
    acyclic.addEdge(1, 2);
    acyclic.addEdge(2, 3);

    Graph<int> cycleGraph;

    cycleGraph.addNode(0);
    cycleGraph.addNode(1);
    cycleGraph.addNode(2);

    cycleGraph.addEdge(0, 1);
    cycleGraph.addEdge(1, 2);
    cycleGraph.addEdge(2, 0);

    Graph<int> selfLoop;

    selfLoop.addNode(0);
    selfLoop.addNode(1);

    selfLoop.addEdge(0, 1);
    selfLoop.addEdge(1, 1);

    cout << boolalpha;

    cout << "Acyclic graph has cycle: "
        << hasDirectedCycle(acyclic) << endl;

    cout << "Directed graph has cycle: "
        << hasDirectedCycle(cycleGraph) << endl;

    cout << "Self loop graph has cycle: "
        << hasDirectedCycle(selfLoop) << endl;

    return 0;
}