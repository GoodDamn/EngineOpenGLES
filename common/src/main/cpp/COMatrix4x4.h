//
// Created by gooddamn on 10/18/26.
//

#ifndef ENGINEOPENGLES_COMATRIX4X4_H
#define ENGINEOPENGLES_COMATRIX4X4_H

#include "COUtils.h"

struct COVector3 {
    float x;
    float y;
    float z;
};

class COMatrix4x4 {
private:
    float* matrix = nullptr;
public:
    COMatrix4x4();
    ~COMatrix4x4();
    
    COVector3 position;
    COVector3 rotation;
    COVector3 scale;
    
    float* data();
    
    void invalidateScaleRotation();
    
    void invalidatePosition();
};


#endif //ENGINEOPENGLES_COMATRIX4X4_H
