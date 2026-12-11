// app.cpp : Category 4, Option 2 (Advanced): Global Broadcast Multicast Router (Dijkstra's).

#include <string>
#include "app.h"
#include "TRouterApp.h"

int RunApp(int argc, char* argv[]) {
	TRouterApp router;

	// Run with --demo to see every feature without typing.
	if (argc > 1 && std::string(argv[1]) == "--demo") {
		return router.RunDemo();
	}

	return router.Run();
}
