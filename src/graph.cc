//
// Created by torben on 13.06.22.
//

#include "graph.h"

#include <fstream>
#include <iostream>

void Graph::AddEdge(const std::string &src, const std::string &dst) {
  adjList_[src].push_back(dst);
  decList_[dst].push_back(src);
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

void Graph::PrintRawGraph() {
  std::cout << "--- graph ---\n";

  std::cout << "adjacency list\n";
  for (const auto &[vertex, adcs] : adjList_) {
	std::cout << vertex << ": ";

	for (const auto &v : adcs) {
	  std::cout << "\t" << v;
	  if (v != adcs.back()) {
		std::cout << ", ";
	  }
	}

	std::cout << "\n";
  }

  std::cout << "descendants list\n";
  for (const auto &[vertex, desc] : decList_) {
	std::cout << vertex << ": ";

	for (const auto &v : desc) {
	  std::cout << "\t" << v;
	  if (v != desc.back()) {
		std::cout << ", ";
	  }
	}

	std::cout << "\n";
  }

  std::cout << "-------------\n";
}

Graph::Graph() = default;

