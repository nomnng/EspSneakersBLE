#pragma once

#include "../LedManager.h"

using AnimationFn = void (*) (LedManager&);

void rowAnimationFunction(LedManager& ledManager);
void columnAnimationFunction(LedManager& ledManager);
