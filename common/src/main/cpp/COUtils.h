//
// Created by gooddamn on 10/17/26.
//

#ifndef ENGINEOPENGLES_COUTILS_H
#define ENGINEOPENGLES_COUTILS_H

#include <array>

namespace math {
    
    typedef std::array<float, 4> COVector4;
    typedef std::array<COVector4, 4> COMatrix4x4;
    
    static float matrixIdentity[4][4] = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };
    
    void multiplyMatrix(
        COMatrix4x4* matrixLeft,
        COMatrix4x4* matrixRight,
        COMatrix4x4* result
    );
    
    void multiplyVector(
        COMatrix4x4* matrix,
        COVector4* vector,
        COVector4* result
    );
    
    void matrixMakeIdentity(
        COMatrix4x4* input
    );
}

#endif //ENGINEOPENGLES_COUTILS_H
