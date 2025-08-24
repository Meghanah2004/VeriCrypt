#include "qr_png_utils.h"
#include "qrcodegen.hpp"   // Nayuki QR code library
#include <png.h>           // libpng
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>

// Generate PNG QR code
bool generate_qr_code_png(const std::string& text, const std::string& png_filename) {
    try {
        // Generate QR code matrix (low error correction)
        qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(text.c_str(), qrcodegen::QrCode::Ecc::LOW);

        int size = qr.getSize();
        int scale = 10;    // pixels per QR module
        int border = 4;    // quiet zone in modules
        int img_size = (size + 2 * border) * scale;

        // Create grayscale image buffer (white background)
        std::vector<unsigned char> image(img_size * img_size, 255);

        // Paint black modules
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                if (qr.getModule(x, y)) { // black module
                    int px = (x + border) * scale;
                    int py = (y + border) * scale;
                    for (int dy = 0; dy < scale; ++dy) {
                        for (int dx = 0; dx < scale; ++dx) {
                            image[(py + dy) * img_size + (px + dx)] = 0;
                        }
                    }
                }
            }
        }

        // Write PNG file with libpng
        FILE* fp = fopen(png_filename.c_str(), "wb");
        if (!fp) {
            std::cerr << "Failed to open file for writing PNG: " << png_filename << std::endl;
            return false;
        }

        png_structp png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
        if (!png_ptr) {
            fclose(fp);
            std::cerr << "Failed to create PNG write struct\n";
            return false;
        }

        png_infop info_ptr = png_create_info_struct(png_ptr);
        if (!info_ptr) {
            png_destroy_write_struct(&png_ptr, nullptr);
            fclose(fp);
            std::cerr << "Failed to create PNG info struct\n";
            return false;
        }

        if (setjmp(png_jmpbuf(png_ptr))) {
            png_destroy_write_struct(&png_ptr, &info_ptr);
            fclose(fp);
            std::cerr << "PNG write error\n";
            return false;
        }

        png_init_io(png_ptr, fp);

        // Grayscale image, 8 bits per pixel
        png_set_IHDR(png_ptr, info_ptr, img_size, img_size,
                     8, PNG_COLOR_TYPE_GRAY,
                     PNG_INTERLACE_NONE,
                     PNG_COMPRESSION_TYPE_BASE,
                     PNG_FILTER_TYPE_BASE);

        png_write_info(png_ptr, info_ptr);

        // Write row pointers
        std::vector<png_bytep> row_pointers(img_size);
        for (int i = 0; i < img_size; ++i) {
            row_pointers[i] = (png_bytep)&image[i * img_size];
        }

        png_write_image(png_ptr, row_pointers.data());
        png_write_end(png_ptr, nullptr);

        png_destroy_write_struct(&png_ptr, &info_ptr);
        fclose(fp);

        return true;

    } catch (const std::exception& e) {
        std::cerr << "Exception in generate_qr_code_png: " << e.what() << std::endl;
        return false;
    }
}

// Convert SVG to PNG using system command (e.g. rsvg-convert)
bool convert_svg_to_png(const std::string& svg_file, const std::string& png_file) {
    std::string cmd = "rsvg-convert " + svg_file + " -o " + png_file;
    int ret = system(cmd.c_str());
    if (ret != 0) {
        std::cerr << "Failed to convert SVG to PNG using rsvg-convert\n";
        return false;
    }
    return true;
}
