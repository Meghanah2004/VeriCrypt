#ifndef BASE64_H
#define BASE64_H

#include <string>
#include <vector>

// Encode binary data to a Base64 string
std::string base64_encode(const unsigned char* data, size_t len);

// Decode a Base64 string to binary data
std::vector<unsigned char> base64_decode(const std::string& encoded);

#endif
