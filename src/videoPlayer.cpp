#include "videoPlayer.h"
#include "playbackSpeed.h"
#include "clipTiming.h"

#ifdef TARGET_RASPBERRY_PI
// the reader keeps the open file to itself, but only the file knows where its keyframes are
struct readerFile : OMXReader {
    static AVFormatContext* of(OMXReader& reader){ return reader.*(&readerFile::m_pFormatContext); }
};

static float keyframeSeconds(AVStream* stream, float seconds, int direction){
    int index = av_index_search_timestamp(stream, seconds / av_q2d(stream->time_base), direction);
    if(index < 0){ return -1; }
    // the first keyframe can be stamped slightly before 0
    return std::max(0.0, stream->index_entries[index].timestamp * av_q2d(stream->time_base));
}
#endif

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

float videoPlayer::omxDuration(){
    #ifdef TARGET_RASPBERRY_PI
    auto& hints = omxPlayer.engine.m_config_video.hints;
    return clipTiming::durationSeconds(omxPlayer.getTotalNumFrames(), hints.fpsrate, hints.fpsscale);
    #else
    return 0;
    #endif
}

bool videoPlayer::ifLoading(){
    if(!isOmx()){ return recurVideoPlayer::ifLoading(); }
    // its own seek to the start point can freeze the clip, so hide the start point from it
    float startPoint = start;
    start = 0;
    bool isNowLoaded = recurVideoPlayer::ifLoading();
    start = startPoint;
    if(isNowLoaded && start != 0){ setPosition(start); }
    return isNowLoaded;
}

bool videoPlayer::ifPlaying(){
    if(!isOmx()){ return recurVideoPlayer::ifPlaying(); }
    if(status != "PLAYING" || !clipTiming::isAtEnd(getPosition(), end, getTotalNumFrames())){ return false; }
    status = "FINISHED";
    pausePlayer();
    return true;
}

float videoPlayer::getPosition(){
    #ifdef TARGET_RASPBERRY_PI
    if(isOmx()){ return clipTiming::position(omxPlayer.getMediaTime(), omxDuration()); }
    #endif
    return recurVideoPlayer::getPosition();
}

void videoPlayer::setPosition(float pos){
    #ifdef TARGET_RASPBERRY_PI
    if(isOmx()){
        float now = omxPlayer.getMediaTime();
        float target = pos * omxDuration();
        AVFormatContext* file = readerFile::of(omxPlayer.engine.m_omx_reader);
        int videoStream = file ? av_find_default_stream_index(file) : -1;
        if(videoStream >= 0){
            AVStream* stream = file->streams[videoStream];
            target = clipTiming::seekTarget(now, target, keyframeSeconds(stream, target, AVSEEK_FLAG_BACKWARD),
                                            keyframeSeconds(stream, target, 0), end * omxDuration());
        }
        omxPlayer.engine.lock();
        omxPlayer.engine.m_incr = target - now;
        omxPlayer.engine.unlock();
        return;
    }
    #endif
    recurVideoPlayer::setPosition(pos);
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
