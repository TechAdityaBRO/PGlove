cmake_minimum_required(VERSION 3.21)
project(PGloveCefHost LANGUAGES C CXX)

if(NOT WIN32)
  message(FATAL_ERROR "The first native CEF host milestone currently targets Windows x64. Linux and macOS entry points are separate follow-up work.")
endif()

if(NOT DEFINED CEF_ROOT)
  message(FATAL_ERROR "Set CEF_ROOT to an extracted official CEF binary distribution directory.")
endif()
list(APPEND CMAKE_MODULE_PATH "\${CEF_ROOT}/cmake")
find_package(CEF REQUIRED)

# Build the CEF C++ wrapper supplied with the exact CEF binary distribution.
add_subdirectory("\${CEF_LIBCEF_DLL_WRAPPER_PATH}" "\${CMAKE_BINARY_DIR}/libcef_dll_wrapper")

add_executable(PGloveBrowser WIN32
  src/main_win.cc
  src/pglove_app.cc
  src/pglove_client.cc
)
target_compile_features(PGloveBrowser PRIVATE cxx_std_17)
target_include_directories(PGloveBrowser PRIVATE "\${CEF_ROOT}")
target_compile_definitions(PGloveBrowser PRIVATE UNICODE _UNICODE CEF_USE_SANDBOX)
target_link_libraries(PGloveBrowser PRIVATE
  libcef_dll_wrapper
  "\${CEF_LIB_DEBUG}"
  "\${CEF_STANDARD_LIBS}"
)

SET_EXECUTABLE_TARGET_PROPERTIES(PGloveBrowser)
SET_CEF_TARGET_OUT_DIR()
COPY_FILES(PGloveBrowser "\${CEF_BINARY_FILES}" "\${CEF_BINARY_DIR}" "\${CEF_TARGET_OUT_DIR}")
COPY_FILES(PGloveBrowser "\${CEF_RESOURCE_FILES}" "\${CEF_RESOURCE_DIR}" "\${CEF_TARGET_OUT_DIR}")

if(TARGET cef_sandbox)
  target_link_libraries(PGloveBrowser PRIVATE cef_sandbox)
endif()

set_target_properties(PGloveBrowser PROPERTIES
  OUTPUT_NAME "PGlove"
  VS_DEBUGGER_WORKING_DIRECTORY "\${CEF_TARGET_OUT_DIR}"
)
