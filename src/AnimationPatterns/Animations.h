#pragma once

#include "../LedManager.h"

using AnimationFn = void (*) (LedManager&);

#define ANIMATION_LIST(X) \
  X(rowAnimationFunction) \
  X(columnAnimationFunction) \
  X(rgbAnimationFunction)
// new animations added here

#define AS_DECLARATION(name) void name(LedManager& ledManager);
ANIMATION_LIST(AS_DECLARATION)

#define AS_ARRAY_ITEM(name) name,
const AnimationFn animationFunctions[] = {
  ANIMATION_LIST(AS_ARRAY_ITEM)
};

constexpr int animationCount = sizeof(animationFunctions) / sizeof(animationFunctions[0]);
