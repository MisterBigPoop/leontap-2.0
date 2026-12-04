#include "esp.h"
#include "offsets.h"
#include "imgui.h"
#include <android/log.h>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <algorithm>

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

void EspEngine::set_player_list(const std::vector<uintptr_t>& players) {
    std::lock_guard<std::mutex> lock(mtx_);
    player_ptrs_ = players;
}

Vec3 EspEngine::read_bone_pos(uintptr_t biped_map, ptrdiff_t bone_offset) const {
    Vec3 pos{};
    uintptr_t bone_obj = 0;
    if (!safe_read(biped_map + bone_offset, bone_obj) || bone_obj == 0) {
        return pos;
    }

    uintptr_t native_ptr = 0;
    if (safe_read(bone_obj + Offsets::Transform_CachedPtr, native_ptr) && native_ptr != 0) {
        safe_read(native_ptr, pos);
    }
    return pos;
}

bool EspEngine::world_to_screen(const Vec3& world, Vec2& out_screen, int width, int height) const {
    if (lib_base_ == 0 || width <= 0 || height <= 0) return false;

    using GetMainFn = uintptr_t (*)();
    using WtsFn = Vec3 (*)(uintptr_t cam, Vec3 pos, int eye);

    auto get_main = reinterpret_cast<GetMainFn>(lib_base_ + Offsets::RVA_Camera_GetMain);
    auto wts = reinterpret_cast<WtsFn>(lib_base_ + Offsets::RVA_WorldToScreenPoint);

    if (!get_main || !wts) return false;
    uintptr_t cam = get_main();
    if (cam == 0) return false;

    Vec3 scr = wts(cam, world, 2);
    if (scr.z <= 0.01f) return false;

    out_screen.x = scr.x;
    out_screen.y = static_cast<float>(height) - scr.y;
    return std::isfinite(out_screen.x) && std::isfinite(out_screen.y);
}

void EspEngine::tick(int screen_w, int screen_h) {
    if (lib_base_ == 0) {
        init();
        return;
    }

    std::vector<uintptr_t> local_ptrs;
    {
        std::lock_guard<std::mutex> lock(mtx_);
        local_ptrs = player_ptrs_;
    }

    std::vector<PlayerSnapshot> next_snaps;
    next_snaps.reserve(local_ptrs.size());

    for (uintptr_t player_ptr : local_ptrs) {
        if (player_ptr == 0) continue;

        PlayerSnapshot snap{};
        snap.controller = player_ptr;
        safe_read(player_ptr + Offsets::Player_Team, snap.team);

        uintptr_t biped_map = 0;
        if (safe_read(player_ptr + Offsets::Player_CharacterBiped, biped_map) && biped_map != 0) {
            snap.head_pos = read_bone_pos(biped_map, Offsets::Bone_Head);
            snap.hip_pos = read_bone_pos(biped_map, Offsets::Bone_Hip);
            snap.head_visible = world_to_screen(snap.head_pos, snap.head_screen, screen_w, screen_h);
            snap.hip_visible = world_to_screen(snap.hip_pos, snap.hip_screen, screen_w, screen_h);
        }

        next_snaps.push_back(snap);
    }

    std::lock_guard<std::mutex> lock(mtx_);
    snapshots_ = std::move(next_snaps);
}

void EspEngine::render_overlay(int screen_w, int screen_h) {
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(static_cast<float>(screen_w), static_cast<float>(screen_h));

    ImDrawList* bg = ImGui::GetBackgroundDrawList();

    std::vector<PlayerSnapshot> draw_list;
    EspConfig cfg;
    {
        std::lock_guard<std::mutex> lock(mtx_);
        draw_list = snapshots_;
        cfg = config_;
    }

    for (const auto& p : draw_list) {
        if (cfg.hide_teammates && p.team == cfg.local_team) continue;
        if (!p.head_visible && !p.hip_visible) continue;

        float top_y = p.head_visible ? p.head_screen.y : p.hip_screen.y;
        float bot_y = p.hip_visible ? p.hip_screen.y : (top_y + 80.0f);
        if (bot_y < top_y) std::swap(top_y, bot_y);

        float height = std::max(12.0f, bot_y - top_y);
        float width = height * 0.45f;
        float center_x = p.head_visible ? p.head_screen.x : p.hip_screen.x;
        float left_x = center_x - width * 0.5f;
        float right_x = center_x + width * 0.5f;

        if (cfg.esp_box) {
            bg->AddRect(
                ImVec2(left_x, top_y),
                ImVec2(right_x, bot_y),
                IM_COL32(255, 60, 60, 255),
                0.0f,
                0,
                2.0f
            );
        }

        if (cfg.esp_snaplines) {
            bg->AddLine(
                ImVec2(static_cast<float>(screen_w) * 0.5f, static_cast<float>(screen_h)),
                ImVec2(center_x, bot_y),
                IM_COL32(255, 220, 60, 200),
                1.5f
            );
        }
    }

    if (cfg.show_menu) {
        ImGui::SetNextWindowSize(ImVec2(320, 220), ImGuiCond_FirstUseEver);
        ImGui::Begin("ESP Menu", &cfg.show_menu);
        ImGui::Checkbox("ESP Box", &cfg.esp_box);
        ImGui::Checkbox("Snaplines", &cfg.esp_snaplines);
        ImGui::Checkbox("Hide Teammates", &cfg.hide_teammates);
        int team_val = cfg.local_team;
        if (ImGui::InputInt("Local Team", &team_val)) {
            cfg.local_team = static_cast<int8_t>(team_val);
        }
        ImGui::End();

        std::lock_guard<std::mutex> lock(mtx_);
        config_.show_menu = cfg.show_menu;
        config_.esp_box = cfg.esp_box;
        config_.esp_snaplines = cfg.esp_snaplines;
        config_.hide_teammates = cfg.hide_teammates;
        config_.local_team = cfg.local_team;
    }
}
