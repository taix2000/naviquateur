cmake_minimum_required(VERSION 3.15)
project(Naviquateur VERSION 1.0.0 LANGUAGES CXX)

# Configuration du compilateur
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

# Chemins de sortie
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Options de build
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_DOCS "Build documentation" OFF)
option(ENABLE_CLANG_TIDY "Enable clang-tidy checks" OFF)
option(ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers" OFF)

# Sanitizers
if(ENABLE_SANITIZERS)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -fsanitize=undefined")
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)

# Dépendances externes
# ============================================

# Trouver les paquets requis
find_package(Threads REQUIRED)

# V8 JavaScript Engine (si disponible)
# find_package(V8)

# OpenSSL for SSL/TLS
find_package(OpenSSL REQUIRED)

# SQLite pour le stockage
find_package(SQLite3)

# JSON library (nlohmann/json)
include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz)
FetchContent_MakeAvailable(json)

# Moteur de rendu
# ============================================
add_library(rendering_engine STATIC
    src/rendering_engine/rendering_engine.h
    # Les implémentations viendront
)

# Service réseau
# ============================================
add_library(network_service STATIC
    src/network/network_service.h
    # Les implémentations viendront
)

# Gestionnaire de sécurité
# ============================================
add_library(security_manager STATIC
    src/security/security_manager.h
    # Les implémentations viendront
)

# Gestionnaire de processus
# ============================================
add_library(process_manager STATIC
    src/multiprocess/process_manager.h
    # Les implémentations viendront
)

# Gestionnaire d'extensions
# ============================================
add_library(extension_manager STATIC
    src/extensions/extension_manager.h
    # Les implémentations viendront
)

# Exécutable principal
# ============================================
add_executable(naviquateur
    src/main.cpp
)

target_link_libraries(naviquateur
    PUBLIC
        Threads::Threads
        OpenSSL::SSL OpenSSL::Crypto
        nlohmann_json
        rendering_engine
        network_service
        security_manager
        process_manager
        extension_manager
)

if(SQLite3_FOUND)
    target_link_libraries(naviquateur PUBLIC SQLite::SQLite)
endif()

# Options de compilation
# ============================================
if(MSVC)
    target_compile_options(naviquateur PRIVATE /W4)
else()
    target_compile_options(naviquateur PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Tests
# ============================================
if(BUILD_TESTS)
    enable_testing()
    
    # Google Test
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/v1.13.0.zip
    )
    FetchContent_MakeAvailable(googletest)
    
    # Tests du moteur de rendu
    add_executable(test_rendering_engine
        tests/test_rendering_engine.cpp
    )
    target_link_libraries(test_rendering_engine
        gtest_main
        rendering_engine
    )
    add_test(NAME RenderingEngineTests COMMAND test_rendering_engine)
    
    # Tests du réseau
    add_executable(test_network
        tests/test_network.cpp
    )
    target_link_libraries(test_network
        gtest_main
        network_service
    )
    add_test(NAME NetworkTests COMMAND test_network)
    
    # Tests de sécurité
    add_executable(test_security
        tests/test_security.cpp
    )
    target_link_libraries(test_security
        gtest_main
        security_manager
    )
    add_test(NAME SecurityTests COMMAND test_security)
endif()

# Documentation
# ============================================
if(BUILD_DOCS)
    find_package(Doxygen REQUIRED)
    
    set(DOXYGEN_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/docs)
    set(DOXYGEN_GENERATE_HTML YES)
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_EXCLUDE_PATTERNS "*/test/*")
    
    doxygen_add_docs(docs 
        ${CMAKE_SOURCE_DIR}/src
        COMMENT "Generating HTML documentation with Doxygen"
    )
endif()

# Installation
# ============================================
install(TARGETS naviquateur
    RUNTIME DESTINATION bin
)

install(DIRECTORY docs/
    DESTINATION share/naviquateur/docs
)

# Résumé de la configuration
# ============================================
message(STATUS "")
message(STATUS "Naviquateur Build Configuration")
message(STATUS "================================")
message(STATUS "CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
message(STATUS "CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS "CMAKE_CXX_COMPILER_VERSION: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "CMAKE_CXX_FLAGS: ${CMAKE_CXX_FLAGS}")
message(STATUS "BUILD_TESTS: ${BUILD_TESTS}")
message(STATUS "BUILD_DOCS: ${BUILD_DOCS}")
message(STATUS "ENABLE_SANITIZERS: ${ENABLE_SANITIZERS}")
message(STATUS "ENABLE_CLANG_TIDY: ${ENABLE_CLANG_TIDY}")
message(STATUS "")

# Afficher les dépendances trouvées
if(OpenSSL_FOUND)
    message(STATUS "OpenSSL: FOUND (${OPENSSL_VERSION})")
else()
    message(STATUS "OpenSSL: NOT FOUND - TLS will not be available")
endif()

if(SQLite3_FOUND)
    message(STATUS "SQLite3: FOUND")
else()
    message(STATUS "SQLite3: NOT FOUND - Database features will be unavailable")
endif()

message(STATUS "")
