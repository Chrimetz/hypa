//
// Created by torben on 16.05.22.
//

#ifndef PTX_ANALYSER_SRC_DATA_STRUCTURES_TYPE_H_
#define PTX_ANALYSER_SRC_DATA_STRUCTURES_TYPE_H_

enum Type {
  // Signed Integer
  kS8,
  kS16,
  kS32,
  kS64,

  // Unsigned Integer
  kU8,
  kU16,
  kU32,
  kU64,

  // Floating Point
  kF16,
  kF16X2,
  kF32,
  kF64,

  // Bits (untyped)
  kB8,
  kB16,
  kB32,
  kB64,

  // Predicate
  kPred,

  // NoType
  kNoType,
};

#endif //PTX_ANALYSER_SRC_DATA_STRUCTURES_TYPE_H_

