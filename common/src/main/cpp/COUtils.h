//
// Created by gooddamn on 10/17/26.
//

#ifndef ENGINEOPENGLES_COUTILS_H
#define ENGINEOPENGLES_COUTILS_H

#include <array>

namespace math {
    
    typedef std::array<float, 4> COVector4;
    typedef std::array<COVector4, 4> COMatrix4x4;
    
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
}

#endif //ENGINEOPENGLES_COUTILS_H
