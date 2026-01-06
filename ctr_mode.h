#pragma once
#include <cstdint>
#include <vector>
#include "spbox.h"

uint8_t  random_counter();

std::vector<uint8_t> ctr_crypt(
    const std::vector<uint8_t>& input,
    uint32_t key,         
    uint8_t initialCounter,
    const SPBox& sp,
    int rounds = 4
);
