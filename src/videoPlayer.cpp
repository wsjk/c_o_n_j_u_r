#include "videoPlayer.h"
#include "playbackSpeed.h"

bool videoPlayer::isOmx(){
    #ifdef TARGET_RASPBERRY_PI
    return type == "ofxomxplayer";
    #else
    return false;
    #endif
}

void videoPlayer::setup(string playerType, string nameValue){
    recurVideoPlayer::setup(playerType, nameValue);
    #ifdef TARGET_RASPBERRY_PI
    if(isOmx()){ omxPlayer.engine.speeds = playbackSpeed::table(); }
    #endif
}

void videoPlayer::loadPlayer(string pathValue, float startValue, float endValue, float speedValue){
    speedPending = false;
    recurVideoPlayer::loadPlayer(pathValue, startValue, endValue, speedValue);
}

void videoPlayer::playPlayer(){
    recurVideoPlayer::playPlayer();
    if(speedPending){ applyOmxSpeed(); }
}

void videoPlayer::setSpeedTo(float speedValue){
    if(!isOmx()){
        speed = (speedValue == 0) ? 0.001 : speedValue;
        ofPlayer.setSpeed(speed);
        return;
    }
    if(speedValue < 0){
        ofLogWarning() << "ofxomxplayer can not play in reverse, keeping speed at " << speed;
        return;
    }
    speed = speedValue;
    // changing the speed restarts the omx clock, so a paused player has to wait
    if(status == "PLAYING"){ applyOmxSpeed(); }
    else{ speedPending = true; }
}

void videoPlayer::applyOmxSpeed(){
    speedPending = false;
    #ifdef TARGET_RASPBERRY_PI
    omxPlayer.engine.lock();
    omxPlayer.engine.currentSpeed = playbackSpeed::closestIndex(omxPlayer.engine.speeds, speed);
    omxPlayer.engine.SetSpeed();
    omxPlayer.engine.unlock();
    #endif
}

int videoPlayer::getWidth(){
    #ifdef TARGET_RASPBERRY_PI
    if(isOmx()){ return omxPlayer.getWidth(); }
    #endif
    return ofPlayer.getWidth();
}

int videoPlayer::getHeight(){
    #ifdef TARGET_RASPBERRY_PI
    if(isOmx()){ return omxPlayer.getHeight(); }
    #endif
    return ofPlayer.getHeight();
}
