#ifndef ANIMATION_H
#define ANIMATION_H

#include <string>
#include <vector>

struct Animation {
    std::string textureName;
    std::vector<int> frames;
    float duration = 0.05f;
    int frameWidth = 0;
    int frameHeight = 0;
    int columns = 0;
    bool loop = true;
    float footOffset = 4.f;
};

namespace Anim {
    struct SheetConfig {
        const char* texture;
        int columns;
        int frameWidth;
        int frameHeight;
        float duration = 0.1f;
    };

    // Direction rows order
    enum class Direction {
        DOWN       = 0,
        DOWN_RIGHT = 1,
        RIGHT      = 2,
        UP_RIGHT   = 3,
        UP         = 4,
        UP_LEFT    = 5,
        LEFT       = 6,
        DOWN_LEFT  = 7
    };

    inline std::string makeAnimationKey(const std::string& state, Direction direction) {
        return state + "_" + std::to_string(static_cast<int>(direction));
    }

    inline Animation makeRowAnimation(const SheetConfig& sheet, Direction row) {
        Animation anim;
        anim.textureName = sheet.texture;
        anim.columns     = sheet.columns;
        anim.frameWidth  = sheet.frameWidth;
        anim.frameHeight = sheet.frameHeight;
        anim.duration    = sheet.duration;

        int start = static_cast<int>(row) * sheet.columns;
        for (int i = 0; i < sheet.columns; ++i) {
            anim.frames.push_back(start + i);
        }
        return anim;
    }
}

#endif /* ANIMATION_H */
