#ifndef QR_PNG_UTILS_H
#define QR_PNG_UTILS_H

#include <string>

// Generates a PNG QR code image file from the input text
bool generate_qr_code_png(const std::string& text, const std::string& png_filename);

// Converts an SVG file to a PNG file by calling an external tool (e.g. rsvg-convert)
bool convert_svg_to_png(const std::string& svg_file, const std::string& png_file);

#endif // QR_PNG_UTILS_H

