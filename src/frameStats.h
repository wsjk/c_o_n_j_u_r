#pragma once

// Collects frame timing and reports once per interval, so that performance
// changes can be compared from conjur.log.
class frameStats {

    public:
        frameStats(float intervalSeconds = 5): interval(intervalSeconds) {}

        // call once per frame, returns true when a new report is ready
        bool tick(float now){
            if(!started){
                started = true;
                windowStart = lastFrame = now;
                return false;
            }
            float frameTime = now - lastFrame;
            lastFrame = now;
            frames++;
            if(frameTime > worst){ worst = frameTime; }
            if(now - windowStart < interval){ return false; }

            fps = frames / (now - windowStart);
            worstFrameMs = worst * 1000;
            windowStart = now;
            frames = 0;
            worst = 0;
            return true;
        }

        float fps = 0;
        float worstFrameMs = 0;

    private:
        float interval;
        bool started = false;
        float windowStart = 0;
        float lastFrame = 0;
        float worst = 0;
        int frames = 0;
};
