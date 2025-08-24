#ifndef TIMESTAMP_UTILS_H
#define TIMESTAMP_UTILS_H

#include <string>

// Write current time to timestamp file
bool write_current_timestamp(const std::string& timestamp_file);

// Sign the timestamp file with private key
bool sign_timestamp(const std::string& privkey_file, const std::string& timestamp_file, const std::string& sig_file);

// Verify signed timestamp using public key
bool verify_timestamp(const std::string& pubkey_file, const std::string& timestamp_file, const std::string& sig_file);

#endif
