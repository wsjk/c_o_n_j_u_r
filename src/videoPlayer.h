#pragma once

#include "ofMain.h"
#include "recurVideoPlayer.h"

// The playerType setting picks the backend: "ofxomxplayer" decodes straight into a
// gpu texture, anything else uses ofVideoPlayer (gstreamer, via system memory).
class videoPlayer : public recurVideoPlayer {

    public:
        void setup(string playerType, string nameValue);
        void loadPlayer(string path, float start, float end, float speed);
        void playPlayer();
        void setSpeedTo(float speedValue);
        bool ifLoading();
        bool ifPlaying();
        float getPosition();
        void setPosition(float pos);
        int getWidth();
        int getHeight();

    private:
        bool isOmx();
        void applyOmxSpeed();
        float omxDuration();
        bool speedPending = false;
};
