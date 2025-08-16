LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := client
LOCAL_SRC_FILES := client.c gyroscope.c socket.c comm.c
LOCAL_LDLIBS := -llog -landroid

include $(BUILD_SHARED_LIBRARY)