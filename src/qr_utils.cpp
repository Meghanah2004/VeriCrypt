#include "qr_utils.h"
#include "qrcodegen.hpp"
#include <fstream>
#include <iostream>

using namespace qrcodegen;

bool generate_qr_code_svg(const std::string& text, const std::string& filename) {
    QrCode qr = QrCode::encodeText(text.c_str(), QrCode::Ecc::LOW);

    int size = qr.getSize();
    int scale = 10;
    int border = 4;

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open SVG file for writing: " << filename << "\n";
        return false;
    }

    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" "
            "shape-rendering=\"crispEdges\" "
            "viewBox=\"0 0 " << (size + border * 2) * scale
         << " " << (size + border * 2) * scale << "\">\n";
    file << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n";

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (qr.getModule(x, y)) {
                file << "<rect x=\"" << (x + border) * scale
                     << "\" y=\"" << (y + border) * scale
                     << "\" width=\"" << scale << "\" height=\"" << scale
                     << "\" fill=\"black\"/>\n";
            }
        }
    }

    file << "</svg>\n";
    file.close();
    return true;
}

