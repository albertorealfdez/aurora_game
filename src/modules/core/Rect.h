#ifndef RECT_H
#define RECT_H

struct Rect {
    float x = 0.f;
    float y = 0.f;
    float width = 0.f;
    float height = 0.f;

    Rect() =  default;
    Rect(float l, float t, float w, float h): x(l), y(t), width(w), height(h) {}

    bool intersects(const Rect& other) const {
        return x < other.x + other.width &&
               x + width > other.x &&
               y < other.y + other.height &&
               y + height > other.y;
    }
};

#endif /* RECT_H */
