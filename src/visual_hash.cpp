#include "visual_hash.h"
#include <png.h>
#include <iostream>
#include <vector>
#include <bitset>
#include <cctype>

// Utility to convert hex string to 256-bit bitset
std::bitset<256> hex_to_bitset(const std::string& hex) {
    std::bitset<256> bits;
    size_t bit_index = 0;

    for (size_t i = 0; i + 1 < hex.size() && bit_index + 8 <= 256; i += 2) {
        if (!isxdigit(hex[i]) || !isxdigit(hex[i + 1])) continue;

        unsigned int byte;
        sscanf(hex.substr(i, 2).c_str(), "%02x", &byte);

        for (int b = 0; b < 8; ++b) {
            bits[bit_index + b] = (byte >> (7 - b)) & 1;
        }
        bit_index += 8;
    }

    return bits;
}

bool generate_visual_hash_grid(const std::string& hash_hex, const std::string& output_file) {
    const int grid_size = 8;   // 8x8 fingerprint = 64 bits
    const int scale = 20;      // each cell is 20x20 pixels
    const int img_size = grid_size * scale;

    std::vector<unsigned char> image(img_size * img_size, 255); // white background

    std::bitset<256> bits = hex_to_bitset(hash_hex);

    // Draw the first 64 bits as black cells
    for (int y = 0; y < grid_size; ++y) {
        for (int x = 0; x < grid_size; ++x) {
            int bit_index = y * grid_size + x;
            if (bits[bit_index]) {
                for (int dy = 0; dy < scale; ++dy) {
                    for (int dx = 0; dx < scale; ++dx) {
                        int px = x * scale + dx;
                        int py = y * scale + dy;
                        image[py * img_size + px] = 0;
                    }
                }
            }
        }
    }

    // Create PNG
    FILE* fp = fopen(output_file.c_str(), "wb");
    if (!fp) {
        std::cerr << "❌ Cannot open file for writing: " << output_file << "\n";
        return false;
    }

    png_structp png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    if (!png_ptr) {
        fclose(fp);
        std::cerr << "❌ Failed to create PNG write struct\n";
        return false;
    }

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr || setjmp(png_jmpbuf(png_ptr))) {
        png_destroy_write_struct(&png_ptr, &info_ptr);
        fclose(fp);
        std::cerr << "❌ Failed to initialize PNG info struct\n";
        return false;
    }

    png_init_io(png_ptr, fp);
    png_set_IHDR(png_ptr, info_ptr, img_size, img_size, 8, PNG_COLOR_TYPE_GRAY,
                 PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_BASE, PNG_FILTER_TYPE_BASE);

    png_write_info(png_ptr, info_ptr);

    std::vector<png_bytep> row_ptrs(img_size);
    for (int i = 0; i < img_size; ++i)
        row_ptrs[i] = (png_bytep)&image[i * img_size];

    png_write_image(png_ptr, row_ptrs.data());
    png_write_end(png_ptr, nullptr);
    png_destroy_write_struct(&png_ptr, &info_ptr);
    fclose(fp);

    return true;
}
