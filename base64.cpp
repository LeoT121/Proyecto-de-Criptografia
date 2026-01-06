#include "base64.h"
#include <array>
#include <stdexcept>

static const char B64_TABLE[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

std::string base64_encode(const std::vector<uint8_t>& data) {
    std::string out;
    out.reserve(((data.size() + 2) / 3) * 4);

    size_t i = 0;
    while (i < data.size()) {
        const size_t rem = data.size() - i;
        const uint32_t a = data[i++];
        const uint32_t b = (rem > 1) ? data[i++] : 0;
        const uint32_t c = (rem > 2) ? data[i++] : 0;

        const uint32_t triple = (a << 16) | (b << 8) | c;

        out.push_back(B64_TABLE[(triple >> 18) & 0x3F]);
        out.push_back(B64_TABLE[(triple >> 12) & 0x3F]);
        out.push_back((rem > 1) ? B64_TABLE[(triple >> 6) & 0x3F] : '=');
        out.push_back((rem > 2) ? B64_TABLE[triple & 0x3F] : '=');
    }
    return out;
}

std::vector<uint8_t> base64_decode(const std::string& input) {
    std::array<int, 256> inv{};
    inv.fill(-1);
    for (int i = 0; i < 64; ++i) {
        inv[static_cast<unsigned char>(B64_TABLE[i])] = i;
    }

    std::vector<uint8_t> out;
    out.reserve((input.size() / 4) * 3);

    for (size_t i = 0; i < input.size(); i += 4) {
        const unsigned char c0 = static_cast<unsigned char>(input[i]);
        const unsigned char c1 = static_cast<unsigned char>(input[i + 1]);
        const unsigned char c2 = static_cast<unsigned char>(input[i + 2]);
        const unsigned char c3 = static_cast<unsigned char>(input[i + 3]);

        if (c0 == '=' || c1 == '=') {
            throw std::runtime_error("Base64 invalido: padding en posicion incorrecta.");
        }

        const int v0 = inv[c0];
        const int v1 = inv[c1];
        const int v2 = (c2 == '=') ? 0 : inv[c2];
        const int v3 = (c3 == '=') ? 0 : inv[c3];

        if (v0 < 0 || v1 < 0 || (c2 != '=' && v2 < 0) || (c3 != '=' && v3 < 0)) {
            throw std::runtime_error("Base64 invalido: caracter no permitido.");
        }

        const uint32_t triple = (static_cast<uint32_t>(v0) << 18) |
                                (static_cast<uint32_t>(v1) << 12) |
                                (static_cast<uint32_t>(v2) << 6)  |
                                (static_cast<uint32_t>(v3));

        out.push_back(static_cast<uint8_t>((triple >> 16) & 0xFF));

        if (c2 != '=') {
            out.push_back(static_cast<uint8_t>((triple >> 8) & 0xFF));
        } else {
            if (c3 != '=') {
                throw std::runtime_error("Base64 invalido: padding inconsistente.");
            }
            continue;
        }

        if (c3 != '=') {
            out.push_back(static_cast<uint8_t>(triple & 0xFF));
        }
    }

    return out;
}
