#include "ctr_mode.h"
#include "toy_cipher.h"
#include <random>

static std::mt19937 make_rng() {
    std::random_device rd;
    std::seed_seq seed{ rd(), rd(), rd(), rd(), rd(), rd() };
    return std::mt19937(seed);
}

uint8_t random_counter() {
    static thread_local auto gen = make_rng();
    std::uniform_int_distribution<int> dis(0, 255);
    return static_cast<uint8_t>(dis(gen));
}

static inline uint8_t inc_counter(uint8_t c) {
    return static_cast<uint8_t>(c + 1u);
}

std::vector<uint8_t> ctr_crypt( const std::vector<uint8_t>& input,
                                uint32_t key,
                                uint8_t initialCounter,
                                const SPBox& sp,
                                int rounds) {
    std::vector<uint8_t> output;
    output.reserve(input.size());

    uint8_t ctr = initialCounter;
    for (size_t i = 0; i < input.size(); i++) {
        uint8_t ks = toy_encrypt_block(ctr, key, sp, rounds);
        output.push_back(static_cast<uint8_t>(input[i] ^ ks));
        ctr = inc_counter(ctr);
    }
    return output;
}
