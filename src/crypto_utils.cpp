#include <iostream>
#include <fstream>
#include <vector>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>
#include <openssl/sha.h>
#include <iomanip>
#include <sstream>

#include "base64.h"

// Helper function to print OpenSSL errors
void print_openssl_error() {
    unsigned long errCode;
    while ((errCode = ERR_get_error())) {
        char *err = ERR_error_string(errCode, NULL);
        std::cerr << "OpenSSL error: " << err << std::endl;
    }
}

// Helper to read entire file contents into vector<byte>
std::vector<unsigned char> read_file(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) return {};
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0);
    std::vector<unsigned char> buffer(size);
    file.read(reinterpret_cast<char*>(buffer.data()), size);
    return buffer;
}

// Generate RSA key pair and save to files
bool generate_keys(const std::string& pubkey_file, const std::string& privkey_file) {
    int bits = 2048;
    unsigned long e = RSA_F4;
    RSA* rsa = RSA_new();
    BIGNUM* bn = BN_new();
    if (!BN_set_word(bn, e)) {
        std::cerr << "Failed to set exponent\n";
        BN_free(bn);
        RSA_free(rsa);
        return false;
    }
    if (!RSA_generate_key_ex(rsa, bits, bn, NULL)) {
        std::cerr << "Failed to generate RSA key\n";
        BN_free(bn);
        RSA_free(rsa);
        return false;
    }
    BN_free(bn);

    // Save private key
    FILE* priv_fp = fopen(privkey_file.c_str(), "wb");
    if (!priv_fp) {
        std::cerr << "Failed to open private key file for writing: " << privkey_file << std::endl;
        RSA_free(rsa);
        return false;
    }
    if (!PEM_write_RSAPrivateKey(priv_fp, rsa, NULL, NULL, 0, NULL, NULL)) {
        std::cerr << "Failed to write private key\n";
        fclose(priv_fp);
        RSA_free(rsa);
        return false;
    }
    fclose(priv_fp);

    // Save public key
    FILE* pub_fp = fopen(pubkey_file.c_str(), "wb");
    if (!pub_fp) {
        std::cerr << "Failed to open public key file for writing: " << pubkey_file << std::endl;
        RSA_free(rsa);
        return false;
    }
    if (!PEM_write_RSA_PUBKEY(pub_fp, rsa)) {
        std::cerr << "Failed to write public key\n";
        fclose(pub_fp);
        RSA_free(rsa);
        return false;
    }
    fclose(pub_fp);

    RSA_free(rsa);
    return true;
}

// Sign a file and save Base64-encoded signature
bool sign_file(const std::string& privkey_file, const std::string& input_file, const std::string& sig_file_base64) {
    FILE* priv_fp = fopen(privkey_file.c_str(), "rb");
    if (!priv_fp) {
        std::cerr << "Failed to open private key file: " << privkey_file << std::endl;
        return false;
    }
    RSA* rsa_priv = PEM_read_RSAPrivateKey(priv_fp, nullptr, nullptr, nullptr);
    fclose(priv_fp);
    if (!rsa_priv) {
        print_openssl_error();
        return false;
    }

    auto data = read_file(input_file);
    if (data.empty()) {
        std::cerr << "Failed to read input file or file empty: " << input_file << std::endl;
        RSA_free(rsa_priv);
        return false;
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(data.data(), data.size(), hash);

    unsigned int sig_len = RSA_size(rsa_priv);
    unsigned char* sig = new unsigned char[sig_len];

    if (!RSA_sign(NID_sha256, hash, SHA256_DIGEST_LENGTH, sig, &sig_len, rsa_priv)) {
        print_openssl_error();
        RSA_free(rsa_priv);
        delete[] sig;
        return false;
    }

    // Encode signature to Base64 and save
    std::string encoded_sig = base64_encode(sig, sig_len);
    delete[] sig;
    RSA_free(rsa_priv);

    std::ofstream sig_out(sig_file_base64);
    if (!sig_out) {
        std::cerr << "Failed to open signature file: " << sig_file_base64 << std::endl;
        return false;
    }
    sig_out << encoded_sig;
    sig_out.close();

    return true;
}

// Verify a Base64-encoded signature for a file
bool verify_file(const std::string& pubkey_file, const std::string& input_file, const std::string& sig_file_base64) {
    FILE* pub_fp = fopen(pubkey_file.c_str(), "rb");
    if (!pub_fp) {
        std::cerr << "Failed to open public key file: " << pubkey_file << std::endl;
        return false;
    }
    RSA* rsa_pub = PEM_read_RSA_PUBKEY(pub_fp, nullptr, nullptr, nullptr);
    fclose(pub_fp);
    if (!rsa_pub) {
        print_openssl_error();
        return false;
    }

    auto data = read_file(input_file);
    if (data.empty()) {
        std::cerr << "Failed to read input file or file empty: " << input_file << std::endl;
        RSA_free(rsa_pub);
        return false;
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(data.data(), data.size(), hash);

    std::ifstream sig_in(sig_file_base64);
    if (!sig_in) {
        std::cerr << "Failed to open signature file: " << sig_file_base64 << std::endl;
        RSA_free(rsa_pub);
        return false;
    }
    std::string encoded_sig((std::istreambuf_iterator<char>(sig_in)),
                            std::istreambuf_iterator<char>());
    sig_in.close();

    auto sig = base64_decode(encoded_sig);
    if (sig.empty()) {
        std::cerr << "Failed to decode Base64 signature.\n";
        RSA_free(rsa_pub);
        return false;
    }

    int verify = RSA_verify(NID_sha256, hash, SHA256_DIGEST_LENGTH, sig.data(), sig.size(), rsa_pub);
    RSA_free(rsa_pub);

    if (verify == 1) {
        return true;
    } else {
        print_openssl_error();
        return false;
    }
}

// ✅ NEW: Compute SHA-256 hash of a file and return as hex string
std::string sha256_file(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Failed to open file for hashing: " << filename << std::endl;
        return "";
    }

    SHA256_CTX ctx;
    SHA256_Init(&ctx);

    char buffer[4096];
    while (file.good()) {
        file.read(buffer, sizeof(buffer));
        SHA256_Update(&ctx, buffer, file.gcount());
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_Final(hash, &ctx);

    std::ostringstream oss;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }

    return oss.str();
}
