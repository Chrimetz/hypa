//
// Created by torben on 16.05.22.
//

#ifndef PTX_ANALYSER_SRC_DATA_STRUCTURES_INSTRUCTION_TYPE_H_
#define PTX_ANALYSER_SRC_DATA_STRUCTURES_INSTRUCTION_TYPE_H_

// EP = Extended Precision
// HP = Half Precision
enum InstructionType {
  kIntegerArithmetic,
  kEPIntegerArithmetic,
  kFloatingPoint,
  kHPFloatingPoint,
  kComparisonSelection,
  kHPComparisonSelection,
  kLogicShift,
  kDataMovementConversion,
  kTexture,
  kSurface,
  kControlFLow,
  kParallelSynchronizationCommunication,
  kWarpLevelMatrixMultiplyAccumulate,
  kVideo,
  kScalarVideo,
  SIMDVideo,
  kMiscellaneous,
};

#endif //PTX_ANALYSER_SRC_DATA_STRUCTURES_INSTRUCTION_TYPE_H_

