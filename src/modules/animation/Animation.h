#include <string>
#include <vector>

using namespace std;

struct Animation {
    string textureName;
    vector<int> frames;
    float duration = 0.05f;
    int frameWidth = 0;
    int frameHeight = 0;
    int columns = 0;
    bool loop = true;
    float footOffset = 4.f;
};