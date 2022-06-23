//
// Created by torben on 13.06.22.
//

#include "graph.h"

#include <fstream>
#include <iostream>
#include <filesystem>

void Graph::AddEdge(const std::string &src, const std::string &dst) {
  adjList_[src].insert(dst);
  decList_[dst].insert(src);
}

void Graph::AddImportant(const std::string &s) {
  importantList_.insert(s);
}

void Graph::ExportDotFile(const std::string &filename) {
  std::string path(filename);
  size_t pos = path.find_last_of('/');

  if (pos != std::string::npos) {
    path = filename.substr(0, pos);
    if (!exists(std::filesystem::path(path))) {
      std::filesystem::create_directories(path);
    }
  }

  std::ofstream f(filename);
  std::set<std::string> to_be_colored(importantList_);
  bool searched_graph = false;

  if (f.is_open()) {
    f << "digraph {\n";

    size_t old_size = 0;
    searched_graph = true;

    while (to_be_colored.size() != old_size) {
      old_size = to_be_colored.size();

      for (const auto &s : to_be_colored) {
        auto l = decList_.find(s);
        if (l != decList_.end()) {
          for (const auto &dec : decList_.at(s)) {
            to_be_colored.insert(dec);
          }
        }
      }
    }

    for (const auto &s : importantList_) {
      to_be_colored.erase(s);

      if (s.front() == '%') {
        f << "\t\"\\" << s << "\" [color=red,style=filled]\n";
      } else {
        f << "\t\"" << s << "\" [color=red,style=filled]\n";
      }
    }

    for (const auto &s : to_be_colored) {
      if (s.front() == '%') {
        f << "\t\"\\" << s << "\" [color=lightblue,style=filled]\n";
      } else {
        f << "\t\"" << s << "\" [color=lightblue,style=filled]\n";
      }
    }

    for (const auto &[vertex, adcs] : adjList_) {
      if (vertex.front() == '%') {
        f << "\t\"\\" << vertex << "\" -> {";
      } else {
        f << "\t\"" << vertex << "\" -> {";
      }

      for (const std::string &v : adcs) {
        if (v.front() == '%') {
          f << "\"\\" << v << "\"";
        } else {
          f << "\"" << v << "\"";
        }
        if (v != *--adcs.end()) {
          f << " ";
        }
      }

      f << "}\n";
    }

    f << "}\n";

    f.close();
  } else {
    std::cerr << "Cannot write to file: " << filename << "\n";
  }

  // filtered graph
  std::ofstream f2(filename + ".filtered.dot");

  if (f2.is_open()) {
    f2 << "digraph {\n";

    if (!searched_graph) {
      size_t old_size = 0;

      while (to_be_colored.size() != old_size) {
        old_size = to_be_colored.size();

        for (const auto &s : to_be_colored) {
          auto l = decList_.find(s);
          if (l != decList_.end()) {
            for (const auto &dec : decList_.at(s)) {
              to_be_colored.insert(dec);
            }
          }
        }
      }
    }

    for (const auto &[vertex, adcs] : adjList_) {
      if (to_be_colored.contains(vertex) || importantList_.contains(vertex)) {
        if (vertex.front() == '%') {
          f2 << "\t\"\\" << vertex << "\" -> {";
        } else {
          f2 << "\t\"" << vertex << "\" -> {";
        }

        for (const std::string &v : adcs) {
          if (to_be_colored.contains(v) || importantList_.contains(v)) {
            if (v.front() == '%') {
              f2 << "\"\\" << v << "\"";
            } else {
              f2 << "\"" << v << "\"";
            }
            if (v != *--adcs.end()) {
              f2 << " ";
            }
          }
        }

        f2 << "}\n";
      }
    }

    f2 << "}\n";

    f2.close();
  } else {
    std::cerr << "Cannot write to file: " << filename << ".filtered.dot" << "\n";
  }
}

void Graph::PrintRawGraph() {
  std::cout << "--- graph ---\n";

  std::cout << "important nodes\n";
  for (const auto &s : importantList_) {
    std::cout << "  " << s << "\n";
  }

  std::cout << "adjacency list\n";
  for (const auto &[vertex, adcs] : adjList_) {
    std::cout << "  " << vertex << ": ";

    for (const auto &v : adcs) {
      std::cout << v;
      if (v != *--adcs.end()) {
        std::cout << ", ";
      }
    }

    std::cout << "\n";
  }

  std::cout << "descendants list\n";
  for (const auto &[vertex, desc] : decList_) {
    std::cout << "  " << vertex << ": ";

    for (const auto &v : desc) {
      std::cout << v;
      if (v != *--desc.end()) {
        std::cout << ", ";
      }
    }

    std::cout << "\n";
  }

  std::cout << "-------------\n";
}

Graph::Graph() = default;

