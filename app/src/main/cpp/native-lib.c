#include <jni.h>
JNIEXPORT jstring JNICALL
Java_com_contoh_halo_MainActivity_pesanDariC(JNIEnv *env, jobject thiz) {
  return (*env)->NewStringUTF(env, "Halo dari kode C!");
}
