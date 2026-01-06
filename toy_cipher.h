#include <cstdint>
#include "spbox.h"

uint8_t toy_encrypt_block(uint8_t plaintext,
                          uint32_t masterKey,   // 🔑 32 bits
                          const SPBox& sp,
                          int rounds = 4);
