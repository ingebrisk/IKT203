// TRouterApp.cpp
#include <iomanip>
#include <sstream>
#include "TRouterApp.h"
#include "TGraphLoader.h"
#include "StructureReader.h"
#include <iostream>

static const std::string DefaultSourceName = "Seoul Hub";
static constexpr int NameWidth = 18;

TRouterApp::TRouterApp(std::istream& aIn, std::ostream& aOut)
    : source(nullptr), in(aIn), out(aOut) {}

// Setup //

bool TRouterApp::LoadGraph() {
    if (!TGraphLoader::LoadFromFile(GraphEsportGlobalFilePath, graph)) {
        out << "Error: could not load any hubs from " << GraphEsportGlobalFilePath << std::endl;
        return false;
    }
    out << "Loaded " << graph.GetSize() << " hubs and " << graph.GetEdgeCount() << " directed links";
    if (TGraphLoader::GetRejectedEdges() > 0) {
        out << " (" << TGraphLoader::GetRejectedEdges() << " links skipped)";
    }
    out << ".\n";

    // Seoul Hub is the default source. Fall back to the first hub if it is missing from the file.
    const TVertex* defaultSource = graph.FindVertex(DefaultSourceName);
    SetSource(defaultSource != nullptr ? defaultSource : graph.GetFirstVertex());
    return true;
}

// Changing the source invalidates the old table, so Dijkstra is run again right away.
// Time: O((V + E) log V), Space: O(V)
void TRouterApp::SetSource(const TVertex* aSource) {
    source = aSource;
    lastSummary = TDijkstra::Run(graph, source, routingTable);
}

// Menu actions

void TRouterApp::PrintMenu() const {
    out << "\n=========== Global Broadcast Router ===========\n"
        << " Source hub: " << (source != nullptr ? source->GetName() : "(none)") << std::endl
        << " 1. List all hubs\n"
        << " 2. Show network (adjacency list)\n"
        << " 3. Select source hub\n"
        << " 4. Print routing table\n"
        << " 5. Trace route to a destination\n"
        << " 6. Run demo\n"
        << " 0. Exit\n"
        << "Choice: ";
}

void TRouterApp::PrintHubList() const {
    out << "\nHubs:\n";
    for (const TVertex* v = graph.GetFirstVertex(); v != nullptr; v = v->GetNext()) {
        out << " " << std::setw(2) << v->GetIndex() + 1 << ". " << v->GetName() << std::endl;
    }
}

// Static FGraph callback, so it prints to std::cout.
void TRouterApp::PrintVertex(const TVertex* aVertex) {
    if (aVertex == nullptr) return;
    std::cout << aVertex->GetName() << " (" << aVertex->GetEdgeCount() << " outgoing)\n";
    for (TEdge* edge = aVertex->GetFirstEdge(); edge != nullptr; edge = edge->GetNext()) {
        std::cout << "   -> " << std::left << std::setw(NameWidth) << edge->GetDestination()->GetName()
                  << std::right << edge->GetWeight() << " ms\n";
    }
}

void TRouterApp::PrintNetwork() const {
    out << "\nNetwork (directed adjacency list):\n";
    out.flush();
    graph.SeeGraph(&TRouterApp::PrintVertex);
}

void TRouterApp::SelectSource() {
    PrintHubList();
    const TVertex* newSource = AskForHub("Select source hub (number or name): ");
    if (newSource == nullptr) {
        out << "Unknown hub. Source is still " << source->GetName() << ".\n";
        return;
    }
    SetSource(newSource);
    out << "Source set to " << source->GetName() << ". Routes recalculated.\n";
}

void TRouterApp::PrintRoutingTable() const {
    if (!routingTable.IsComputed()) {
        out << "No routing table. Select a source hub first.\n";
        return;
    }

    out << "\nRouting table from " << source->GetName() << " (Dijkstra, cost = total latency in ms)\n";
    out << std::left
        << std::setw(NameWidth) << "Destination"
        << std::setw(11) << "Cost (ms)"
        << std::setw(6) << "Hops"
        << std::setw(NameWidth) << "Next hop"
        << "Route\n";
    out << std::string(NameWidth * 2 + 17 + 40, '-') << std::endl;

    int reachable = 0;
    for (const TVertex* v = graph.GetFirstVertex(); v != nullptr; v = v->GetNext()) {
        out << std::left << std::setw(NameWidth) << v->GetName() << std::setw(11) << FormatCost(v);

        if (!routingTable.IsReachable(v)) {
            out << std::setw(6) << "-" << std::setw(NameWidth) << "-" << "unreachable\n";
            continue;
        }
        reachable++;

        const TVertex* nextHop = routingTable.GetNextHop(v);
        out << std::setw(6) << routingTable.GetHopCount(v)
            << std::setw(NameWidth) << (nextHop != nullptr ? nextHop->GetName() : "(local)");
        PrintRoute(v);
        out << std::endl;
    }
    out << std::right;

    out << "\nReachable hubs: " << reachable << " of " << graph.GetSize() << std::endl;
    out << "Dijkstra stats: " << lastSummary.settledVertices << " hubs settled, "
        << lastSummary.edgesExamined << " links examined, "
        << lastSummary.relaxations << " relaxations, "
        << lastSummary.heapInserts << " heap inserts, "
        << lastSummary.heapDecreaseKeys << " decrease-keys, "
        << std::fixed << std::setprecision(3) << lastSummary.timeSpentMs << " ms\n";
    out << std::defaultfloat << std::setprecision(6);
}

void TRouterApp::TraceRoute() {
    PrintHubList();
    const TVertex* destination = AskForHub("Destination hub (number or name): ");
    if (destination == nullptr) {
        out << "Unknown hub.\n";
        return;
    }

    out << "\nRoute " << source->GetName() << " -> " << destination->GetName() << ":\n";
    if (!routingTable.IsReachable(destination)) {
        out << "  No route exists (the hub is unreachable from the source).\n";
        return;
    }

    out << "  ";
    PrintRoute(destination);
    out << "\n  Legs:\n";
    PrintLegs(destination);
    out << "  Total: " << FormatCost(destination) << " ms over "
        << routingTable.GetHopCount(destination) << " hop(s)\n";
}

// Helpers

// Time: O(hops), Space: O(hops) for the call stack
void TRouterApp::PrintRoute(const TVertex* aVertex) const {
    const TVertex* previousVertex = routingTable.GetPrevious(aVertex);
    if (previousVertex != nullptr) {
        PrintRoute(previousVertex);     // Print everything before this hub first...
        out << " -> ";
    }
    out << aVertex->GetName();          // ...then this hub, so the route reads source -> destination.
}

// Same recursion as PrintRoute, but prints one line per edge with its latency.
// The leg cost is the difference between the two settled distances.
// Time: O(hops), Space: O(hops) for the call stack
void TRouterApp::PrintLegs(const TVertex* aVertex) const {
    const TVertex* previousVertex = routingTable.GetPrevious(aVertex);
    if (previousVertex == nullptr) {
        return; // Reached the source.
    }
    PrintLegs(previousVertex);
    float legCost = routingTable.GetDistance(aVertex) - routingTable.GetDistance(previousVertex);
    out << "   " << std::left << std::setw(NameWidth) << previousVertex->GetName() << "-> "
        << std::setw(NameWidth) << aVertex->GetName() << std::right << legCost << " ms\n";
}

std::string TRouterApp::FormatCost(const TVertex* aVertex) const {
    if (!routingTable.IsReachable(aVertex)) {
        return "inf";
    }
    std::ostringstream text;
    text << routingTable.GetDistance(aVertex);
    return text.str();
}

bool TRouterApp::ReadLine(std::string& aLine) {
    if (!std::getline(in, aLine)) {
        return false;
    }
    // Trim spaces and a trailing '\r' (files saved on Windows).
    size_t first = aLine.find_first_not_of(" \t\r\n");
    size_t last = aLine.find_last_not_of(" \t\r\n");
    aLine = (first == std::string::npos) ? "" : aLine.substr(first, last - first + 1);
    return true;
}

const TVertex* TRouterApp::AskForHub(const std::string& aPrompt) {
    out << aPrompt;
    std::string input;
    if (!ReadLine(input) || input.empty()) {
        return nullptr;
    }

    // A number selects by position in the list (1-based).
    bool isNumber = true;
    for (char c : input) {
        if (c < '0' || c > '9') {
            isNumber = false;
            break;
        }
    }
    if (isNumber && input.size() < 6) {
        return graph.FindVertexByIndex(std::stoi(input) - 1);
    }
    return graph.FindVertex(input);
}

// Public

int TRouterApp::Run() {
    if (!LoadGraph()) {
        return 1;
    }
    PrintRoutingTable();

    std::string choice;
    while (true) {
        PrintMenu();
        if (!ReadLine(choice)) {
            break; // End of input.
        }
        if (choice == "0") break;
        else if (choice == "1") PrintHubList();
        else if (choice == "2") PrintNetwork();
        else if (choice == "3") SelectSource();
        else if (choice == "4") PrintRoutingTable();
        else if (choice == "5") TraceRoute();
        else if (choice == "6") RunDemo();
        else out << "Unknown choice.\n";
    }
    out << "Goodbye!\n";
    return 0;
}

int TRouterApp::RunDemo() {
    if (graph.IsEmpty() && !LoadGraph()) {
        return 1;
    }
    const TVertex* originalSource = source;

    out << "\n----- DEMO 1: network loaded from file -----\n";
    PrintNetwork();

    out << "\n----- DEMO 2: routing table from the default source (" << DefaultSourceName << ") -----\n";
    const TVertex* seoul = graph.FindVertex(DefaultSourceName);
    SetSource(seoul != nullptr ? seoul : graph.GetFirstVertex());
    PrintRoutingTable();

    // Directed graph: the cost A -> B is not always the same as B -> A.
    const TVertex* other = graph.FindVertex("Ashburn Core");
    if (other == nullptr) {
        other = graph.FindVertexByIndex(graph.GetSize() - 1);
    }
    out << "\n----- DEMO 3: routing table from " << other->GetName() << " (directed: costs differ in each direction) -----\n";
    SetSource(other);
    PrintRoutingTable();

    SetSource(originalSource);
    out << "\n----- END OF DEMO (source restored to " << source->GetName() << ") -----\n";
    return 0;
}
