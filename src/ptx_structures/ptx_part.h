#ifndef PTX_ANALYSER_SRC_PTX_STRUCTURES_PTX_PART_H_
#define PTX_ANALYSER_SRC_PTX_STRUCTURES_PTX_PART_H_

#include <list>
#include <map>

#include "data_structures/graph.h"
#include "data_structures/instruction_counts.h"
#include "data_structures/ptx_register.h"
#include "data_structures/register_state.h"
#include "data_structures/type.h"
#include "ptx_instruction.h"

class PtxPart {
  uint32_t ctaid_x;
  unsigned int currentBlock_ = 0;
  std::pair<InstructionCounts, std::list<unsigned int>> ExecuteOneThread(unsigned int tid);
  Graph<std::string> registerGraph_;
  Graph<PtxInstruction> instructionGraph_;
 public:
  unsigned int threads_;
  std::map<std::pair<unsigned int, std::string>, std::list<PtxInstruction>> blocks_;
  std::map<std::string, RegisterState> regState_;
  std::map<std::string, Type> regType_;
  std::map<std::string, unsigned int> regUses_;

  Graph<unsigned int> cfg;
  std::map<unsigned int, std::set<unsigned int>> KILL;
  std::map<unsigned int, std::set<unsigned int>> GEN;



  std::vector<PtxInstruction> instructions;
  std::map<unsigned int, unsigned int> idToIndex;

  PtxPart(unsigned int id, unsigned int x, unsigned int y, unsigned int z);
  void InitializeNewBlock(const std::string &name);
  void AddInstruction(PtxInstruction &i);
  void AddRegister(const std::string &name, Type type, RegisterState state);
  unsigned int GetNumberRegisters(const RegisterState &rs) const;

  void ExportCFG(std::string filename);
  void ExportRegisterGraphs(std::string filename);
  void ExportInstructionGraphs(std::string filename);

  InstructionCounts Execute();
  size_t GetNumberOfInstructionsToExecute() const;
  void AddInstructionEdge(const PtxInstruction &i);
  void AddRegisterEdge(const PtxInstruction &i);
  void AddImportantInstruction(const PtxInstruction &i);
  void AddBinaryBranch(const PtxInstruction &i);


    void completeCFG();

    void ReachingDefinitionAnalysis();
private:
    void populateWriteMap(std::map<std::string, std::set<unsigned int>> &writeMap);
};

#endif //PTX_ANALYSER_SRC_PTX_STRUCTURES_PTX_PART_H_

