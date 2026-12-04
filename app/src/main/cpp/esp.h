#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <mutex>

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct PlayerSnapshot {
    uintptr_t controller = 0;
    int8_t team = -1;
    Vec3 head_pos{};
    Vec3 hip_pos{};
    Vec2 head_screen{};
    Vec2 hip_screen{};
    bool head_visible = false;
    bool hip_visible = false;
};

struct EspConfig {
    bool show_menu = true;
    bool esp_box = true;
    bool esp_snaplines = false;
    bool hide_teammates = true;
    int8_t local_team = 0;
};

class EspEngine {
public:
    bool init(const char* lib_name = "libil2cpp.so");
    uintptr_t get_lib_base() const { return lib_base_; }

    void set_player_list(const std::vector<uintptr_t>& players);
    void tick(int screen_w, int screen_h);
    void render_overlay(int screen_w, int screen_h);

    EspConfig& config() { return config_; }
    const EspConfig& config() const { return config_; }

    template <typename T>
    bool safe_read(uintptr_t addr, T& out) const {
        if (addr == 0 || (addr % alignof(T)) != 0) return false;
        out = *reinterpret_cast<const T*>(addr);
        return true;
    }

private:
    bool world_to_screen(const Vec3& world, Vec2& out_screen, int width, int height) const;
    Vec3 read_bone_pos(uintptr_t biped_map, ptrdiff_t bone_offset) const;

    uintptr_t lib_base_ = 0;
    EspConfig config_{};
    mutable std::mutex mtx_;
    std::vector<uintptr_t> player_ptrs_;
    std::vector<PlayerSnapshot> snapshots_;
};
