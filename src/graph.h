//
// Created by torben on 13.06.22.
//

#ifndef PTX_ANALYSER_SRC_GRAPH_H_
#define PTX_ANALYSER_SRC_GRAPH_H_

#include <map>
#include <vector>
#include <string>

class Graph {
  std::map<std::string, std::vector<std::string>> adjList_;
  std::map<std::string, std::vector<std::string>> decList_;

 public:
  Graph();
  void AddEdge(const std::string &src, const std::string &dst);
  void ExportDotFile(const std::string &filename);
  void PrintRawGraph();
};

#endif //PTX_ANALYSER_SRC_GRAPH_H_
