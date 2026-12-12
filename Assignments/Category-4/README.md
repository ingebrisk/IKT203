# Category 4 – Option 2: Global Broadcast Multicast Router (Dijkstra's)

Option 2 is selected.

The program loads `graph_esport_global.txt` (a directed, weighted graph) and opens an interactive menu.
Run with `--demo` (or choose `6` in the menu) to see every feature without typing.

## Menu
| Choice | What it does |
|---|---|
| `1` | Lists all hubs with a number |
| `2` | Shows the network as an adjacency list (every outgoing link and its latency) |
| `3` | Selects a new source hub (by number or exact name) and recalculates all routes |
| `4` | Prints the routing table: cost, hop count, next hop and the full route to every hub |
| `5` | Traces the route to one destination, with the latency of every leg |
| `6` | Runs the demo |
| `0` | Exits |

Hubs that cannot be reached from the source are shown as `inf` / `unreachable`.

## Files
| File | Purpose |
|---|---|
| `app.cpp` | Starts the router (`--demo` for the demo) |
| `TRouterApp.h/.cpp` | Console UI |
| `TGraphLoader.h/.cpp` | `FNodeRead` / `FEdgeRead` callbacks that fill the graph |
| `TGraph.h/.cpp` | Directed adjacency-list graph |
| `TVertex.h/.cpp` | A hub. Owns its outgoing edges |
| `TEdge.h` | A directed, weighted link |
| `TMinHeap.h` | Indexed binary min-heap with `DecreaseKey` |
| `TDijkstra.h/.cpp` | Dijkstra's algorithm and `TDijkstraSummary` |
| `TRoutingTable.h/.cpp` | Result of a search |
