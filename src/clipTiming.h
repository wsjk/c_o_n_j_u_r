#pragma once
#include <algorithm>

// Position maths for the hardware (ofxOMXPlayer) backend. The addon keeps the frame
// rate as a whole number, so 29.97 fps clips ran 3% behind and never reached their end.
namespace clipTiming {

    inline float durationSeconds(int totalFrames, int fpsRate, int fpsScale){
        if(totalFrames <= 0 || fpsRate <= 0 || fpsScale <= 0){ return 0; }
        return totalFrames * (float)fpsScale / fpsRate;
    }

    inline float position(float mediaSeconds, float duration){
        return duration > 0 ? mediaSeconds / duration : 0;
    }

    // The player can only start from a keyframe. Going forwards it takes the first one after the position
    // it is given, and freezes if there is none; going backwards it takes the last one before. So pick
    // the nearest keyframe and aim just short of it. A keyframe time below 0 means none on that side.
    inline float seekTarget(float now, float wanted, float keyframeBefore, float keyframeAfter, float end){
        const float margin = 0.1;
        if(keyframeBefore < 0){ return wanted; }
        bool isAfterCloser = keyframeAfter >= 0 && keyframeAfter < end && keyframeAfter - wanted < wanted - keyframeBefore;
        float keyframe = isAfterCloser ? keyframeAfter : keyframeBefore;
        float halfway = (now + keyframe) / 2;
        return keyframe < now ? std::min(keyframe + margin, halfway) : std::max(keyframe - margin, halfway);
    }

    // stops 5 frames early, before the player loops back to the start by itself
    inline bool isAtEnd(float position, float end, int totalFrames){
        if(totalFrames <= 0){ return false; }
        return position > end || position * totalFrames > totalFrames - 5;
    }
}
