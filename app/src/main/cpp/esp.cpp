#include "esp.h"
#include "offsets.h"
#include <android/log.h>
#include <fstream>
#include <string>
#include <cstdlib>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "ESP_MOD", __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, "ESP_MOD", __VA_ARGS__)

static uintptr_t find_module_base(const char* target_name) {
    std::ifstream maps("/proc/self/maps");
    if (!maps.is_open()) return 0;

    std::string line;
    while (std::getline(maps, line)) {
        if (line.find(target_name) != std::string::npos) {
            size_t dash = line.find('-');
            if (dash != std::string::npos) {
                std::string addr_hex = line.substr(0, dash);
                return static_cast<uintptr_t>(std::strtoull(addr_hex.c_str(), nullptr, 16));
            }
        }
    }
    return 0;
}

bool EspEngine::init(const char* lib_name) {
    lib_base_ = find_module_base(lib_name);
    if (lib_base_ == 0) {
        LOGW("Module %s not found yet", lib_name);
        return false;
    }
    LOGI("Found %s at base: 0x%lx", lib_name, static_cast<unsigned long>(lib_base_));
    return true;
}

void EspEngine::tick() {
    if (lib_base_ == 0) {
        init();
        return;
    }

    // Пример безопасного чтения полей PlayerController по указателю player_ptr
    uintptr_t player_ptr = 0; // сюда подставляется актуальный адрес объекта PlayerController
    if (player_ptr == 0) return;

    int8_t team = -1;
    uintptr_t biped_map = 0;
    uintptr_t transform_obj = 0;

    if (safe_read(player_ptr + Offsets::Player_Team, team) &&
        safe_read(player_ptr + Offsets::Player_CharacterBiped, biped_map) &&
        safe_read(player_ptr + Offsets::Player_Transform, transform_obj)) {
        // Дальше: чтение костей из biped_map + Offsets::Bone_* и расчёт экрана
        (void)team;
        (void)transform_obj;
    }
}
