//
// Created by torben on 06.05.22.
//

#include "parser_tools.h"

#include <regex>

/**
 * \brief Removes spaces and tabs in front of other characters
 * \param s The string which should be trimmed
 * \return the reference to the trimmed string
 */
std::string &Trim(std::string &s) {
  s.erase(0, s.find_first_not_of("\t "));
  return s;
}

/**
 * \brief Checks if a string starts with "//"
 * \param line The string to be checked
 * \return true if the string starts with "//"
 * TODO: support multiline comments
 */
bool IsComment(const std::string &line) {
  return std::regex_match(line, std::regex("//.*"));
}

/**
 * \brief Checks if the string starts with a "."
 * \param line The string to be checked
 * \return true if the string starts with "."
 */
bool IsDirective(const std::string &line) {
  return std::regex_match(line, std::regex("\\..*"));
}

void HandleLine(const std::string &line, PtxProgram &ptx) {
  if (IsDirective(line)) {
    // Handle version directive
    std::smatch version;
    if (std::regex_search(line, version, std::regex("\\.version "))) {
      ptx.version_ = version.suffix();
    }
    // Handle target directive
    std::smatch target;
    if (std::regex_search(line, target, std::regex("\\.target "))) {
      ptx.target_ = target.suffix();
    }
    // Handle address size directive
    std::smatch address_size;
    if (std::regex_search(line, address_size, std::regex("\\.address_size "))) {
      ptx.address_size_ = address_size.suffix();
    }
  } else {
    std::smatch m;
    std::regex_search(line, m, std::regex("[a-zA-Z]+"));
    ptx.AddInstruction(1);
  }
}

