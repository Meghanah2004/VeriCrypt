#ifndef REPORT_UTILS_H
#define REPORT_UTILS_H

#pragma once

#include <string>

// Writes a signature verification report to a plain text file
void write_signature_report(
    const std::string& report_file,
    const std::string& signed_file,
    const std::string& sig_file,
    const std::string& pubkey_file,
    const std::string& timestamp_file,
    const std::string& timestamp_sig_file,
    bool signature_valid,
    bool timestamp_valid
);

// Generates a signed PDF report with libharu
bool generate_pdf_report(
    const std::string& pdf_path,
    const std::string& public_key_info,
    const std::string& signature_verification,
    const std::string& timestamp_info
);

#endif // REPORT_UTILS_H
