// ... (Core C ABI & solver dispatch implementation omitted in public showcase)

#include "rendering/bridge/comet_layout_bridge.h"

#if defined(COMET_JNI_ENABLED)
#include <jni.h>

extern "C" {

JNIEXPORT jint JNICALL Java_comet_layout_CometNativeLayoutBridge_solveBatchNative(
    JNIEnv* env,
    jclass /*clazz*/,
    jfloatArray bufferArray,
    jint floatCount) {
    if (!env || !bufferArray || floatCount <= 0) {
        return -1;
    }
    jboolean isCopy = JNI_FALSE;
    void* rawPtr = env->GetPrimitiveArrayCritical(bufferArray, &isCopy);
    if (!rawPtr) {
        return -2;
    }
    comet_layout_solve_batch(static_cast<float*>(rawPtr), floatCount);
    env->ReleasePrimitiveArrayCritical(bufferArray, rawPtr, 0);
    return 0;
}

JNIEXPORT jint JNICALL Java_comet_layout_CometNativeLayoutBridge_solveBatchDirectNative(
    JNIEnv* env,
    jclass /*clazz*/,
    jobject directBuffer,
    jint floatCount) {
    if (!env || !directBuffer || floatCount <= 0) {
        return -1;
    }
    void* addr = env->GetDirectBufferAddress(directBuffer);
    if (!addr) {
        return -2;
    }
    comet_layout_solve_batch(static_cast<float*>(addr), floatCount);
    return 0;
}

} // extern "C"
#endif
