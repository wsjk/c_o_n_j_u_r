#pragma once

#include "ofMain.h"
#include "ofxOsc.h"
#include "ofAppEGLWindow.h"
#include "ofxXmlSettings.h"
#include "videoPlayer.h"
#include "captur.h"
#include "detour.h"
#include "conjur.h"
#include "frameStats.h"
#include "scaledShader.h"

class ofApp : public ofBaseApp{
	public:
		void setup();
		void update();
		void draw();
		void drawScreen();
		void keyPressed(int key);
        void receiveMessages();
        void setFrameSizeFromFile();
        void checkPlayerStatuses();
        void checkPlayerPositions();
        void sendFloatMessage(string address, float value);
        void sendStringMessage(string address, string value);
        void drawCaptureAndPlayers();
        void loadEffectShader(scaledShader& effectShader, ofxOscMessage& m);
        ofFbo applyEffectShaderChain(vector<ofTexture> effectInput);
        void drawPlayerIfPlayingOrPaused(videoPlayer& player);
        void updateStatus(videoPlayer& player, string statusValue);
        void collectEffectInput();
        bool isPlayerVisible(videoPlayer& player);
        bool isPlayerFaded(videoPlayer& player);
        ofTexture drawFadedPlayer(videoPlayer& player, ofFbo& fadedFbo);
        void setupCapture();

    ofxOscReceiver receiver;
    ofxOscSender sender;

    ofGLESWindowSettings   settings;
    ofxXmlSettings xmlSettings;

    ofFbo fbo;
    
    string playerType;
    videoPlayer 		aPlayer;
    videoPlayer 		bPlayer;
    videoPlayer 		cPlayer;


    captur videoGrabber;
    bool hasCapture;
    string captureType;
    bool capturePreview;
    bool captureRecord;
    int framerate;
    int strobe;

    bool useShader;
    int lastTime;
    frameStats stats;
    // === detour demo
    bool isDetour;
    bool isDetourDelay;
    bool isFeedback;
    bool effectShaderInput;
    detour thisDetour;
// === detour demo
    void sendDetourMessage(int position, int start, int end, int size, float speed, float mix, bool memory_full );
    void detourUpdate();
    conjur mixShader;
    scaledShader effectShader0;
    scaledShader effectShader1;
    scaledShader effectShader2;
    bool effectShader0active;
    bool effectShader1active;
    bool effectShader2active;
    vector<ofTexture> effectInput;
    ofPixels in_frame;
    ofPixels detour_frame;
    ofPixels out_frame;
    ofTexture in_texture;
    ofTexture detour_texture;
    ofFbo in_fbo;
    ofFbo out_fbo;
    ofFbo mix_fbo;
    ofFbo fadedFbos[2]; // one for each clip a shader can take. only allocated once a clip fades


};
