#ifndef QR_UTILS_H
#define QR_UTILS_H

#include <string>

// Generates a QR code SVG file from input text
bool generate_qr_code_svg(const std::string& text, const std::string& filename);

#endif

