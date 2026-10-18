//
// Created by gooddamn on 10/17/26.
//

#include "COUtils.h"

namespace math {
    
    
    float* createMatrix() {
        return new float[math::ROWS * math::COLUMNS];
    }
    
    void multiplyMatrix(
        float* matrixLeft,
        float* matrixRight,
        float* result
    ) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                int ii = i * math::COLUMNS + j;
                result[ii] = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    result[ii] += matrixLeft[k * math::COLUMNS + j] * matrixRight[i * math::COLUMNS + k];
                }
            }
        }
    }
    
    void multiplyVector(
        float* matrix,
        float* vector,
        float* result
    ) {
        for (int i = 0; i < 4; ++i) {
            result[i] = 0;
            for (int k = 0; k < 4; ++k) {
                result[i] += matrix[k * math::COLUMNS + i] * vector[k];
            }
        }
    }
    
    void matrixMakeIdentity(
        float* input
    ) {
        std::memcpy(
            input,
            matrixIdentity,
            sizeof(matrixIdentity)
        );
    }
    
    void releaseMatrix(
        float* input
    ) {
        delete[] input;
        input = nullptr;
    }
}