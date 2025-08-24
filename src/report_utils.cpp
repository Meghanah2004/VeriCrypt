#include "report_utils.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>

void write_signature_report(
    const std::string& report_file,
    const std::string& signed_file,
    const std::string& sig_file,
    const std::string& pubkey_file,
    const std::string& timestamp_file,
    const std::string& timestamp_sig_file,
    bool signature_valid,
    bool timestamp_valid
) {
    std::ofstream out(report_file);
    if (!out) {
        std::cerr << "Failed to open report file: " << report_file << "\n";
        return;
    }

    // Get current time for the report
    auto now = std::time(nullptr);
    auto* now_tm = std::localtime(&now);
    std::ostringstream time_ss;
    time_ss << std::put_time(now_tm, "%Y-%m-%d %H:%M:%S");

    out << "---------------------------------------------\n";
    out << "  Digital Signature Verification Report\n";
    out << "---------------------------------------------\n";
    out << "Signed File      : " << signed_file << "\n";
    out << "Signature File   : " << sig_file << "\n";
    out << "Public Key File  : " << pubkey_file << "\n";
    out << "Timestamp File   : " << timestamp_file << "\n";
    out << "Timestamp Sig    : " << timestamp_sig_file << "\n";
    out << "Signature Status : " << (signature_valid ? "✅ VALID" : "❌ INVALID") << "\n";
    out << "Timestamp Status : " << (timestamp_valid ? "✅ VALID" : "❌ INVALID") << "\n";
    out << "Verified On      : " << time_ss.str() << "\n";
    out << "---------------------------------------------\n";
    out.close();
}
