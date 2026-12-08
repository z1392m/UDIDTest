#include <jni.h>
#include "test_id.hpp"

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM*, void*) {
    return JNI_VERSION_1_6;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_offlineqa_TestIdProvider_generate(JNIEnv* env, jclass) {
    const auto value = offlineqa::generate();
    if (!value) {
        jclass type = env->FindClass("java/lang/IllegalStateException");
        if (type != nullptr) {
            env->ThrowNew(type, "Unable to obtain random test bytes");
            env->DeleteLocalRef(type);
        }
        return nullptr;
    }
    return env->NewStringUTF(value->data());
}
