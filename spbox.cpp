#include "spbox.h"
#include <random>
#include <fstream>
#include <sstream>
#include <iomanip>

static std::mt19937 make_rng() {
    std::random_device rd;
    std::seed_seq seed{ rd(), rd(), rd(), rd(), rd(), rd() };
    return std::mt19937(seed);
}

static void fisher_yates_shuffle_u8(uint8_t* a, int n, std::mt19937& gen) {
    for (int i = n - 1; i > 0; --i) {
        std::uniform_int_distribution<int> dis(0, i);
        int j = dis(gen);
        std::swap(a[i], a[j]);
    }
}

SPBox generate_spbox() {
    auto gen = make_rng();
    SPBox t;

    for (int i = 0; i < 16; ++i) 
        t.S[i] = static_cast<uint8_t>(i);
    fisher_yates_shuffle_u8(t.S.data(), 16, gen);

    for (int i = 0; i < 16; ++i) 
        t.SI[t.S[i]] = static_cast<uint8_t>(i);

    for (int i = 0; i < 8; ++i) 
        t.P[i] = static_cast<uint8_t>(i);
    fisher_yates_shuffle_u8(t.P.data(), 8, gen);

    for (int i = 0; i < 8; ++i) t.PI[t.P[i]] = static_cast<uint8_t>(i);

    return t;
}

bool save_spbox(const SPBox& t,
                const std::string& sFile,
                const std::string& siFile,
                const std::string& pFile,
                const std::string& piFile) {
    std::ofstream fs(sFile), fsi(siFile), fp(pFile), fpi(piFile);
    if (!fs || !fsi || !fp || !fpi) return false;

    fs  << std::uppercase << std::hex;
    fsi << std::uppercase << std::hex;

    for (int i = 0; i < 16; ++i) {
        fs  << static_cast<int>(t.S[i])  << ' ';
        fsi << static_cast<int>(t.SI[i]) << ' ';
    }

    fp  << std::dec;
    fpi << std::dec;
    for (int i = 0; i < 8; ++i) {
        fp  << static_cast<int>(t.P[i])  << ' ';
        fpi << static_cast<int>(t.PI[i]) << ' ';
    }
    return true;
}

static bool read_hex_list_16(const std::string& path, std::array<uint8_t,16>& out) {
    std::ifstream f(path);
    if (!f) return false;
    for (int i = 0; i < 16; ++i) {
        std::string tok;
        if (!(f >> tok)) return false;
        int v = 0;
        std::stringstream ss;
        ss << std::hex << tok;
        ss >> v;
        if (v < 0 || v > 15) return false;
        out[i] = static_cast<uint8_t>(v);
    }
    return true;
}

static bool read_dec_list_8(const std::string& path, std::array<uint8_t,8>& out) {
    std::ifstream f(path);
    if (!f) return false;
    for (int i = 0; i < 8; ++i) {
        int v = -1;
        if (!(f >> v)) return false;
        if (v < 0 || v > 7) return false;
        out[i] = static_cast<uint8_t>(v);
    }
    return true;
}

bool load_spbox(SPBox& t,
                const std::string& sFile,
                const std::string& siFile,
                const std::string& pFile,
                const std::string& piFile) {
    if (!read_hex_list_16(sFile, t.S)) return false;
    if (!read_hex_list_16(siFile, t.SI)) return false;
    if (!read_dec_list_8(pFile, t.P)) return false;
    if (!read_dec_list_8(piFile, t.PI)) return false;
    return true;
}
