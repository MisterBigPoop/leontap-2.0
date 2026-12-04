#include <jni.h>
#include <pthread.h>
#include <unistd.h>
#include <android/log.h>
#include "esp.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "ESP_MOD", __VA_ARGS__)

static EspEngine g_esp;

static void* mod_thread(void* arg) {
    (void)arg;
    LOGI("Mod worker thread started");
    while (true) {
        g_esp.tick();
        usleep(16000); // ~60 Hz
    }
    return nullptr;
}

__attribute__((constructor))
static void on_library_load() {
    pthread_t tid;
    pthread_create(&tid, nullptr, mod_thread, nullptr);
    pthread_detach(tid);
}

extern "C" JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM* vm, void* reserved) {
    (void)vm;
    (void)reserved;
    return JNI_VERSION_1_6;
}
