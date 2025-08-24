#ifndef VISUAL_HASH_H
#define VISUAL_HASH_H

#include <string>
#include <vector>

// Prints ASCII visual fingerprint grid from hash
void print_visual_hash_ascii(const std::vector<unsigned char>& hash);

// Saves PNG fingerprint grid (requires libpng)
bool save_visual_hash_png(const std::vector<unsigned char>& hash, const std::string& filename);

// ✅ Add this line to match main.cpp
bool generate_visual_hash_grid(const std::string& hash_hex, const std::string& output_file);

#endif // VISUAL_HASH_H
