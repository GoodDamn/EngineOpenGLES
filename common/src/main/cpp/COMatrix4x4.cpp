//
// Created by gooddamn on 10/18/26.
//

#include "COMatrix4x4.h"

COMatrix4x4::COMatrix4x4() {
    matrix = new float[math::ROWS * math::COLUMNS];
    position = {.0f, .0f, .0f};
    rotation = {.0f, .0f, .0f};
    scale = {1.0f, 1.0f, 1.0f};
}

COMatrix4x4::~COMatrix4x4() {
    delete[] matrix;
    matrix = nullptr;
}

float *COMatrix4x4::data() {
    return matrix;
}

void COMatrix4x4::invalidateScaleRotation() {
    const auto x = (float) (
        rotation.x * M_PI / 180.0f
    );
    
    const auto y = (float) (
        rotation.y * M_PI / 180.0f
    );
    
    const auto z = (float) (
        rotation.z * M_PI / 180.0f
    );
    
    auto cx = (float) cos(x);
    auto sx = (float) sin(x);
    
    auto cy = (float) cos(y);
    auto sy = (float) sin(y);
    
    auto cz = (float) cos(z);
    auto sz = (float) sin(z);
    
    float cxsy = cx * sy;
    float sxsy = sx * sy;
    
    // 3x3
    matrix[0] = (cy * cz) * scale.x;
    matrix[1] = (-cy * sz) * scale.x;
    matrix[2] = sy * scale.x;
    
    matrix[4] = (sxsy * cz + cx * sz) * scale.y;
    matrix[5] = (-sxsy * sz + cx * cz) * scale.y;
    matrix[6] = (-sx * cy) * scale.y;
    
    matrix[8] = (-cxsy * cz + sx * sz) * scale.z;
    matrix[9] = (cxsy * sz + sx * cz) * scale.z;
    matrix[10] = (cx * cy) * scale.z;
}

void COMatrix4x4::invalidatePosition() {
    matrix[12] = position.x;
    matrix[13] = position.y;
    matrix[14] = position.z;
}
