//
// Created by torben on 13.05.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_PART_H_
#define PTX_ANALYSER_SRC_PTX_PART_H_

#include <list>
#include <map>

#include "ptx_instruction.h"
#include "type.h"
#include "register_state.h"
#include "graph.h"

class PtxPart {
  unsigned int currentBlock_ = 0;
  Graph<std::string> registerGraph_;
  Graph<PtxInstruction> instructionGraph_;
 public:
  unsigned int threads_;
  std::map<unsigned int, std::list<PtxInstruction>> blocks_;
  std::map<std::string, RegisterState> regState_;
  std::map<std::string, Type> regType_;
  std::map<std::string, unsigned int> regUses_;

  PtxPart(unsigned int x, unsigned int y, unsigned int z);
  void InitializeNewBlock();
  void AddInstruction(PtxInstruction instruction);
  void AddRegister(const std::string &name, Type type, RegisterState state);
  unsigned int GetNumberRegisters(const RegisterState &rs) const;
  Graph<std::string> &GetRegisterGraphRef();
  void ExportRegisterGraphs(std::string filename);
  void ExportInstructionGraphs(std::string filename);
  void Execute();
  size_t GetNumberOfInstructionsToExecute() const;
  void AddInstructionEdge(const PtxInstruction &i);
  void AddImportantInstruction(const PtxInstruction &i);
};

#endif //PTX_ANALYSER_SRC_PTX_PART_H_

