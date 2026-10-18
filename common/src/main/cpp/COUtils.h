//
// Created by gooddamn on 10/17/26.
//

#ifndef ENGINEOPENGLES_COUTILS_H
#define ENGINEOPENGLES_COUTILS_H

#include <array>

namespace math {
    static const uint8_t ROWS = 4;
    static const uint8_t COLUMNS = 4;
    
    static float matrixIdentity[ROWS][COLUMNS] = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };
    
    float* createMatrix();
    
    void multiplyMatrix(
        float* matrixLeft,
        float* matrixRight,
        float* result
    );
    
    void multiplyVector(
        float* matrix,
        float* vector,
        float* result
    );
    
    void matrixMakeIdentity(
        float* input
    );
    
    void releaseMatrix(
        float* input
    );
}

#endif //ENGINEOPENGLES_COUTILS_H
