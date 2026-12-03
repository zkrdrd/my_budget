#include <uuid7.hpp>
#include <chrono>
#include <cstdio>

namespace uuid7 {

namespace {
constexpr uint64_t kCounterMax = 0xFFF; // 12 бит

uint64_t now_ms() {
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch())
            .count());
}
} // namespace

Generator::Generator() : rng_(std::random_device{}()) {}
Generator::Generator(uint64_t seed) : rng_(seed) {}

Uuid Generator::next() {
    std::lock_guard<std::mutex> lk(mtx_);

    uint64_t ms = now_ms();
    if (ms > last_ms_) {
        last_ms_ = ms;
        counter_ = rng_() & kCounterMax;
    } else if (counter_ < kCounterMax) {
        ++counter_;
    } else {
        ++last_ms_;
        ms = last_ms_;
        counter_ = 0;
    }

    Uuid u;

    // 48 бит: unix_ts_ms, big-endian (bytes[0..5]).
    for (int i = 0; i < 6; ++i)
        u.bytes[i] = static_cast<uint8_t>(ms >> (8 * (5 - i)));

    // 4 бита version = 0111 (7) + 4 старших бита counter.
    u.bytes[6] = 0x70 | static_cast<uint8_t>((counter_ >> 8) & 0x0F);

    // 8 младших бит counter.
    u.bytes[7] = static_cast<uint8_t>(counter_ & 0xFF);

    // 2 бита variant = 10 + 6 бит rand_b.
    uint64_t r = rng_();
    u.bytes[8] = 0x80 | static_cast<uint8_t>((r >> 56) & 0x3F);

    // Остальные 7 байт rand_b (56 бит).
    for (int i = 0; i < 7; ++i)
        u.bytes[9 + i] = static_cast<uint8_t>((r >> (8 * (6 - i))) & 0xFF);

    return u;
}

Uuid Generator::next_static() {
    static Generator g;
    return g.next();
}

Uuid generate() { return Generator::next_static(); }

std::string Uuid::to_string() const {
    char buf[37];
    std::snprintf(buf, sizeof(buf),
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-"
        "%02x%02x-%02x%02x%02x%02x%02x%02x",
        bytes[0],  bytes[1],  bytes[2],  bytes[3],
        bytes[4],  bytes[5],  bytes[6],  bytes[7],
        bytes[8],  bytes[9],  bytes[10], bytes[11],
        bytes[12], bytes[13], bytes[14], bytes[15]);
    return buf;
}

std::string to_string(const Uuid& u) { return u.to_string(); }

} // namespace uuid7