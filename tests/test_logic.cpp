// Host-side checks, no openFrameworks or Pi needed. Run with: make -C tests
#include <cassert>
#include <cmath>
#include <cstdio>

#include "../src/frameStats.h"
#include "../src/playbackSpeed.h"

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

int main(){
    testEveryRecurSpeedIsAvailable();
    testSpeedTableSuitsOmxPlayer();
    testOutOfRangeSpeedsUseTheNearest();
    testFrameStats();
    puts("all tests passed");
}
