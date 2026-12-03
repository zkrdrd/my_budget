#pragma once

#include <array>
#include <cstdint>
#include <mutex>
#include <random>
#include <string>

namespace uuid7 {

// 128-битный UUID в «сыром» виде.
struct Uuid {
    std::array<uint8_t, 16> bytes{};

    // Строка формата 8-4-4-4-12 (36 символов, нижний регистр).
    std::string to_string() const;

    bool operator==(const Uuid& o) const noexcept { return bytes == o.bytes; }
    bool operator!=(const Uuid& o) const noexcept { return !(*this == o); }
    bool operator<(const Uuid& o) const noexcept { return bytes < o.bytes; }
};

// Генератор UUIDv7 (RFC 9562).
// Монотонный в рамках одного экземпляра: до 4096 ID / мс.
// При переполнении счётчика виртуально «сдвигает» время вперёд,
// чтобы сохранить монотонность и уникальность.
class Generator {
public:
    Generator();
    explicit Generator(uint64_t seed);

    Uuid next();

    // Глобальный потокобезопасный экземпляр.
    static Uuid next_static();

private:
    std::mutex      mtx_;
    uint64_t        last_ms_ = 0;
    uint64_t        counter_ = 0;   // 12 бит
    std::mt19937_64 rng_;
};

// Удобные функции поверх статического генератора.
Uuid        generate();
std::string to_string(const Uuid& u);

} // namespace uuid7