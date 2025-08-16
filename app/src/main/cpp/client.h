#ifndef CLIENT_H
#define CLIENT_H

#include <android/log.h>
#include <jni.h>

#define LOG_TAG "Made To Race Controller"
#define log_info(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define log_error(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

void throw_general(JNIEnv *env);

#endif