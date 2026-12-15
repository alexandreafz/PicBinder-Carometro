cmake_minimum_required(VERSION 3.16)
project(picbinder-carometro VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
if(MSVC)
    add_compile_options(/utf-8 /W3)
else()
    add_compile_options(-Wall -Wextra)
endif()

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)
add_compile_definitions(APP_VERSION="${PROJECT_VERSION}")

add_library(nucleo STATIC
    src/zip.cpp src/zip.h
    src/planilha.cpp src/planilha.h
    src/lista.cpp src/lista.h
    src/fotos.cpp src/fotos.h
    src/carometro.cpp src/carometro.h
    recursos/fonte.qrc)
target_link_libraries(nucleo PUBLIC Qt6::Gui)
target_include_directories(nucleo PUBLIC src)

add_executable(picbinder-carometro src/main.cpp src/janela.cpp src/janela.h recursos/recursos.qrc)
target_link_libraries(picbinder-carometro PRIVATE nucleo Qt6::Widgets)
if(WIN32)
    enable_language(RC)
    target_sources(picbinder-carometro PRIVATE recursos/carometro.rc)
    set_target_properties(picbinder-carometro PROPERTIES WIN32_EXECUTABLE ON)
endif()

install(TARGETS picbinder-carometro RUNTIME DESTINATION bin)
install(FILES picbinder-carometro.desktop DESTINATION share/applications)
install(FILES recursos/picbinder-carometro.svg DESTINATION share/icons/hicolor/scalable/apps)
install(FILES recursos/carometro.png DESTINATION share/icons/hicolor/256x256/apps RENAME picbinder-carometro.png)

option(TESTES "Compila os testes" OFF)
if(TESTES)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_executable(testes testes/testes.cpp)
    target_link_libraries(testes PRIVATE nucleo Qt6::Test)
    target_compile_definitions(testes PRIVATE DADOS="${CMAKE_SOURCE_DIR}/testes/dados")
    add_test(NAME testes COMMAND testes)
endif()
