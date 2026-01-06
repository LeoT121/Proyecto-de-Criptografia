#include "toy_cipher.h"
#include "spbox.h"
#include <cstdint>

static inline uint8_t sub_bytes(uint8_t x, const std::array<uint8_t, 16> & sp) {
    uint8_t left = (x >> 4) & 0x0F;
    uint8_t right = x & 0x0F;
    return static_cast<uint8_t>((sp[left] << 4) | sp[right]);
}

static inline uint8_t permute_bits(uint8_t x, const std::array<uint8_t, 8> & sp) {
    uint8_t y = 0;
    for (int i = 0; i < 8; i++) {
        uint8_t bit = (x >> i) & 1u;
        y |= static_cast<uint8_t>(bit << sp[i]);
    }
    return y;
}

uint8_t toy_encrypt_block(uint8_t plaintext,
                          uint32_t masterKey,
                          const SPBox& sp,
                          int rounds) {
    uint8_t s = plaintext;

    for (int r = 0; r < rounds - 1; r ++) {
        s ^= ((masterKey >> (8 * (3 - r))) & 0xFF);
        s = sub_bytes(s, sp.S);
        s = permute_bits(s, sp.P);
    }

    s ^= (masterKey & 0xFF);
    return s;
}
