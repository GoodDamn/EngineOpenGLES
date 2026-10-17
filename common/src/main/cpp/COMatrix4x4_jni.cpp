#include <jni.h>
#include "COUtils.h"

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
    auto* created = new math::COMatrix4x4();
    math::matrixMakeIdentity(
        created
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
    delete asPointer<math::COMatrix4x4>(
        ptr
    );
}
extern "C"
JNIEXPORT void JNICALL
Java_good_damn_common_matrices_COMatrix4x4_multiplyMatrix(
    JNIEnv *env,
    jobject thiz,
    jlong ptr1,
    jlong ptr2
) {
    auto* matrixLeft = asPointer<math::COMatrix4x4>(
        ptr1
    );
    
    auto* matrixRight = asPointer<math::COMatrix4x4>(
        ptr2
    );
    
    math::COMatrix4x4 result;
    math::multiplyMatrix(
        matrixLeft,
        matrixRight,
        &result
    );
}