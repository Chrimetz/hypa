//
// Created by torben on 13.06.22.
//

#include "graph.h"

#include <fstream>

void Graph::AddEntry(const std::string &s) {
  std::vector<std::string> a;
  adjList_[s] = a;
}

void Graph::AddEdge(const std::string &src, const std::string &dst) {
  adjList_[src].push_back(dst);
}

void Graph::ExportDotFile(const std::string &filename) {
  std::ofstream f(filename);

  f << "digraph {\n";

  for (const auto &[vertex, adcs] : adjList_) {
	f << "\t" << vertex << " -> {";

	for (const auto &v : adcs) {
	  f << v;
	  if (v != adcs.back()) {
		f << " ";
	  }
	}

	f << "}\n";
  }

  f << "}\n";

  f.close();
}

Graph::Graph() = default;

