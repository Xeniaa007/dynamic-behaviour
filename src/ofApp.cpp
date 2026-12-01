#include "ofApp.h"

/*
   USO DE IA EN ESTE PROYECTO:
   Se utilizó IA para estructurar el esqueleto inicial en openFrameworks,
   entender el mapeo de ofNoise() sobre posición, color, rotación y escala,
   y organizar 4 fases visuales usando únicamente rectángulos y triángulos.
   Los ajustes de velocidad, paletas, proporciones y capturas se adaptaron
   manualmente durante las pruebas visuales.
*/

//--------------------------------------------------------------
void ofApp::setup() {
    ofSetBackgroundAuto(false);
    ofEnableAlphaBlending();
    ofBackground(242, 239, 232); // Tono neutro cálido de base
}

//--------------------------------------------------------------
void ofApp::update() {
    // El movimiento autónomo se calcula de forma continua con el tiempo transcurrido
}

//--------------------------------------------------------------
void ofApp::draw() {
    float t = ofGetElapsedTimef() * timeSpeed;

    // Estela suave para dar sensación de continuidad y acumulación
    ofSetColor(242, 239, 232, 18);
    ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

    float w = ofGetWidth();
    float h = ofGetHeight();

    // FASE 1: Franjas horizontales superpuestas con inclinaciones sutiles
    if (currentPhase == 1) {
        for (int i = 0; i < numShapes; i++) {
            float nY = ofNoise(i * 0.08f, t * 0.6f);
            float baseX = w * 0.5f;
            float baseY = ofMap(nY, 0.0f, 1.0f, h * 0.15f, h * 0.85f);
            drawNoiseBlock(i, t, baseX, baseY, 120.0f, 420.0f, 10.0f, 45.0f, 18.0f, 42.0f, 1);
        }
    }
    // FASE 2: Densidad vertical escalonada (inspiración arquitectónica abstracta, sin ser ciudad)
    else if (currentPhase == 2) {
        for (int i = 0; i < numShapes; i++) {
            float nX = ofNoise(i * 0.07f + 20.0f, t * 0.5f);
            float baseX = ofMap(nX, 0.0f, 1.0f, w * 0.12f, w * 0.88f);
            float baseY = h * 0.55f;
            drawNoiseBlock(i, t, baseX, baseY, 18.0f, 75.0f, 90.0f, 340.0f, 12.0f, 45.0f, 2);
        }
    }
    // FASE 3: Cruces diagonales y cuñas triangulares más dinámicas
    else if (currentPhase == 3) {
        for (int i = 0; i < numShapes + 40; i++) {
            float nX = ofNoise(i * 0.05f + 50.0f, t * 0.8f);
            float nY = ofNoise(i * 0.05f + 90.0f, t * 0.8f);
            float baseX = ofMap(nX, 0.0f, 1.0f, w * 0.15f, w * 0.85f);
            float baseY = ofMap(nY, 0.0f, 1.0f, h * 0.15f, h * 0.85f);
            drawNoiseBlock(i, t, baseX, baseY, 30.0f, 160.0f, 16.0f, 90.0f, 65.0f, 38.0f, 3);
        }
    }
    // FASE 4: Composición abierta con contraste de escala y giros amplios
    else if (currentPhase == 4) {
        for (int i = 0; i < numShapes; i++) {
            float nX = ofNoise(i * 0.04f + 120.0f, t * 0.45f);
            float nY = ofNoise(i * 0.04f + 160.0f, t * 0.45f);
            float baseX = ofMap(nX, 0.0f, 1.0f, w * 0.1f, w * 0.9f);
            float baseY = ofMap(nY, 0.0f, 1.0f, h * 0.1f, h * 0.9f);
            drawNoiseBlock(i, t, baseX, baseY, 25.0f, 240.0f, 20.0f, 150.0f, 120.0f, 35.0f, 4);
        }
    }
}

//--------------------------------------------------------------
void ofApp::drawNoiseBlock(int index, float t, float baseX, float baseY,
    float wMin, float wMax, float hMin, float hMax,
    float rotRange, float alphaVal, int paletteMode) {
    // Ruido independiente para posición, escala, rotación y color
    float nPosX = ofNoise(index * 0.11f + 1.0f, t);
    float nPosY = ofNoise(index * 0.11f + 10.0f, t);
    float nScale = ofNoise(index * 0.13f + 25.0f, t);
    float nRot = ofNoise(index * 0.09f + 40.0f, t);
    float nCol = ofNoise(index * 0.06f + 70.0f, t);
    float nType = ofNoise(index * 0.17f + 95.0f, t * 0.5f);

    float offsetX = ofMap(nPosX, 0.0f, 1.0f, -90.0f, 90.0f);
    float offsetY = ofMap(nPosY, 0.0f, 1.0f, -90.0f, 90.0f);
    float scale = ofMap(nScale, 0.0f, 1.0f, 0.45f, 1.65f);
    float angle = ofMap(nRot, 0.0f, 1.0f, -rotRange, rotRange);

    float rectW = ofMap(nScale, 0.0f, 1.0f, wMin, wMax);
    float rectH = ofMap(1.0f - nScale, 0.0f, 1.0f, hMin, hMax);

    // Paleta armónica controlada por ruido
    ofColor c1, c2;
    if (paletteMode == 1) {
        c1 = ofColor(32, 54, 78);    // Azul profundo
        c2 = ofColor(196, 102, 68);  // Terracota
    }
    else if (paletteMode == 2) {
        c1 = ofColor(38, 42, 48);    // Grafito
        c2 = ofColor(112, 138, 148); // Gris azulado
    }
    else if (paletteMode == 3) {
        c1 = ofColor(188, 132, 54);  // Ocre
        c2 = ofColor(44, 78, 82);    // Verde petróleo
    }
    else {
        c1 = ofColor(168, 74, 62);   // Rojo óxido
        c2 = ofColor(52, 62, 84);    // Índigo oscuro
    }

    ofColor finalColor = c1.getLerped(c2, nCol);
    finalColor.a = alphaVal;
    ofSetColor(finalColor);

    ofPushMatrix();
    ofTranslate(baseX + offsetX, baseY + offsetY);
    ofRotateDeg(angle);
    ofScale(scale, scale);

    // Alterna únicamente entre rectángulo y triángulo según ruido
    if (nType < 0.55f) {
        ofDrawRectangle(-rectW * 0.5f, -rectH * 0.5f, rectW, rectH);
    }
    else {
        float triW = rectW * 0.85f;
        float triH = rectH * 1.1f;
        ofDrawTriangle(-triW * 0.5f, triH * 0.5f,
            triW * 0.5f, triH * 0.5f,
            0.0f, -triH * 0.5f);
    }

    ofPopMatrix();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
    if (key == '1') currentPhase = 1;
    if (key == '2') currentPhase = 2;
    if (key == '3') currentPhase = 3;
    if (key == '4') currentPhase = 4;

    if (key == 'c') {
        ofBackground(242, 239, 232); // Limpia el lienzo si quieres empezar fresco
    }
    if (key == 's') {
        string filename = "fase_" + ofToString(currentPhase) + "_" + ofGetTimestampString() + ".png";
        ofSaveScreen(filename);
    }
}