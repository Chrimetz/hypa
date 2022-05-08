//
// Created by torben on 06.05.22.
//

#ifndef PTX_ANALYZER_SRC_PARSER_TOOLS_H_
#define PTX_ANALYZER_SRC_PARSER_TOOLS_H_

#include <string>
#include "ptx_program.h"

std::string &Trim(std::string &s);
bool IsComment(const std::string &line);
void HandleLine(const std::string &line, PtxProgram &ptx);

#endif //PTX_ANALYZER_SRC_PARSER_TOOLS_H_

