//
// Created by gooddamn on 10/17/26.
//

#include "COUtils.h"

namespace math {
    void multiplyMatrix(
        COMatrix4x4* matrixLeft,
        COMatrix4x4* matrixRight,
        COMatrix4x4* result
    ) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                (*result)[i][j] = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    (*result)[i][j] += (*matrixLeft)[k][j] * (*matrixRight)[i][k];
                }
            }
        }
    }
    
    void multiplyVector(
        COMatrix4x4* matrix,
        COVector4* vector,
        COVector4* result
    ) {
        for (int i = 0; i < 4; ++i) {
            (*result)[i] = 0;
            for (int k = 0; k < 4; ++k) {
                (*result)[i] += (*matrix)[k][i] * (*vector)[k];
            }
        }
    }
    
    void matrixMakeIdentity(
        COMatrix4x4* input
    ) {
        COVector4* arr = input->data();
        for (uint8_t i = 0; i < input->size(); i++) {
            float* v = arr[i].data();
            for (uint8_t j = 0; j < arr[i].size(); j++) {
                v[j] = matrixIdentity[i][j];
            }
        }
    }
}