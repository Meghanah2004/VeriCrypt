#include <iostream>
#include <fstream>
#include <string>
#include <filesystem> // <-- ADD THIS
#include <openssl/sha.h>
#include "crypto_utils.h"
#include "timestamp_utils.h"
#include "report_utils.h"
#include "qr_utils.h"
#include "qr_png_utils.h"
#include "pdf_report.h"
#include "visual_hash.h"

std::string compute_sha256_hex(const std::string& input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()), input.length(), hash);

    std::string hex;
    char buf[3];
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        snprintf(buf, sizeof(buf), "%02x", hash[i]);
        hex += buf;
    }
    return hex;
}

int main() {
    const std::string pubkey_file       = "keys/public.pem";
    const std::string privkey_file      = "keys/private.pem";
    const std::string input_file        = "test.txt";
    const std::string signature_file    = "signatures/test.sig";
    const std::string timestamp_file    = "timestamp.txt";
    const std::string timestamp_sig     = "signatures/timestamp.sig";
    const std::string report_file       = "signature_report.txt";
    const std::string qr_svg_file       = "public_key_qr.svg";
    const std::string qr_png_file       = "public_key_qr.png";
    const std::string visual_hash_file  = "visual_hash_grid.png";

    std::cout << "[1] Checking if RSA keys exist...\n";
    if (!std::filesystem::exists(pubkey_file) || !std::filesystem::exists(privkey_file)) {
        std::cout << "🔐 Generating RSA Key Pair...\n";
        if (!generate_keys(pubkey_file, privkey_file)) {
            std::cerr << "❌ Failed to generate keys.\n";
            return 1;
        }
    } else {
        std::cout << "✅ RSA keys already exist. Skipping generation.\n";
    }

    std::cout << "[2] Signing file: " << input_file << "\n";
    if (!sign_file(privkey_file, input_file, signature_file)) {
        std::cerr << "❌ Failed to sign file.\n";
        return 1;
    }

    std::cout << "[3] Verifying signature...\n";
    bool signature_valid = verify_file(pubkey_file, input_file, signature_file);
    std::cout << (signature_valid ? "✅ Signature is valid.\n" : "❌ Signature is INVALID.\n");

    std::cout << "[4] Writing current timestamp to file...\n";
    if (!write_current_timestamp(timestamp_file)) {
        std::cerr << "❌ Failed to write timestamp.\n";
        return 1;
    }

    std::cout << "[5] Signing the timestamp file...\n";
    if (!sign_timestamp(privkey_file, timestamp_file, timestamp_sig)) {
        std::cerr << "❌ Failed to sign timestamp.\n";
        return 1;
    }

    std::cout << "[6] Verifying timestamp signature...\n";
    bool timestamp_valid = verify_timestamp(pubkey_file, timestamp_file, timestamp_sig);
    std::cout << (timestamp_valid ? "✅ Timestamp signature is valid.\n" : "❌ Timestamp signature is INVALID.\n");

    std::cout << "[7] Generating text report...\n";
    write_signature_report(
        report_file,
        input_file,
        signature_file,
        pubkey_file,
        timestamp_file,
        timestamp_sig,
        signature_valid,
        timestamp_valid
    );
    std::cout << "📝 Report written to '" << report_file << "'\n";

    std::cout << "[8] Generating QR code from public key...\n";
    std::ifstream pubkey_stream(pubkey_file);
    if (!pubkey_stream.is_open()) {
        std::cerr << "❌ Could not open public key file: " << pubkey_file << "\n";
        return 1;
    }
    std::string pubkey_content((std::istreambuf_iterator<char>(pubkey_stream)),
                               std::istreambuf_iterator<char>());
    pubkey_stream.close();

    if (!generate_qr_code_svg(pubkey_content, qr_svg_file)) {
        std::cerr << "❌ Failed to generate QR code SVG.\n";
        return 1;
    }
    std::cout << "✅ QR code generated as " << qr_svg_file << "\n";

    if (!convert_svg_to_png(qr_svg_file, qr_png_file)) {
        std::cerr << "❌ Failed to convert SVG to PNG\n";
        return 1;
    }
    std::cout << "✅ PNG QR code generated as " << qr_png_file << "\n";

    std::string signature_status = signature_valid ? "Valid" : "Invalid";
    std::string timestamp_str;
    {
        std::ifstream ts_file(timestamp_file);
        if (ts_file.is_open()) {
            std::getline(ts_file, timestamp_str);
            ts_file.close();
        } else {
            timestamp_str = "Unavailable";
        }
    }

    std::cout << "[9] Generating PDF report...\n";
    bool pdf_result = generate_pdf_report(
        "signature_report.pdf",
        pubkey_content,
        qr_png_file,
        "Signature: " + signature_status,
        "Timestamp: " + timestamp_str
    );

    if (pdf_result) {
        std::cout << "✅ PDF report generated: signature_report.pdf\n";
    } else {
        std::cerr << "❌ Failed to generate PDF report.\n";
        return 1;
    }

    std::cout << "[10] Generating visual hash fingerprint...\n";
    std::string pubkey_hash = compute_sha256_hex(pubkey_content);
    if (generate_visual_hash_grid(pubkey_hash, visual_hash_file)) {
        std::cout << "✅ Visual hash grid generated as " << visual_hash_file << "\n";
    } else {
        std::cerr << "❌ Failed to generate visual hash grid\n";
        return 1;
    }

    return 0;
}
