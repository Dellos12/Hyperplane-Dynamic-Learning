#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
    ofSetBackgroundColor(10); // Fundo quase preto para contraste
    ofSetFrameRate(60);
    ofEnableDepthTest();

    receiver.setup(12345);

    // Alocação de Memória
    int total = dim * dim;
    fieldBuffer.assign(total, 0.5f);
    anchorBuffer.assign(total, 0.5f);

    mesh.setMode(OF_PRIMITIVE_TRIANGLES);

    // Inicialização da Malha 132x132
    for (int y = 0; y < dim; y++) {
        for (int x = 0; x < dim; x++) {
            // Espaçamento de 10 unidades entre pontos
            mesh.addVertex(ofVec3f((x - dim/2) * 10, (y - dim/2) * 10, 0));
            mesh.addColor(ofColor(127));
        }
    }

    // Índices para superfície sólida
    for (int y = 0; y < dim - 1; y++) {
        for (int x = 0; x < dim - 1; x++) {
            mesh.addIndex(x + y * dim);
            mesh.addIndex((x + 1) + y * dim);
            mesh.addIndex(x + (y + 1) * dim);
            mesh.addIndex((x + 1) + y * dim);
            mesh.addIndex((x + 1) + (y + 1) * dim);
            mesh.addIndex(x + (y + 1) * dim);
        }
    }
}

//--------------------------------------------------------------
void ofApp::update(){
    while (receiver.hasWaitingMessages()) {
        ofxOscMessage m;
        receiver.getNextMessage(m);

        if (m.getAddress() == "/hyperplane/row") {
            int y = m.getArgAsInt(0);
            ofBuffer blob = m.getArgAsBlob(1);
            float* data = (float*)blob.getData();
            
            for (int x = 0; x < dim; x++) {
                int idx = y * dim + x;
                fieldBuffer[idx] = data[x];
                
                // 1. Atualiza Relevo (Eixo Z)
                float z = (fieldBuffer[idx] - 0.5f) * 400.0f;
                mesh.setVertex(idx, ofVec3f(mesh.getVertex(idx).x, mesh.getVertex(idx).y, z));

                // 2. Cores Térmicas (HSB para melhor leitura)
                // Azul para Vales (< 0.5), Vermelho para Picos (> 0.5)
                float val = fieldBuffer[idx];
                ofColor c;
                if(val < 0.5) {
                    c.setHsb(160, 200, ofMap(val, 0.5, 0.0, 100, 255)); // Frio
                } else {
                    c.setHsb(0, 200, ofMap(val, 0.5, 1.0, 100, 255));   // Quente
                }
                mesh.setColor(idx, c);
            }
        }
    }
}

//--------------------------------------------------------------
void ofApp::draw(){
     cam.begin();
        // A GRADE (Grid de fundo)
        ofSetColor(40);
        ofDrawGrid(1000, 10, false, false, true, false);

        // A RÉGUA EM CRUZ (Eixos Principais)
        ofSetLineWidth(2);
        ofSetColor(255, 50, 50); // Vermelho: Eixo X
        ofDrawLine(-660, 0, 0, 660, 0, 0);
        ofSetColor(50, 255, 50); // Verde: Eixo Y
        ofDrawLine(0, -660, 0, 0, 660, 0);

        // NUMERAÇÃO DOS EIXOS
        ofSetColor(200);
        for(int i = -60; i <= 60; i += 20) {
            ofDrawBitmapString(ofToString(i), i * 10, 20, 5); // Marcadores X
            ofDrawBitmapString(ofToString(i), 20, i * 10, 5); // Marcadores Y
        }

        // RENDERIZAÇÃO DO CAMPO
        mesh.drawWireframe();
        
    cam.end();

    ofDrawBitmapStringHighlight("Telemetria Ativa: 132x132", 20, 20);      
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
     if (key == 's' || key == 'S') {
        ofBuffer buf((char*)fieldBuffer.data(), fieldBuffer.size() * sizeof(float));
        ofBufferToFile("snapshot_hiperplano.bin", buf);
        ofLog() << "Snapshot Determinístico salvo!";
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
