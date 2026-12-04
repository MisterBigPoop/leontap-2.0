#include <jni.h>
#include <pthread.h>
#include <unistd.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include "esp.h"
#include "imgui.h"
#include "backends/imgui_impl_opengl3.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "ESP_MOD", __VA_ARGS__)

static EspEngine g_esp;
static bool g_imgui_ready = false;

static void init_imgui_if_needed() {
    if (g_imgui_ready) return;
    if (eglGetCurrentContext() == EGL_NO_CONTEXT) return;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplOpenGL3_Init("#version 300 es");
    g_imgui_ready = true;
    LOGI("ImGui OpenGL3 initialized");
}

// Вызывается из твоего хука кадра/рендера (например, eglSwapBuffers)
extern "C" void on_render_frame(int width, int height) {
    init_imgui_if_needed();
    if (!g_imgui_ready) return;

    g_esp.tick(width, height);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    g_esp.render_overlay(width, height);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

static void* worker_thread(void* arg) {
    (void)arg;
    LOGI("Worker thread started");
    while (true) {
        // Сюда подключается список активных PlayerController из игры
        std::vector<uintptr_t> players;
        g_esp.set_player_list(players);
        sleep(1);
    }
    return nullptr;
}

__attribute__((constructor))
static void on_library_load() {
    pthread_t tid;
    pthread_create(&tid, nullptr, worker_thread, nullptr);
    pthread_detach(tid);
}

extern "C" JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM* vm, void* reserved) {
    (void)vm;
    (void)reserved;
    return JNI_VERSION_1_6;
}
