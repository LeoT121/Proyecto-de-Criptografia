#pragma once
#include <array>
#include <cstdint>
#include <string>

struct SPBox {
    std::array<uint8_t, 16> S{};
    std::array<uint8_t, 16> SI{};
    std::array<uint8_t, 8>  P{};
    std::array<uint8_t, 8>  PI{};
};

SPBox generate_spbox();

bool save_spbox(const SPBox& t,
                const std::string& sFile = "files/S.txt",
                const std::string& siFile = "files/SI.txt",
                const std::string& pFile = "files/P.txt",
                const std::string& piFile = "files/PI.txt");

bool load_spbox(SPBox& t,
                const std::string& sFile = "files/S.txt",
                const std::string& siFile = "files/SI.txt",
                const std::string& pFile = "files/P.txt",
                const std::string& piFile = "files/PI.txt");
