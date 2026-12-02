#include <iostream>
#include <cstdint>
#include <bitset>

constexpr std::uint32_t ENABLE_DEVICE = (1u << 0);
constexpr std::uint32_t ENABLE_INTERRUPT = (1u << 1);

constexpr std::uint32_t MASK_MODE = 0b00011100u;
constexpr std::uint32_t MASK_SPEED = 0b11100000u;

constexpr unsigned MODE_SHIFT = 2;
constexpr unsigned SPEED_SHIFT = 5;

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

const char* get_mode_name(std::uint32_t config) {
    uint32_t mode = (config & MASK_MODE) >> 2;

    switch (mode) {
        case 0:
            return "Idle";
        case 1:
            return "Initialization";
        case 2:
            return "Running";
        case 3:
            return "StandBy";
        case 4:
            return "Diagnostic";
        case 5:
            return "Maintenance";
        case 6:
        case 7:
            return "Reserved";
            
        default:
            return "unknown";
    }
}

void second_compliment() {
    std::int8_t a = 10;
    std::int8_t b = -10;

    std::cout << "a: " << std::bitset<8>(a) << "\n";
    std::cout << "b: " << std::bitset<8>(b) << "\n";

    std::cout << "b: " << std::bitset<8>(a+b) << "\n";
}

std::int8_t decode_temperature(std::uint8_t raw) {
    
}

int main() {
    uint32_t config = 0x00000000;
    std::cout << "config orig : " << std::bitset<32>(config) << "\n";

    device_enable(config);
    std::cout << "config device enable : " << std::bitset<32>(config) << "\n";

    device_enable_interrupt(config);
    std::cout << "config enable interrupt : " << std::bitset<32>(config) << "\n";

    set_mode(config, uint8_t{2});
    std::cout << "config set mode : " << std::bitset<32>(config) << "\n";

    set_speed(config, uint8_t{7});
    std::cout << "config set speed : " << std::bitset<32>(config) << "\n";

    uint32_t mode = extract_mode(config);
    std::cout << "mode: " << std::bitset<4>(mode) << "\n";

    toggle_interrupt(config);
    std::cout << "config toggle interrupt : " << std::bitset<32>(config) << "\n";

    auto e_mode = get_mode_name(config);
    std::cout << "extracted mode: " << e_mode << "\n";

    second_compliment();

    return 0;
}
