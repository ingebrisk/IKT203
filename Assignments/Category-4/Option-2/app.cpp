// Option 2 (Advanced): 

#include <iostream>
#include "app.h"
#include "StructureReader.h"
#include "TGraph.h"

using namespace std;

static TGraph* graph = nullptr; 

bool NodeReader (const int aIndex, const int aTotalCount, const std::string& aNode){
	graph->AddVertex(aNode);
	return true; 
}

bool EdgeReader(const int aIndex, const int aTotalCount, const std::string& aFromNode, const std::string& aToNode, float aWeight){
	graph->AddEdge(aFromNode, aToNode, aWeight);
	return true; 
}

int RunApp(int argc, char* argv[]) {
	TGraph  esportNetwork; 
	graph = &esportNetwork; 

	// Uses functions from StructureReader.h
	// and paramters : inline const std::string GraphEsportGlobalFilePath = std::string(STRUCTURE_DIR) + "/graph_esport_global.txt";

	ReadGraphFromFile(GraphEsportGlobalFilePath, NodeReader, EdgeReader);
	
	cout << "the size of the Graph is: " << graph->GetSize() << endl;
	

	return 0;
}