set (ENGINE_NAME "Sirius")

# Gather source files (TODO Add more CMake files and subdirs)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "include/*.h" "source/*.h" "source/*.cpp")

# Create Shared Library
add_library(${ENGINE_NAME} SHARED ${SOURCES})

# Include directories needed for the engine compilation
target_include_directories(${ENGINE_NAME} 
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third-party/spdlog/include
        ${CMAKE_CURRENT_BINARY_DIR}
)

# Hide the engine symbols by default
set_target_properties(${ENGINE_NAME} PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)

# Generate export header
include(GenerateExportHeader)
generate_export_header(${ENGINE_NAME}
    EXPORT_MACRO_NAME SIRIUS_API
    NO_EXPORT_MACRO_NAME SIRIUS_INTERNAL
    DEPRECATED_MACRO_NAME SIRIUS_DEPRECATED
    STATIC_DEFINE SIRIUS_STATIC_DEFINE
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/sirius_export.h
)

# Make the generated header available to the library and its consumers.
target_include_directories(${ENGINE_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:include>
)

# Install the generated header for external consumers.
install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/sirius_export.h
    DESTINATION include
)

target_compile_definitions(${ENGINE_NAME} 
    PRIVATE 
        SIRIUS_BINARY_DIR=\"${CMAKE_BINARY_DIR}\"
)

add_subdirectory(configs)