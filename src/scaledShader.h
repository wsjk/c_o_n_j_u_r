#pragma once

#include "conjur.h"
#include "shaderScale.h"

// a conjur (from the ofxVideoArtTools addon) that can draw in a smaller picture. shaders are told the real size of it
class scaledShader : public conjur{

    public:
        void setScale(float newScale){ scale = newScale; }

        ofFbo apply(vector<ofTexture> textures){
            int width = shaderScale::pixels(ofGetWidth(), scale);
            int height = shaderScale::pixels(ofGetHeight(), scale);
            if(fbo.getWidth() != width || fbo.getHeight() != height){ fbo.allocate(width, height, GL_RGB); }

            float now = getTime();
            fbo.begin();
                shader.begin();
                    setDefaultParams(textures, now);
                    setAltParams(textures, now);
                    shader.setUniform2f("u_resolution", width, height);
                    shader.setUniform2f("tres", width, height);
                    if(textures.size() > 0){ textures[0].draw(0, 0, width, height); }
                    else{ ofDrawRectangle(0, 0, width, height); }
                shader.end();
            fbo.end();
            return fbo;
        }

    private:
        float scale = 1;
};
