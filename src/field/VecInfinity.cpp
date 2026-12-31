// One global vector with its own static initializer: the game's constructor list
// has a separate entry for it between StaticRAuto2B2218.cpp and CollisionInfo.cpp.
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>

#define F32_INFINITY (1.0f / 0.0f)

// A zero that nothing reads sits in front of this file's infinity.
extern "C" const u32 _unusedVecInfinity;
const u32 _unusedVecInfinity = 0;

extern EGG::Vector3f VEC_INFINITY;
EGG::Vector3f VEC_INFINITY(F32_INFINITY, F32_INFINITY, F32_INFINITY);
