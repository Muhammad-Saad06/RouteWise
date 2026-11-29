#ifndef MEMBER3_H
#define MEMBER3_H

#include <string>

using namespace std;

class CityGraph
{
private:
    struct EdgeNode;
    struct Vertex;
    Vertex* vertices;
    int** adjacencyMatrix;
    int vertexCount;
    int capacity;
    int roadCount;

    void expandStorage();
    void freeEdges(EdgeNode* edge);
    bool updateEdge(int source, int destination, int distance);

public:
    CityGraph();
    ~CityGraph();

    bool addLocation(const string& name);
    bool addRoad(const string& firstCity, const string& secondCity, int distance);
    int findLocation(const string& name) const;
    void displayNetwork() const;
    bool breadthFirstSearch(const string& startCity, const string& destinationCity) const;
    bool depthFirstSearch(const string& startCity, const string& destinationCity) const;
    bool shortestRoute(const string& sourceCity, const string& destinationCity) const;
    void minimumSpanningNetwork() const;

    int getLocationCount() const;
    int getRoadCount() const;
};

#endif
