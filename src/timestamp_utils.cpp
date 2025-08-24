#include <iostream>
#include <fstream>
#include <ctime>
#include <string>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/err.h>
#include <openssl/sha.h>

#include "base64.h"

void print_openssl_error();  // Declared elsewhere

// Write current timestamp to a file
bool write_current_timestamp(const std::string& timestamp_file) {
    std::ofstream out(timestamp_file);
    if (!out) {
        std::cerr << "Failed to open timestamp file: " << timestamp_file << "\n";
        return false;
    }

    time_t now = time(nullptr);
    char* dt = ctime(&now);
    out << "Timestamp: " << dt;
    out.close();
    return true;
}

// Sign the timestamp file
bool sign_timestamp(const std::string& privkey_file, const std::string& timestamp_file, const std::string& sig_file) {
    FILE* priv_fp = fopen(privkey_file.c_str(), "rb");
    if (!priv_fp) {
        std::cerr << "Failed to open private key.\n";
        return false;
    }
    RSA* rsa = PEM_read_RSAPrivateKey(priv_fp, nullptr, nullptr, nullptr);
    fclose(priv_fp);
    if (!rsa) {
        print_openssl_error();
        return false;
    }

    std::ifstream in(timestamp_file, std::ios::binary);
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(content.c_str()), content.size(), hash);

    unsigned int sig_len = RSA_size(rsa);
    unsigned char* sig = new unsigned char[sig_len];

    if (!RSA_sign(NID_sha256, hash, SHA256_DIGEST_LENGTH, sig, &sig_len, rsa)) {
        print_openssl_error();
        delete[] sig;
        RSA_free(rsa);
        return false;
    }

    std::string sig_b64 = base64_encode(sig, sig_len);
    delete[] sig;
    RSA_free(rsa);

    std::ofstream out(sig_file);
    out << sig_b64;
    out.close();

    return true;
}

// Verify signed timestamp
bool verify_timestamp(const std::string& pubkey_file, const std::string& timestamp_file, const std::string& sig_file) {
    FILE* pub_fp = fopen(pubkey_file.c_str(), "rb");
    if (!pub_fp) {
        std::cerr << "Failed to open public key.\n";
        return false;
    }
    RSA* rsa = PEM_read_RSA_PUBKEY(pub_fp, nullptr, nullptr, nullptr);
    fclose(pub_fp);
    if (!rsa) {
        print_openssl_error();
        return false;
    }

    std::ifstream in(timestamp_file, std::ios::binary);
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(content.c_str()), content.size(), hash);

    std::ifstream sig_in(sig_file);
    std::string sig_b64((std::istreambuf_iterator<char>(sig_in)), std::istreambuf_iterator<char>());
    sig_in.close();

    auto sig = base64_decode(sig_b64);
    int valid = RSA_verify(NID_sha256, hash, SHA256_DIGEST_LENGTH, sig.data(), sig.size(), rsa);
    RSA_free(rsa);

    return valid == 1;
}
