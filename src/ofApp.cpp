#include "ofApp.h"
#include <random>


//--------------------------------------------------------------
void ofApp::setup(){
    // create a random array of numbers from 1 to 100
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100);

    arr.resize(100);


    for (int i = 0; i < 100; i++) {
        arr[i] = dist(gen);
    }


    /*for (int i = 0; i < 100; i++) {
        float x = i * 4;
        float y = 2;
        float w = 4;
        float h = 3*arr[i];
        rects.push_back(ofRectangle(x, y, w, h));
    }*/

    mergeSort(arr, 0, 99);
    std::reverse(steps.begin(), steps.end()); // Only needed if popping from back

}

//--------------------------------------------------------------
void ofApp::update() {

}

//--------------------------------------------------------------
void ofApp::draw(){ 
    if (!steps.empty()) {
        MergeStep step = steps.back();
        steps.pop_back();
        merge(arr, step.left, step.mid, step.right);
    }
    drawRectangles();
}

void ofApp::drawRectangles() {
    rects.clear();
    ofSleepMillis(35);
    for (int i = 0; i < 100; i++) {
        float x = i * 4;
        float y = 2;
        float w = 4;
        float h = 3 * arr[i];
        rects.push_back(ofRectangle(x, y, w, h));
    }
    // Filled rectangle
    ofFill();                          // Enable fill
    ofSetColor(255, 100, 100);         // Fill color

    for (const auto& rect : rects)
        ofDrawRectangle(rect);

    // Border (outline)
    ofNoFill();                        // Disable fill (draw outline only)
    ofSetColor(255);                   // Border color (white)
    ofSetLineWidth(2);                 // Optional: thickness of border

    for (const auto& rect : rects)
        ofDrawRectangle(rect);
}

void ofApp::merge(vector<int>& arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Create temp vectors
    vector<int> L(n1), R(n2);

    // Copy data to temp vectors L[] and R[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    // Merge the temp vectors back 
    // into arr[left..right]
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;

    }

    // Copy the remaining elements of L[], 
    // if there are any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[], 
    // if there are any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

}

// begin is for left index and end is right index
// of the sub-array of arr to be sorted
void ofApp::mergeSort(vector<int>& arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    MergeStep step;
    step.left = left;
    step.mid = mid;
    step.right = right;
    steps.push_back(step);
    //merge(arr, left, mid, right);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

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
