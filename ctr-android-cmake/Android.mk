LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := main
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../SDL/include $(LOCAL_PATH) $(LOCAL_PATH)/include
LOCAL_CFLAGS := -w -DCTR_NATIVE -DCTR_INTERNAL -DCTR_NATIVE_VERSION=\"android-test\" -DCTR_NATIVE_BUILD_ID=\"android-test\"
LOCAL_SRC_FILES := main.c ctr_android_log.c
LOCAL_SHARED_LIBRARIES := SDL3
LOCAL_LDLIBS := -lGLESv3 -llog -landroid -ldl
include $(BUILD_SHARED_LIBRARY)
