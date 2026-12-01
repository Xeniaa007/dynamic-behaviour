#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void update() override;
    void draw() override;
    void keyPressed(int key) override;

private:
    void drawNoiseBlock(int index, float t, float baseX, float baseY,
        float wMin, float wMax, float hMin, float hMax,
        float rotRange, float alphaVal, int paletteMode);

    int currentPhase = 1; // 1 a 4
    int numShapes = 140;
    float timeSpeed = 0.25f;
};