#pragma once
#include <chrono>
#include <string>
#include <sstream>
#include <iomanip>

inline uint64_t currentUnixTimestamp() {
    return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
}

inline std::string toHex(uint64_t x){
    std::ostringstream ss;
    ss << std::hex << x;
    return ss.str();
}

inline std::string humanAmount(u256 amount, unsigned decimals) {
    if (decimals == 0) return std::to_string(amount);
    u256 pow = 1;
    for (unsigned i = 0; i < decimals; i++) pow *= 10;
    u256 whole = amount / pow;
    u256 frac = amount % pow;
    std::ostringstream ss;
    ss << whole << "." << std::setw(decimals) << std::setfill('0') << frac;
    return ss.str();
}
