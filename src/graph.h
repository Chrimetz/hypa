//
// Created by torben on 13.06.22.
//

#ifndef PTX_ANALYSER_SRC_GRAPH_H_
#define PTX_ANALYSER_SRC_GRAPH_H_

#include <map>
#include <set>
#include <string>

class Graph {
  std::map<std::string, std::set<std::string>> adjList_;
  std::map<std::string, std::set<std::string>> decList_;
  std::set<std::string> importantList_;

 public:
  Graph();
  void AddEdge(const std::string &src, const std::string &dst);
  void AddImportant(const std::string &s);
  void ExportDotFile(const std::string &filename);
  void PrintRawGraph();
};

#endif //PTX_ANALYSER_SRC_GRAPH_H_
