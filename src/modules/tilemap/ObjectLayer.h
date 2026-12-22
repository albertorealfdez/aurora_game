#ifndef OBJECTLAYER_H
#define OBJECTLAYER_H

#include <string>
#include <vector>
#include "Vector2.h"

struct Object {
    std::string name;
    std::string type;
    Vector2 position;
};

struct ObjectLayer {
    std::string name;
    std::vector<Object> objects;
};

#endif /* OBJECTLAYER_H */
