//
// Created by torben on 20.04.22.
//

#ifndef PTX_ANALYZER_SRC_PTX_PROGRAM_H_
#define PTX_ANALYZER_SRC_PTX_PROGRAM_H_

#include <string>
#include <list>

class PtxProgram {
 public:
  std::string version_;
  std::string target_;
  std::string address_size_;
  int instructions_ = 0;
  int weighted_instructions_ = 0;
  int threads_ = 0;
  std::list<std::string> i_list_;

  void AddInstruction(int weight);
};

#endif //PTX_ANALYZER_SRC_PTX_PROGRAM_H_

