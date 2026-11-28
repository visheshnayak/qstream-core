#include <iostream>
#include <cstdint>
#include <bitset>

constexpr std::uint32_t ENABLE_DEVICE = (1u << 0);
constexpr std::uint32_t ENABLE_INTERRUPT = (1u << 1);

constexpr std::uint32_t MASK_MODE = 0b00011100u;
constexpr std::uint32_t MASK_SPEED = 0b11100000u;

void device_enable(uint32_t& config) {
    config |= ENABLE_DEVICE;
}

void device_enable_interrupt(uint32_t& config) {
    config |= ENABLE_INTERRUPT;
}

void set_mode(uint32_t& config, uint32_t mode) {
    config = (config & ~(MASK_MODE)) | (mode << 2);
}

void set_speed(uint32_t& config, uint32_t speed) {
    config = (config & ~(MASK_SPEED)) | (speed << 5);
}

uint32_t extract_mode(uint32_t& config) {
    uint32_t mode = (config & MASK_MODE);
    mode = mode >> 2;
    return mode;
}

void toggle_interrupt(uint32_t& config) {
    config ^= ENABLE_INTERRUPT;
}

int main() {
    uint32_t config = 0x00000000;
    std::cout << "config orig : " << std::bitset<32>(config) << "\n";

    device_enable(config);
    std::cout << "config device enable : " << std::bitset<32>(config) << "\n";

    device_enable_interrupt(config);
    std::cout << "config enable interrupt : " << std::bitset<32>(config) << "\n";

    set_mode(config, uint8_t{6});
    std::cout << "config set mode : " << std::bitset<32>(config) << "\n";

    set_speed(config, uint8_t{7});
    std::cout << "config set speed : " << std::bitset<32>(config) << "\n";

    uint32_t mode = extract_mode(config);
    std::cout << "mode: " << std::bitset<4>(mode) << "\n";

    toggle_interrupt(config);
    std::cout << "config toggle interrupt : " << std::bitset<32>(config) << "\n";

    return 0;
}