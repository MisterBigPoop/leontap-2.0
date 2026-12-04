#pragma once
#include <cstdint>
#include <cstddef>

struct Vec3 {
    float x, y, z;
};

struct Vec2 {
    float x, y;
};

class EspEngine {
public:
    bool init(const char* lib_name = "libil2cpp.so");
    uintptr_t get_lib_base() const { return lib_base_; }

    template <typename T>
    bool safe_read(uintptr_t addr, T& out) const {
        if (addr == 0 || (addr % alignof(T)) != 0) return false;
        // В продакшне для надёжности оборачивается в signal/mincore/vm проверку
        out = *reinterpret_cast<const T*>(addr);
        return true;
    }

    void tick();

private:
    uintptr_t lib_base_ = 0;
};
