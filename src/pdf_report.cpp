#include <hpdf.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>


// Error handler for libharu
void error_handler(HPDF_STATUS error_no, HPDF_STATUS detail_no, void* user_data) {
    std::cerr << "libharu error: error_no=" << error_no << ", detail_no=" << detail_no << std::endl;
    throw std::runtime_error("libharu error");
}

bool generate_pdf_report(
    const std::string& pdf_path,
    const std::string& public_key_info,
    const std::string& qr_png_path,
    const std::string& signature_verification,
    const std::string& timestamp_info
) {
    try {
        HPDF_Doc pdf = HPDF_New(error_handler, nullptr);
        if (!pdf) {
            std::cerr << "Failed to create PDF document\n";
            return false;
        }

        HPDF_Page page = HPDF_AddPage(pdf);
        HPDF_Page_SetSize(page, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);
        float width = HPDF_Page_GetWidth(page);
        float height = HPDF_Page_GetHeight(page);
        float y = height - 50;

        // Write Public Key info
        HPDF_Page_BeginText(page);
        HPDF_Font font = HPDF_GetFont(pdf, "Helvetica", nullptr);
        HPDF_Page_SetFontAndSize(page, font, 14);
        HPDF_Page_TextOut(page, 50, y, "Public Key Information:");
        y -= 20;
        HPDF_Page_SetFontAndSize(page, font, 10);

        std::istringstream iss(public_key_info);
        std::string line;
        while (std::getline(iss, line)) {
            HPDF_Page_TextOut(page, 50, y, line.c_str());
            y -= 12;
        }

        // Signature Verification
        y -= 10;
        HPDF_Page_SetFontAndSize(page, font, 12);
        HPDF_Page_TextOut(page, 50, y, signature_verification.c_str());
        y -= 20;

        // Timestamp Info
        HPDF_Page_TextOut(page, 50, y, timestamp_info.c_str());
        y -= 40;

        HPDF_Page_EndText(page);

        // Embed PNG QR Code
        HPDF_Image qr_image = HPDF_LoadPngImageFromFile(pdf, qr_png_path.c_str());
        if (!qr_image) {
            std::cerr << "Failed to load PNG image from: " << qr_png_path << std::endl;
            HPDF_Free(pdf);
            return false;
        }

        float img_width = HPDF_Image_GetWidth(qr_image);
        float img_height = HPDF_Image_GetHeight(qr_image);
        float img_scale = 0.5;  // scale down to 50%
        float img_x = width - img_width * img_scale - 50;
        float img_y = height - img_height * img_scale - 50;

        HPDF_Page_DrawImage(page, qr_image, img_x, img_y, img_width * img_scale, img_height * img_scale);

        // Save and clean up
        HPDF_SaveToFile(pdf, pdf_path.c_str());
        HPDF_Free(pdf);
        return true;

    } catch (const std::exception& e) {
        std::cerr << "Exception generating PDF: " << e.what() << std::endl;
        return false;
    }
}
