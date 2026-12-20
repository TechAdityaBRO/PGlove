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
add_subdirectory("\${CEF_LIBCEF_DLL_WRAPPER_PATH}" "\${CMAKE_BINARY_DIR}/libcef_dll_wrapper")

set(CEF_TARGET "PGlove")
ADD_LOGICAL_TARGET("libcef_lib" "\${CEF_LIB_DEBUG}" "\${CEF_LIB_RELEASE}")
SET_CEF_TARGET_OUT_DIR()

set(PGLOVE_CEF_SOURCES
  src/main_win.cc
  src/pglove_app.cc
  src/pglove_client.cc
)

if(USE_SANDBOX)
  # CEF's Windows sandbox bootstrap starts the client DLL and passes the
  # sandbox information object into the exported RunWinMain entry point.
  add_library(\${CEF_TARGET} SHARED \${PGLOVE_CEF_SOURCES})
  SET_LIBRARY_TARGET_PROPERTIES(\${CEF_TARGET})
  COPY_SINGLE_FILE(\${CEF_TARGET}
    "\${CEF_BINARY_DIR}/bootstrap.exe"
    "\${CEF_TARGET_OUT_DIR}/\${CEF_TARGET}.exe")
else()
  message(FATAL_ERROR "PGlove requires the CEF Windows sandbox. Configure with -DUSE_SANDBOX=ON.")
endif()

target_compile_features(\${CEF_TARGET} PRIVATE cxx_std_20)
target_compile_definitions(\${CEF_TARGET} PRIVATE CEF_USE_BOOTSTRAP UNICODE _UNICODE)
target_include_directories(\${CEF_TARGET} PRIVATE "\${CEF_ROOT}")
add_dependencies(\${CEF_TARGET} libcef_dll_wrapper)
target_link_libraries(\${CEF_TARGET} PRIVATE
  libcef_lib
  libcef_dll_wrapper
  \${CEF_STANDARD_LIBS}
)

COPY_FILES("\${CEF_TARGET}" "\${CEF_BINARY_FILES}" "\${CEF_BINARY_DIR}" "\${CEF_TARGET_OUT_DIR}")
COPY_FILES("\${CEF_TARGET}" "\${CEF_RESOURCE_FILES}" "\${CEF_RESOURCE_DIR}" "\${CEF_TARGET_OUT_DIR}")
SET_LPAC_ACLS("\${CEF_TARGET}")

set_target_properties(\${CEF_TARGET} PROPERTIES
  OUTPUT_NAME "PGlove"
  RUNTIME_OUTPUT_DIRECTORY "\${CEF_TARGET_OUT_DIR}"
  LIBRARY_OUTPUT_DIRECTORY "\${CEF_TARGET_OUT_DIR}"
)
