#pragma once

#include <cmath>
#include <vector>

// Speeds offered to the hardware (ofxOMXPlayer) backend, in thousandths of normal
// speed. Covers every 0.25 step r_e_c_u_r can ask for, up to its limit of 3x.
// ofxOMXPlayer expects normal speed to sit at index 5, so keep it there.
// Speeds above 4x would switch the player into frame-skipping "trickplay" mode.
namespace playbackSpeed {

    const int NORMAL_INDEX = 5;

    inline std::vector<int> table(){
        return {62, 125, 250, 500, 750, 1000, 1250, 1500, 1750, 2000, 2250, 2500, 2750, 3000, 4000};
    }

    inline int closestIndex(const std::vector<int>& speeds, float speed){
        int best = 0;
        for(int i = 1; i < (int)speeds.size(); i++){
            if(std::fabs(speeds[i] - speed * 1000) < std::fabs(speeds[best] - speed * 1000)){
                best = i;
            }
        }
        return best;
    }
}
