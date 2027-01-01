#pragma once

#include <algorithm>
#include <cmath>

// Heavy shaders are drawn in a smaller picture, which the graphics chip then enlarges to the full size.
namespace shaderScale {

    const float SMALLEST = 0.25;

    inline float limit(float scale){
        if(!(scale > 0)){ return 1; } // missing or not a number
        return std::min(1.0f, std::max(SMALLEST, scale));
    }

    inline int pixels(int fullSize, float scale){
        return std::max(1, (int)std::round(fullSize * limit(scale)));
    }
}
