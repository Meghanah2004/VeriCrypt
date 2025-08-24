#ifndef PDF_REPORT_H
#define PDF_REPORT_H

#include <string>

bool generate_pdf_report(
    const std::string& pdf_path,
    const std::string& public_key_info,
    const std::string& qr_png_path,
    const std::string& signature_verification,
    const std::string& timestamp_info
);

#endif
