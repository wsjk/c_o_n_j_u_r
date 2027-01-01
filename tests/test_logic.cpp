// Host-side checks, no openFrameworks or Pi needed. Run with: make -C tests
#include <cassert>
#include <cmath>
#include <cstdio>

#include "../src/clipTiming.h"
#include "../src/frameStats.h"
#include "../src/playbackSpeed.h"
#include "../src/shaderScale.h"

static void testEveryRecurSpeedIsAvailable(){
    std::vector<int> speeds = playbackSpeed::table();
    // r_e_c_u_r steps the rate by 0.25, up to 3
    for(float speed = 0.25; speed <= 3; speed += 0.25){
        assert(speeds[playbackSpeed::closestIndex(speeds, speed)] == (int)(speed * 1000));
    }
}

static void testSpeedTableSuitsOmxPlayer(){
    std::vector<int> speeds = playbackSpeed::table();
    assert(speeds[playbackSpeed::NORMAL_INDEX] == 1000);
    for(size_t i = 1; i < speeds.size(); i++){ assert(speeds[i] > speeds[i - 1]); }
    assert(speeds.front() > 0);
    assert(speeds.back() <= 4000); // anything faster is trickplay
}

static void testOutOfRangeSpeedsUseTheNearest(){
    std::vector<int> speeds = playbackSpeed::table();
    assert(playbackSpeed::closestIndex(speeds, 0) == 0);
    assert(playbackSpeed::closestIndex(speeds, 100) == (int)speeds.size() - 1);
}

static void testFrameStats(){
    frameStats stats(5);
    int reports = 0;
    float now = 10;
    assert(!stats.tick(now));
    for(int i = 1; i <= 250; i++){
        now += (i == 100) ? 0.24 : 0.04; // 25 fps with one slow frame
        if(stats.tick(now)){
            reports++;
            if(reports == 1){
                assert(std::fabs(stats.worstFrameMs - 240) < 1);
                assert(stats.fps > 23 && stats.fps < 25);
            }
            else{
                assert(std::fabs(stats.worstFrameMs - 40) < 1); // slow frame is forgotten
                assert(std::fabs(stats.fps - 25) < 0.1);
            }
        }
    }
    assert(reports == 2);
}

static void testNtscClipReachesItsEnd(){
    int frames = 381; // 12.7 s at 29.97 fps
    float duration = clipTiming::durationSeconds(frames, 30000, 1001);
    assert(std::fabs(duration - 12.7127) < 0.001);
    assert(std::fabs(clipTiming::position(duration / 2, duration) - 0.5) < 0.001);
    assert(!clipTiming::isAtEnd(clipTiming::position(duration - 0.3, duration), 1, frames));
    assert(clipTiming::isAtEnd(clipTiming::position(duration - 0.1, duration), 1, frames));
    assert(clipTiming::isAtEnd(0.51, 0.5, frames)); // clip with its own end point
}

static void testSeeksLandOnTheNearestKeyframe(){
    using clipTiming::seekTarget;
    assert(std::fabs(seekTarget(0, 20.7, 20, -1, 28) - 19.9) < 0.001); // past the last keyframe
    assert(std::fabs(seekTarget(0, 19, 10, 20, 28) - 19.9) < 0.001);
    assert(std::fabs(seekTarget(0, 12, 10, 20, 28) - 9.9) < 0.001);
    assert(std::fabs(seekTarget(0, 19, 10, 20, 19.5) - 9.9) < 0.001); // the closer one is after the end point
    assert(std::fabs(seekTarget(21.6, 22, 20, -1, 28) - 20.1) < 0.001); // backwards
    assert(std::fabs(seekTarget(20.1, 20.2, 20, -1, 28) - 20.05) < 0.001); // stays behind now
    assert(std::fabs(seekTarget(0.2, 2, 0, 10, 28) - 0.1) < 0.001);
    assert(seekTarget(0, 5, -1, -1, 28) == 5); // unknown keyframes
}

static void testUnknownLengthNeverFinishes(){
    assert(clipTiming::durationSeconds(0, 30, 1) == 0);
    assert(clipTiming::position(5, 0) == 0);
    assert(!clipTiming::isAtEnd(0, 1, 0));
}

static void testShaderScale(){
    assert(shaderScale::pixels(1280, 1) == 1280);
    assert(shaderScale::pixels(1280, 0.75) == 960);
    assert(shaderScale::pixels(720, 0.5) == 360);
    assert(shaderScale::pixels(1280, 3) == 1280);
    assert(shaderScale::pixels(1280, 0.01) == 320);
    assert(shaderScale::pixels(1280, 0) == 1280);
    assert(shaderScale::pixels(1280, NAN) == 1280);
}

int main(){
    testShaderScale();
    testNtscClipReachesItsEnd();
    testUnknownLengthNeverFinishes();
    testSeeksLandOnTheNearestKeyframe();
    testEveryRecurSpeedIsAvailable();
    testSpeedTableSuitsOmxPlayer();
    testOutOfRangeSpeedsUseTheNearest();
    testFrameStats();
    puts("all tests passed");
}
