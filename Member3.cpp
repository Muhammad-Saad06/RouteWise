#include "Member3.h"
#include <iostream>
#include <iomanip>

using namespace std;

struct CityGraph::EdgeNode
{
    int destination;
    int distance;
    EdgeNode* next;
};

struct CityGraph::Vertex
{
    string name;
    EdgeNode* head;
};

class GraphQueue
{
private:
    int* items;
    int capacity;
    int frontIndex;
    int rearIndex;
    int itemCount;

public:
    explicit GraphQueue(int maximumSize)
    {
        capacity = maximumSize > 0 ? maximumSize : 1;
        items = new int[capacity];
        frontIndex = 0;
        rearIndex = 0;
        itemCount = 0;
    }

    ~GraphQueue()
    {
        delete[] items;
    }

    bool enqueue(int value)
    {
        if (itemCount == capacity)
        {
            return false;
        }

        items[rearIndex] = value;
        rearIndex = (rearIndex + 1) % capacity;
        itemCount++;
        return true;
    }

    bool dequeue(int& value)
    {
        if (itemCount == 0)
        {
            return false;
        }

        value = items[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        itemCount--;
        return true;
    }
};

class GraphStack
{
private:
    int* items;
    int capacity;
    int itemCount;

public:
    explicit GraphStack(int maximumSize)
    {
        capacity = maximumSize > 0 ? maximumSize : 1;
        items = new int[capacity];
        itemCount = 0;
    }

    ~GraphStack()
    {
        delete[] items;
    }

    bool push(int value)
    {
        if (itemCount == capacity)
        {
            return false;
        }

        items[itemCount] = value;
        itemCount++;
        return true;
    }

    bool pop(int& value)
    {
        if (itemCount == 0)
        {
            return false;
        }

        itemCount--;
        value = items[itemCount];
        return true;
    }
};

CityGraph::CityGraph()
{
    capacity = 4;
    vertexCount = 0;
    roadCount = 0;
    vertices = new Vertex[capacity];
    adjacencyMatrix = new int* [capacity];

    for (int row = 0; row < capacity; row++)
    {
        adjacencyMatrix[row] = new int[capacity];

        for (int column = 0; column < capacity; column++)
        {
            adjacencyMatrix[row][column] = row == column ? 0 : -1;
        }

        vertices[row].head = nullptr;
    }
}

CityGraph::~CityGraph()
{
    for (int i = 0; i < vertexCount; i++)
    {
        freeEdges(vertices[i].head);
    }

    delete[] vertices;

    for (int row = 0; row < capacity; row++)
    {
        delete[] adjacencyMatrix[row];
    }

    delete[] adjacencyMatrix;
}

void CityGraph::freeEdges(EdgeNode* edge)
{
    while (edge != nullptr)
    {
        EdgeNode* current = edge;
        edge = edge->next;
        delete current;
    }
}

void CityGraph::expandStorage()
{
    int newCapacity = capacity * 2;
    Vertex* newVertices = new Vertex[newCapacity];

    for (int i = 0; i < newCapacity; i++)
    {
        newVertices[i].head = nullptr;
    }

    for (int i = 0; i < vertexCount; i++)
    {
        newVertices[i].name = vertices[i].name;
        newVertices[i].head = vertices[i].head;
    }

    int** newMatrix = new int* [newCapacity];

    for (int row = 0; row < newCapacity; row++)
    {
        newMatrix[row] = new int[newCapacity];

        for (int column = 0; column < newCapacity; column++)
        {
            newMatrix[row][column] = row == column ? 0 : -1;
        }
    }

    for (int row = 0; row < vertexCount; row++)
    {
        for (int column = 0; column < vertexCount; column++)
        {
            newMatrix[row][column] = adjacencyMatrix[row][column];
        }
    }

    for (int row = 0; row < capacity; row++)
    {
        delete[] adjacencyMatrix[row];
    }

    delete[] adjacencyMatrix;
    delete[] vertices;
    vertices = newVertices;
    adjacencyMatrix = newMatrix;
    capacity = newCapacity;
}

int CityGraph::findLocation(const string& name) const
{
    for (int i = 0; i < vertexCount; i++)
    {
        if (vertices[i].name == name)
        {
            return i;
        }
    }

    return -1;
}

bool CityGraph::addLocation(const string& name)
{
    if (name.empty() || findLocation(name) != -1)
    {
        return false;
    }

    if (vertexCount == capacity)
    {
        expandStorage();
    }

    vertices[vertexCount].name = name;
    vertices[vertexCount].head = nullptr;

    for (int i = 0; i <= vertexCount; i++)
    {
        adjacencyMatrix[vertexCount][i] = -1;
        adjacencyMatrix[i][vertexCount] = -1;
    }

    adjacencyMatrix[vertexCount][vertexCount] = 0;
    vertexCount++;
    return true;
}

bool CityGraph::updateEdge(int source, int destination, int distance)
{
    EdgeNode* current = vertices[source].head;

    while (current != nullptr)
    {
        if (current->destination == destination)
        {
            current->distance = distance;
            return true;
        }

        current = current->next;
    }

    EdgeNode* edge = new EdgeNode;
    edge->destination = destination;
    edge->distance = distance;
    edge->next = vertices[source].head;
    vertices[source].head = edge;
    return false;
}

bool CityGraph::addRoad(const string& firstCity, const string& secondCity, int distance)
{
    int first = findLocation(firstCity);
    int second = findLocation(secondCity);

    if (first == -1 || second == -1 || first == second || distance <= 0)
    {
        return false;
    }

    bool alreadyExists = adjacencyMatrix[first][second] != -1;
    updateEdge(first, second, distance);
    updateEdge(second, first, distance);
    adjacencyMatrix[first][second] = distance;
    adjacencyMatrix[second][first] = distance;

    if (!alreadyExists)
    {
        roadCount++;
    }

    return true;
}

void CityGraph::displayNetwork() const
{
    cout << "\nCITY NETWORK - ADJACENCY LIST\n";

    if (vertexCount == 0)
    {
        cout << "No locations have been added.\n";
        return;
    }

    for (int i = 0; i < vertexCount; i++)
    {
        cout << vertices[i].name << " -> ";
        EdgeNode* current = vertices[i].head;

        if (current == nullptr)
        {
            cout << "No connected roads";
        }

        while (current != nullptr)
        {
            cout << vertices[current->destination].name << " (" << current->distance << " km)";

            if (current->next != nullptr)
            {
                cout << " -> ";
            }

            current = current->next;
        }

        cout << "\n";
    }

    cout << "\nCITY NETWORK - ADJACENCY MATRIX\n";
    cout << setw(22) << " ";

    for (int column = 0; column < vertexCount; column++)
    {
        cout << setw(18) << vertices[column].name;
    }

    cout << "\n";

    for (int row = 0; row < vertexCount; row++)
    {
        cout << setw(22) << vertices[row].name;

        for (int column = 0; column < vertexCount; column++)
        {
            if (adjacencyMatrix[row][column] == -1)
            {
                cout << setw(18) << "-";
            }
            else
            {
                cout << setw(18) << adjacencyMatrix[row][column];
            }
        }

        cout << "\n";
    }
}

bool CityGraph::breadthFirstSearch(const string& startCity, const string& destinationCity) const
{
    int start = findLocation(startCity);
    int destination = findLocation(destinationCity);

    if (start == -1 || destination == -1)
    {
        cout << "Start or destination location was not found.\n";
        return false;
    }

    bool* visited = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
    }

    GraphQueue queue(vertexCount);
    queue.enqueue(start);
    visited[start] = true;
    bool reachable = false;
    bool firstOutput = true;
    cout << "BFS traversal: ";

    int currentIndex = -1;

    while (queue.dequeue(currentIndex))
    {
        if (!firstOutput)
        {
            cout << " -> ";
        }

        cout << vertices[currentIndex].name;
        firstOutput = false;

        if (currentIndex == destination)
        {
            reachable = true;
        }

        EdgeNode* edge = vertices[currentIndex].head;

        while (edge != nullptr)
        {
            if (!visited[edge->destination])
            {
                visited[edge->destination] = true;
                queue.enqueue(edge->destination);
            }

            edge = edge->next;
        }
    }

    cout << "\n";
    cout << "Destination " << destinationCity << (reachable ? " is reachable from " : " is not reachable from ") << startCity << ".\n";
    delete[] visited;
    return reachable;
}

bool CityGraph::depthFirstSearch(const string& startCity, const string& destinationCity) const
{
    int start = findLocation(startCity);
    int destination = findLocation(destinationCity);

    if (start == -1 || destination == -1)
    {
        cout << "Start or destination location was not found.\n";
        return false;
    }

    bool* visited = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
    }

    GraphStack stack(vertexCount);
    stack.push(start);
    visited[start] = true;
    bool reachable = false;
    bool firstOutput = true;
    cout << "DFS traversal: ";
    int currentIndex = -1;

    while (stack.pop(currentIndex))
    {
        if (!firstOutput)
        {
            cout << " -> ";
        }

        cout << vertices[currentIndex].name;
        firstOutput = false;

        if (currentIndex == destination)
        {
            reachable = true;
        }

        EdgeNode* edge = vertices[currentIndex].head;

        while (edge != nullptr)
        {
            if (!visited[edge->destination])
            {
                visited[edge->destination] = true;
                stack.push(edge->destination);
            }

            edge = edge->next;
        }
    }

    cout << "\n";
    cout << "Destination " << destinationCity << (reachable ? " is reachable from " : " is not reachable from ") << startCity << ".\n";
    delete[] visited;
    return reachable;
}

bool CityGraph::shortestRoute(const string& sourceCity, const string& destinationCity) const
{
    int source = findLocation(sourceCity);
    int destination = findLocation(destinationCity);

    if (source == -1 || destination == -1)
    {
        cout << "Source or destination location was not found.\n";
        return false;
    }

    const int infinity = 1000000000;
    int* distance = new int[vertexCount];
    int* previous = new int[vertexCount];
    bool* visited = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        distance[i] = infinity;
        previous[i] = -1;
        visited[i] = false;
    }

    distance[source] = 0;

    for (int iteration = 0; iteration < vertexCount; iteration++)
    {
        int selected = -1;
        int smallestDistance = infinity;

        for (int i = 0; i < vertexCount; i++)
        {
            if (!visited[i] && distance[i] < smallestDistance)
            {
                smallestDistance = distance[i];
                selected = i;
            }
        }

        if (selected == -1)
        {
            break;
        }

        visited[selected] = true;

        for (int next = 0; next < vertexCount; next++)
        {
            int weight = adjacencyMatrix[selected][next];

            if (weight > 0 && !visited[next] && distance[selected] + weight < distance[next])
            {
                distance[next] = distance[selected] + weight;
                previous[next] = selected;
            }
        }
    }

    if (distance[destination] == infinity)
    {
        cout << "No route exists between " << sourceCity << " and " << destinationCity << ".\n";
        delete[] distance;
        delete[] previous;
        delete[] visited;
        return false;
    }

    int* path = new int[vertexCount];
    int pathLength = 0;
    int current = destination;

    while (current != -1 && pathLength < vertexCount)
    {
        path[pathLength] = current;
        pathLength++;
        current = previous[current];
    }

    cout << "Recommended route: ";

    for (int i = pathLength - 1; i >= 0; i--)
    {
        cout << vertices[path[i]].name;

        if (i > 0)
        {
            cout << " -> ";
        }
    }

    cout << "\nTotal distance: " << distance[destination] << " km\n";

    delete[] path;
    delete[] distance;
    delete[] previous;
    delete[] visited;
    return true;
}

void CityGraph::minimumSpanningNetwork() const
{
    if (vertexCount == 0)
    {
        cout << "No locations are available for network planning.\n";
        return;
    }

    const int infinity = 1000000000;
    int* key = new int[vertexCount];
    int* parent = new int[vertexCount];
    bool* included = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        key[i] = infinity;
        parent[i] = -1;
        included[i] = false;
    }

    int components = 0;
    int totalCost = 0;
    int selectedEdges = 0;

    cout << "Minimum spanning network connections:\n";

    for (int start = 0; start < vertexCount; start++)
    {
        if (included[start])
        {
            continue;
        }

        components++;
        key[start] = 0;
        parent[start] = -1;

        while (true)
        {
            int selected = -1;
            int smallestKey = infinity;

            for (int i = 0; i < vertexCount; i++)
            {
                if (!included[i] && key[i] < smallestKey)
                {
                    smallestKey = key[i];
                    selected = i;
                }
            }

            if (selected == -1)
            {
                break;
            }

            included[selected] = true;

            if (parent[selected] != -1)
            {
                cout << "  " << vertices[parent[selected]].name << " - " << vertices[selected].name << " : " << key[selected] << " km\n";
                totalCost += key[selected];
                selectedEdges++;
            }

            for (int next = 0; next < vertexCount; next++)
            {
                int weight = adjacencyMatrix[selected][next];

                if (weight > 0 && !included[next] && weight < key[next])
                {
                    key[next] = weight;
                    parent[next] = selected;
                }
            }
        }
    }

    cout << "Total selected connection cost: " << totalCost << " km\n";

    if (components == 1)
    {
        cout << "All locations are connected. A minimum spanning tree contains " << selectedEdges << " road(s).\n";
    }
    else
    {
        cout << "The graph has " << components << " disconnected component(s). The displayed connections form a minimum spanning forest, not one complete spanning tree.\n";
    }

    delete[] key;
    delete[] parent;
    delete[] included;
}

int CityGraph::getLocationCount() const
{
    return vertexCount;
}

int CityGraph::getRoadCount() const
{
    return roadCount;
}
