#include <openssl/bn.h>
#include <random>
#include <bits/chrono.h>
#include <fstream>
#include <tuple>

std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());

BIGNUM * random_prime(int bits) {
    BIGNUM * prime = BN_new();
    BN_generate_prime_ex(prime, bits, 0, NULL, NULL, NULL);
    return prime;
}

BIGNUM * random_number_random_bits(int bits) {
    BIGNUM * number = BN_new();
    std::uniform_int_distribution<int> distribution(2, bits - 1);
    int random_number_bits = distribution(rng);
    BN_rand(number, random_number_bits, 0, 0);
    return number;
}

std::tuple<BIGNUM *, BIGNUM *, BIGNUM *> genkeyRSA(int bits) {
    BIGNUM * p = random_prime(bits), * tempp = BN_new();
    BIGNUM * q = BN_new(), * tempq = BN_new();
    BIGNUM * n = BN_new();
    BIGNUM * phi = BN_new();
    BIGNUM * e = BN_new();
    BIGNUM * d = BN_new();
    BIGNUM * t1 = BN_new(), *t2 = BN_new(), *gcd = BN_new();
    BN_dec2bn(&t1, "3");
    BN_dec2bn(&t2, "65537");
    BN_CTX * temp = BN_CTX_new();
    do {
        q = random_prime(bits);
    } while(BN_cmp(p, q) == 0);
    BN_mul(n, p, q, temp);
    BN_sub(tempp, p, BN_value_one());
    BN_sub(tempq, q, BN_value_one());
    BN_mul(phi, tempp, tempq, temp);
    int bitsphi = BN_num_bits(phi);
    do {
        e = random_number_random_bits(bitsphi);
        BN_gcd(gcd, e, phi, temp);
    } while(BN_cmp(e, t1) == 0 || BN_cmp(e, t2) == 0 || BN_is_one(gcd) == 0);
    BN_mod_inverse(d, e, phi, temp);
    BN_free(tempp);
    BN_free(tempq);
    BN_free(p);
    BN_free(q);
    BN_free(phi);
    BN_free(t1);
    BN_free(t2);
    BN_free(gcd);
    BN_CTX_free(temp);
    return std::make_tuple(e, n, d);
}

bool saveRSAkeys(BIGNUM * e, BIGNUM * n, BIGNUM * d){
    std::ofstream pu_key("files/RSApublickey.txt"), pr_key("files/RSAprivatekey.txt");
    if(!pu_key || !pr_key)
        return false;
    char * dece = BN_bn2dec(e);
    char * decn = BN_bn2dec(n);
    char * decd = BN_bn2dec(d);
    pu_key << dece << '\n' << decn << '\n';
    pr_key << decd << '\n';
    return true;
}

std::pair<BIGNUM *, uint32_t> random_number(int bits) {
    BIGNUM * number = BN_new();
    BN_rand(number, bits, 0, 0);
    uint32_t numint = 0;
    for(int i = 0; i < 32; ++ i) {
        if(BN_is_bit_set(number, i) == 1)
            numint |= (1 << i);
    }
    return std::make_pair(number, numint);
}

BIGNUM * binary_exponentiation(BIGNUM * base, BIGNUM * exp, BIGNUM * mod) {
    int num_bits = BN_num_bits(exp);
    BIGNUM * ans = BN_new();
    BN_one(ans);
    BN_CTX * temp = BN_CTX_new();
    for(int i = 0; i < num_bits; ++ i) {
        if(BN_is_bit_set(exp, i) == 1)
            BN_mod_mul(ans, ans, base, mod, temp);
        BN_mod_mul(base, base, base, mod, temp);
    }
    return ans;
}

BIGNUM * RSAencipher(BIGNUM * r, BIGNUM * e, BIGNUM * n) {
    return binary_exponentiation(r, e, n);
}

BIGNUM * RSAdecipher(BIGNUM * c, BIGNUM * d, BIGNUM * n) {
    return binary_exponentiation(c, d, n);
}

std::pair<BIGNUM *, BIGNUM *> readpublickey(std::string pu_key) {
    std::ifstream pu_file(pu_key);
    std::string es, ns;
    pu_file >> es >> ns;
    BIGNUM * e = BN_new();
    BIGNUM * n = BN_new();
    BN_dec2bn(&e, es.c_str());
    BN_dec2bn(&n, ns.c_str());
    return std::make_pair(e, n);
}

std::pair<BIGNUM *, BIGNUM *> readprivatekey(std::string pu_key, std::string pri_key) {
    auto [e, n] = readpublickey(pu_key);
    std::ifstream pu_file(pri_key);
    std::string ed;
    pu_file >> ed;
    BIGNUM * d = BN_new();
    BN_dec2bn(&d, ed.c_str());
    return std::make_pair(d, n);
}