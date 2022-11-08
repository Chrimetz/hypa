//
// Created by torben on 27.10.22.
//

#ifndef PTX_ANALYSER_SRC_DATA_STRUCTURES_INSTRUCTION_COUNTS_H_
#define PTX_ANALYSER_SRC_DATA_STRUCTURES_INSTRUCTION_COUNTS_H_

struct InstructionCounts {
  unsigned int total_ic = 0;
  unsigned int fp_ic = 0;
  unsigned int exec_ic = 0;
  unsigned int divergent_branches = 0;
  std::list<unsigned int> db_list;
};

#endif //PTX_ANALYSER_SRC_DATA_STRUCTURES_INSTRUCTION_COUNTS_H_
