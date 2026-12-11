// TRouterApp.h
// Console user interface for the global broadcast router.
// Only handles input/output. The graph stores data, TDijkstra computes routes and this class prints them (Separation of Concerns).
#pragma once
#include <iostream>
#include <string>
#include "TGraph.h"
#include "TRoutingTable.h"
#include "TDijkstra.h"

class TRouterApp {
private:
    TGraph graph;                   // Owns every vertex and edge.
    TRoutingTable routingTable;     // Result of the last Dijkstra run.
    TDijkstraSummary lastSummary;
    const TVertex* source;          // Currently selected source hub (not owned).
    std::istream& in;
    std::ostream& out;

    // Setup
    bool LoadGraph();
    void SetSource(const TVertex* aSource);

    // Menu actions
    void PrintMenu() const;
    void PrintHubList() const;
    void PrintNetwork() const;
    void SelectSource();
    void PrintRoutingTable() const;
    void TraceRoute();

    // Helpers
    // Prints the path from the source to aVertex. Recursive, so the route comes out in the right order.
    // Time: O(hops), Space: O(hops) for the call stack
    void PrintRoute(const TVertex* aVertex) const;
    // Prints each edge on the route with its latency. Time: O(hops), Space: O(hops)
    void PrintLegs(const TVertex* aVertex) const;
    std::string FormatCost(const TVertex* aVertex) const;

    // Asks for a hub by number or exact name. Returns nullptr if the input is invalid.
    const TVertex* AskForHub(const std::string& aPrompt);
    bool ReadLine(std::string& aLine);

    // FGraph callback for TGraph::SeeGraph. Static, because a plain function pointer has no 'this'.
    static void PrintVertex(const TVertex* aVertex);

public:
    explicit TRouterApp(std::istream& aIn = std::cin, std::ostream& aOut = std::cout);

    // Interactive menu loop. Returns 0 on success, 1 if the graph could not be loaded.
    int Run();

    // Non-interactive walk-through of every feature.
    int RunDemo();
};
