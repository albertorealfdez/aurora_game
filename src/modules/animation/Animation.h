#ifndef ANIMATION_H
#define ANIMATION_H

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

struct SheetConfig {
    const char* texture;
    int columns;
    int frameWidth;
    int frameHeight;
    float duration = 0.1f;
};

inline Animation makeRowAnimation(const SheetConfig& sheet, int row) {
    Animation anim;
    anim.textureName = sheet.texture;
    anim.columns     = sheet.columns;
    anim.frameWidth  = sheet.frameWidth;
    anim.frameHeight = sheet.frameHeight;
    anim.duration    = sheet.duration;

    int start = row * sheet.columns;
    for (int i = 0; i < sheet.columns; ++i) {
        anim.frames.push_back(start + i);
    }
    return anim;
}

#endif /* ANIMATION_H */
