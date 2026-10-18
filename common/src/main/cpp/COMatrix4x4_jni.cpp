#include <jni.h>
#include "COUtils.h"
#include "COMatrix4x4.h"

template<typename T>
inline T* asPointer(jlong ptr) {
    return reinterpret_cast<T*>(ptr);
}


inline long asPointer(
    void* ptr
) {
    return reinterpret_cast<intptr_t>(ptr);
}

extern "C"
JNIEXPORT jlong JNICALL
Java_good_damn_common_matrices_COMatrix4x4_createMatrix(
    JNIEnv *env,
    jobject thiz
) {
    auto* created = new COMatrix4x4();
    
    math::matrixMakeIdentity(
        created->data()
    );
    
    return asPointer(
        created
    );
}

extern "C"
JNIEXPORT void JNICALL
Java_good_damn_common_matrices_COMatrix4x4_releaseMatrix(
    JNIEnv *env,
    jobject thiz,
    jlong ptr
) {
    delete asPointer<COMatrix4x4>(ptr);
}

extern "C"
JNIEXPORT void JNICALL
Java_good_damn_common_matrices_COMatrix4x4_multiplyMatrix(
    JNIEnv *env,
    jobject thiz,
    jlong ptrLeft,
    jlong ptrRight,
    jlong ptrResult
) {
    auto* matrixLeft = asPointer<COMatrix4x4>(
        ptrLeft
    );
    
    auto* matrixRight = asPointer<COMatrix4x4>(
        ptrRight
    );
    
    auto* matrixResult = asPointer<COMatrix4x4>(
        ptrResult
    );
    
    math::multiplyMatrix(
        matrixLeft->data(),
        matrixRight->data(),
        matrixResult->data()
    );
}

extern "C"
JNIEXPORT jlong JNICALL
Java_good_damn_common_matrices_COMatrix4x4_getPointerToData__J(
    JNIEnv *env,
    jobject thiz,
    jlong ptr
) {
    auto* matrix = asPointer<
        COMatrix4x4
    >(ptr);
    
    return asPointer(
        matrix->data()
    );
}
extern "C"
JNIEXPORT void JNICALL
Java_good_damn_common_matrices_COMatrix4x4_setVector3(
    JNIEnv *env,
    jobject thiz,
    jlong ptr,
    jfloat x,
    jfloat y,
    jfloat z,
    jbyte enum_vector
) {
    auto* matrix = asPointer<COMatrix4x4>(ptr);
    
    switch (enum_vector) {
        case 0:
            matrix->position = {x, y, z};
            break;
        case 1:
            matrix->rotation = {x, y, z};
            break;
        case 2:
            matrix->scale = {x, y, z};
            break;
    }
}
extern "C"
JNIEXPORT void JNICALL
Java_good_damn_common_matrices_COMatrix4x4_invalidateScaleRotation(
    JNIEnv *env,
    jobject thiz,
    jlong ptr
) {
    asPointer<COMatrix4x4>(ptr)->invalidateScaleRotation();
}
extern "C"
JNIEXPORT void JNICALL
Java_good_damn_common_matrices_COMatrix4x4_invalidatePosition(
    JNIEnv *env,
    jobject thiz,
    jlong ptr
) {
    asPointer<COMatrix4x4>(ptr)->invalidatePosition();
}