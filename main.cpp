#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <openssl/bn.h>

#include "base64.h"
#include "spbox.h"
#include "RSA.h"
#include "ctr_mode.h"

bool gendata() {
    SPBox sp = generate_spbox();
    if(!save_spbox(sp)) {
        std::cerr << "Hubo un problema guardando la permutacion y la SBox.\n";
        return 0;
    }
    std::cout << "Los archivos de permutacion y sbox han sido creados exitosamente.\n";
    return 1;
}

bool genkey() {
    auto [e, n, d] = genkeyRSA();
    if(!saveRSAkeys(e, n, d)) {
        std::cerr << "Hubo un problema guardando las llaves publica y privada.\n";
        return 0;
    }
    std::cout << "Los archivos de llaves publica y privada han sido creados exitosamente.\n";
    return 1;
}

std::vector<uint8_t> readmessage(std::string mfile) {
    std::string s;
    std::ifstream fm(mfile);
    std::vector<uint8_t> plaintext;
    while(std::getline(fm, s)) {
        for(auto & c : s) 
            plaintext.push_back(c);
        plaintext.push_back('\n');
    }
    return plaintext;
}

void save_ciphertext(std::string key, std::string ciphertext) {
    std::ofstream cifile("files/ciphertext.txt");
    cifile << key << '\n' << ciphertext << '\n';
}

void save_keyencoded(BIGNUM * e) {
    std::ofstream pu_key("files/keyencodedRSA.txt");
    if(!pu_key)
        return;
    char * dece = BN_bn2dec(e);
    pu_key << dece << '\n';
}

std::pair<std::vector<uint8_t>, std::vector<uint8_t>> readciphertext(std::string cfile) {
    std::ifstream fm(cfile);
    std::string counter, cipher;
    fm >> counter >> cipher;
    return std::make_pair(base64_decode(counter), base64_decode(cipher));
}

BIGNUM * readkeyRSA(std::string kfile) {
    std::ifstream pu_file(kfile);
    std::string k;
    pu_file >> k;
    BIGNUM * kval = BN_new();
    BN_dec2bn(&kval, k.c_str());
    return kval;
}

bool Alice(char * argv[]) {
    SPBox sp;
    if(!load_spbox(sp, argv[4], argv[5], argv[6], argv[7])) {
        std::cerr << "Hubo un error al cargar los archivos\n";
        return 0;
    }
    auto [e, n] = readpublickey(argv[3]);
    std::vector<uint8_t> plaintext = readmessage(argv[2]);
    auto [k, key] = random_number();
    uint8_t counterIV = random_counter();
    std::vector<uint8_t> ciphertext = ctr_crypt(
        plaintext,
        key,
        counterIV,
        sp,
        4
    );
    std::string ciphertextbase64 = base64_encode(ciphertext);
    std::string keybase64 = base64_encode({counterIV});
    BIGNUM * keyRSAencode = RSAencipher(k, e, n);
    save_ciphertext(keybase64, ciphertextbase64);
    save_keyencoded(keyRSAencode);
    return 1;
}

void saveplaintext(std::vector<uint8_t> plaintext) {
    std::ofstream mfile("files/plaintext.txt");
    for(auto b : plaintext)
        mfile << static_cast<char>(b);
}

bool Bob(char * argv[]) {
    SPBox sp;
    if(!load_spbox(sp, argv[6], argv[7], argv[8], argv[9])) {
        std::cerr << "Hubo un error al cargar los archivos\n";
        return 0;
    }
    auto [d, n] = readprivatekey(argv[4], argv[5]);
    auto [counter, ciphertext] = readciphertext(argv[2]);
    auto k = readkeyRSA(argv[3]);
    auto kval = RSAdecipher(k, d, n);
    uint32_t ktoy = 0;
    for(int i = 0; i < 32; ++ i) {
        if(BN_is_bit_set(kval, i) == 1)
            ktoy |= (1 << i);
    }
    std::vector<uint8_t> plaintext = ctr_crypt(
        ciphertext,
        ktoy,
        counter[0],
        sp,
        4
    );
    saveplaintext(plaintext);
    return 1;
}

int main (int argc, char * argv[]) {
    std::string mode = argv[1];
    if(mode == "gen_RSA") {
        if(!genkey())
            return 1;
        return 0;
    }
    if(mode == "gen_spbox") {
        if(!gendata())
            return 1;
        return 0;
    }
    if(mode == "Alice") {
        Alice(argv);
        return 0;
    }
    Bob(argv);
    return 0;
}