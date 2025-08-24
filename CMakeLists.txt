cmake_minimum_required(VERSION 3.15)
project(DigitalSignatureProject)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =======================
# libharu (hpdf) settings
# =======================
set(LIBHARU_INCLUDE_DIR "/opt/homebrew/Cellar/libharu/2.4.5/include")
set(LIBHARU_LIBRARY "/opt/homebrew/Cellar/libharu/2.4.5/lib/libhpdf.dylib")

# Verify libharu presence
if(NOT EXISTS ${LIBHARU_INCLUDE_DIR}/hpdf.h OR NOT EXISTS ${LIBHARU_LIBRARY})
    message(FATAL_ERROR "libharu not found or incorrect paths. Please install with: brew install libharu")
endif()

# ======================
# Find libpng
# ======================
find_package(PNG REQUIRED)

# =====================
# Find OpenSSL
# =====================
find_package(OpenSSL REQUIRED)

# ======================
# Include directories
# ======================
include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${LIBHARU_INCLUDE_DIR}
)

# =====================
# Executable target
# =====================
add_executable(dsig
    src/main.cpp
    src/crypto_utils.cpp
    src/base64.cpp
    src/timestamp_utils.cpp
    src/report_utils.cpp
    src/qr_utils.cpp
    src/qrcodegen.cpp
    src/qr_png_utils.cpp
    src/pdf_report.cpp
    src/visual_hash.cpp       # ✅ Add this source for visual hash support
)

# =====================
# Link libraries
# =====================
target_link_libraries(dsig
    PRIVATE
        OpenSSL::Crypto
        ${LIBHARU_LIBRARY}
        PNG::PNG             # ✅ Ensure PNG linked for visual hash PNG output
)
