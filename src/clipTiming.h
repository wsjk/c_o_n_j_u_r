#pragma once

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

    // stops 5 frames early, before the player loops back to the start by itself
    inline bool isAtEnd(float position, float end, int totalFrames){
        if(totalFrames <= 0){ return false; }
        return position > end || position * totalFrames > totalFrames - 5;
    }
}
