#pragma once
#include <openssl/bn.h>
#include <tuple>

std::tuple<BIGNUM *, BIGNUM *, BIGNUM *> genkeyRSA(int bits = 64);

bool saveRSAkeys(BIGNUM * e, BIGNUM * n, BIGNUM * d);

std::pair<BIGNUM *, uint32_t> random_number(int bits = 32);

BIGNUM * RSAencipher(BIGNUM * r, BIGNUM * e, BIGNUM * n);

BIGNUM * RSAdecipher(BIGNUM * r, BIGNUM * d, BIGNUM * n);

std::pair<BIGNUM *, BIGNUM *> readpublickey(std::string file);

std::pair<BIGNUM *, BIGNUM *> readprivatekey(std::string file1, std::string file2);