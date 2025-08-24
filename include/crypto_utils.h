#ifndef CRYPTO_UTILS_H
#define CRYPTO_UTILS_H

#include <string>

// Generate RSA key pair, saving public and private keys to files
bool generate_keys(const std::string& pubkey_file, const std::string& privkey_file);

// Sign a text message and save signature to a file (optional, if you want)
bool sign_message(const std::string& privkey_file, const std::string& message, const std::string& sig_file);

// Verify a text message signature from a file (optional)
bool verify_signature(const std::string& pubkey_file, const std::string& message, const std::string& sig_file);

// --- New functions for file signing and verification with Base64 encoded signatures ---

// Sign an entire file, save Base64-encoded signature to sig_file_base64
bool sign_file(const std::string& privkey_file, const std::string& input_file, const std::string& sig_file_base64);

// Verify a file’s Base64-encoded signature
bool verify_file(const std::string& pubkey_file, const std::string& input_file, const std::string& sig_file_base64);

#endif
