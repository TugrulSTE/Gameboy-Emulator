# 1. CMake minimum sürüm ve proje tanımı
cmake_minimum_required(VERSION 3.20)
project(GameBoyEmulator VERSION 0.1.0 LANGUAGES CXX)

# 2. Modern C++20 standardını zorunlu kıl
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 3. Çalıştırılabilir dosyayı ve kaynak dosyalarını tanımla
add_executable(emulator
    src/main.cpp
    src/Bus.cpp
    src/CPU.cpp
)

# 4. Header (.hpp) dosyalarının aranacağı klasörleri belirt
target_include_directories(emulator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 5. Derleyici uyarılarını sıkılaştır (sessiz hataları yakalamak için)
if(MSVC)
    target_compile_options(emulator PRIVATE /W4)
else()
    target_compile_options(emulator PRIVATE -Wall -Wextra -Wpedantic)
endif()