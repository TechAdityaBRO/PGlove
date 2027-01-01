cmake_minimum_required(VERSION 3.21)
project(PGloveCefHost LANGUAGES C CXX)

# CEF helper macros pass Windows paths through nested macro/string calls.
if(POLICY CMP0219)
  cmake_policy(SET CMP0219 NEW)
endif()

if(NOT DEFINED CEF_ROOT)
  message(FATAL_ERROR "Set CEF_ROOT to an extracted official CEF binary distribution directory.")
endif()
if(NOT EXISTS "${CEF_ROOT}/include/cef_app.h" OR
   NOT EXISTS "${CEF_ROOT}/libcef_dll/CMakeLists.txt")
  message(FATAL_ERROR "CEF_ROOT must point to a complete official CEF binary distribution.")
endif()

find_program(CARGO_EXECUTABLE cargo REQUIRED)
find_program(ZIG_EXECUTABLE zig REQUIRED)

# A tiny, allocation-free Zig fast path is linked into every native desktop host.
set(PGLOVE_ZIG_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/../zig-fastpath/url.zig")
set(PGLOVE_ZIG_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/zig-fastpath")
if(WIN32)
  set(PGLOVE_ZIG_LIBRARY "${PGLOVE_ZIG_OUTPUT_DIR}/pglove_fastpath.lib")
else()
  set(PGLOVE_ZIG_LIBRARY "${PGLOVE_ZIG_OUTPUT_DIR}/libpglove_fastpath.a")
endif()
add_custom_command(
  OUTPUT "${PGLOVE_ZIG_LIBRARY}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${PGLOVE_ZIG_OUTPUT_DIR}"
  COMMAND "${ZIG_EXECUTABLE}" build-lib "${PGLOVE_ZIG_SOURCE}"
          -O ReleaseFast -static "-femit-bin=${PGLOVE_ZIG_LIBRARY}"
  DEPENDS "${PGLOVE_ZIG_SOURCE}"
  COMMENT "Building PGlove's cross-platform Zig URL fast path"
  VERBATIM
)
add_custom_target(pglove_fastpath_build DEPENDS "${PGLOVE_ZIG_LIBRARY}")
add_library(PGloveFastPath STATIC IMPORTED GLOBAL)
set_target_properties(PGloveFastPath PROPERTIES IMPORTED_LOCATION "${PGLOVE_ZIG_LIBRARY}")
set(PGLOVE_ADBLOCK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../privacy/adblock-engine")
set(PGLOVE_ADBLOCK_TARGET_DIR "${CMAKE_CURRENT_BINARY_DIR}/rust-adblock")
if(WIN32)
  set(PGLOVE_ADBLOCK_LIBRARY "${PGLOVE_ADBLOCK_TARGET_DIR}/release/pglove_adblock_engine.lib")
else()
  set(PGLOVE_ADBLOCK_LIBRARY "${PGLOVE_ADBLOCK_TARGET_DIR}/release/libpglove_adblock_engine.a")
endif()
add_custom_command(
  OUTPUT "${PGLOVE_ADBLOCK_LIBRARY}"
  COMMAND "${CARGO_EXECUTABLE}" build --release
          --manifest-path "${PGLOVE_ADBLOCK_ROOT}/Cargo.toml"
          --target-dir "${PGLOVE_ADBLOCK_TARGET_DIR}"
  DEPENDS
    "${PGLOVE_ADBLOCK_ROOT}/Cargo.toml"
    "${PGLOVE_ADBLOCK_ROOT}/src/lib.rs"
    "${PGLOVE_ADBLOCK_ROOT}/default-filter-list.txt"
  WORKING_DIRECTORY "${PGLOVE_ADBLOCK_ROOT}"
  COMMENT "Building PGlove's Rust ad-blocking engine"
  VERBATIM
)
add_custom_target(pglove_adblock_build DEPENDS "${PGLOVE_ADBLOCK_LIBRARY}")
add_library(PGloveAdblock STATIC IMPORTED GLOBAL)
set_target_properties(PGloveAdblock PROPERTIES IMPORTED_LOCATION "${PGLOVE_ADBLOCK_LIBRARY}")
list(APPEND CMAKE_MODULE_PATH "${CEF_ROOT}/cmake")
find_package(CEF REQUIRED)

file(TO_CMAKE_PATH "${CEF_BINARY_DIR}" CEF_BINARY_DIR)
file(TO_CMAKE_PATH "${CEF_RESOURCE_DIR}" CEF_RESOURCE_DIR)
add_subdirectory("${CEF_LIBCEF_DLL_WRAPPER_PATH}" "${CMAKE_BINARY_DIR}/libcef_dll_wrapper")

set(CEF_TARGET "PGlove")
SET_CEF_TARGET_OUT_DIR()

# Bundle the optional Dart command bridge, but not the Dart SDK itself.
# The bridge only launches a locally installed SDK after explicit user action.
set(PGLOVE_DART_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../dart-tooling")
set(PGLOVE_DART_TARGET_DIR "${CMAKE_CURRENT_BINARY_DIR}/rust-dart-tooling")
if(WIN32)
  set(PGLOVE_DART_EXECUTABLE "${PGLOVE_DART_TARGET_DIR}/release/pglove-dart.exe")
  set(PGLOVE_DART_STAGED_NAME "pglove-dart.exe")
else()
  set(PGLOVE_DART_EXECUTABLE "${PGLOVE_DART_TARGET_DIR}/release/pglove-dart")
  set(PGLOVE_DART_STAGED_NAME "pglove-dart")
endif()
set(PGLOVE_DART_STAMP "${PGLOVE_DART_TARGET_DIR}/pglove-dart-staged.stamp")
add_custom_command(
  OUTPUT "${PGLOVE_DART_STAMP}"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${PGLOVE_DART_TARGET_DIR}" "${CEF_TARGET_OUT_DIR}"
  COMMAND "${CARGO_EXECUTABLE}" build --release
          --manifest-path "${PGLOVE_DART_ROOT}/Cargo.toml"
          --target-dir "${PGLOVE_DART_TARGET_DIR}"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different
          "${PGLOVE_DART_EXECUTABLE}" "${CEF_TARGET_OUT_DIR}/${PGLOVE_DART_STAGED_NAME}"
  COMMAND "${CMAKE_COMMAND}" -E touch "${PGLOVE_DART_STAMP}"
  DEPENDS "${PGLOVE_DART_ROOT}/Cargo.toml" "${PGLOVE_DART_ROOT}/src/main.rs"
  COMMENT "Building and staging PGlove's optional Dart tooling bridge"
  VERBATIM
)
add_custom_target(pglove_dart_tooling_build DEPENDS "${PGLOVE_DART_STAMP}")


set(PGLOVE_COMMON_SOURCES
  src/pglove_app.cc
  src/pglove_app.h
  src/pglove_client.cc
  src/pglove_client.h
)

if(OS_WINDOWS)
  file(TO_CMAKE_PATH "${CEF_LIB_DEBUG}" CEF_LIB_DEBUG_CMAKE)
  file(TO_CMAKE_PATH "${CEF_LIB_RELEASE}" CEF_LIB_RELEASE_CMAKE)
  ADD_LOGICAL_TARGET("libcef_lib" "${CEF_LIB_DEBUG_CMAKE}" "${CEF_LIB_RELEASE_CMAKE}")
  if(NOT USE_SANDBOX)
    message(FATAL_ERROR "PGlove Windows builds require the CEF sandbox bootstrap. Configure with -DUSE_SANDBOX=ON.")
  endif()

  add_library(${CEF_TARGET} SHARED
    ${PGLOVE_COMMON_SOURCES}
    src/main_win.cc
  )
  SET_LIBRARY_TARGET_PROPERTIES(${CEF_TARGET})
  COPY_SINGLE_FILE(${CEF_TARGET}
    "${CEF_BINARY_DIR}/bootstrap.exe"
    "${CEF_TARGET_OUT_DIR}/${CEF_TARGET}.exe")
  target_compile_definitions(${CEF_TARGET} PRIVATE CEF_USE_BOOTSTRAP UNICODE _UNICODE)
  target_link_libraries(${CEF_TARGET} PRIVATE PGloveAdblock PGloveFastPath libcef_lib libcef_dll_wrapper ${CEF_STANDARD_LIBS} bcrypt userenv ws2_32 advapi32 synchronization ntdll kernel32)
  add_dependencies(${CEF_TARGET} pglove_adblock_build pglove_fastpath_build pglove_dart_tooling_build)
  COPY_FILES("${CEF_TARGET}" "${CEF_BINARY_FILES}" "${CEF_BINARY_DIR}" "${CEF_TARGET_OUT_DIR}")
  COPY_FILES("${CEF_TARGET}" "${CEF_RESOURCE_FILES}" "${CEF_RESOURCE_DIR}" "${CEF_TARGET_OUT_DIR}")
  SET_LPAC_ACLS("${CEF_TARGET}")

elseif(OS_LINUX)
  ADD_LOGICAL_TARGET("libcef_lib" "${CEF_LIB_DEBUG}" "${CEF_LIB_RELEASE}")
  find_package(X11 REQUIRED)
  add_executable(${CEF_TARGET}
    ${PGLOVE_COMMON_SOURCES}
    src/main_linux.cc
  )
  SET_EXECUTABLE_TARGET_PROPERTIES(${CEF_TARGET})
  target_link_libraries(${CEF_TARGET} PRIVATE PGloveAdblock PGloveFastPath libcef_lib libcef_dll_wrapper ${CEF_STANDARD_LIBS} X11::X11 ${CMAKE_DL_LIBS} pthread m rt)
  add_dependencies(${CEF_TARGET} pglove_adblock_build pglove_fastpath_build pglove_dart_tooling_build)
  set_target_properties(${CEF_TARGET} PROPERTIES
    INSTALL_RPATH "$ORIGIN"
    BUILD_WITH_INSTALL_RPATH TRUE
  )
  COPY_FILES("${CEF_TARGET}" "${CEF_BINARY_FILES}" "${CEF_BINARY_DIR}" "${CEF_TARGET_OUT_DIR}")
  COPY_FILES("${CEF_TARGET}" "${CEF_RESOURCE_FILES}" "${CEF_RESOURCE_DIR}" "${CEF_TARGET_OUT_DIR}")

elseif(OS_MACOSX OR OS_MAC)
  enable_language(OBJCXX)

  set(PGLOVE_APP "${CEF_TARGET}.app")
  set(EXECUTABLE_NAME "${CEF_TARGET}")
  set(PRODUCT_NAME "${CEF_TARGET}")
  set(PGLOVE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/mac/Info.plist.in")

  add_executable(${CEF_TARGET} MACOSX_BUNDLE
    ${PGLOVE_COMMON_SOURCES}
    src/main_mac.mm
  )
  SET_EXECUTABLE_TARGET_PROPERTIES(${CEF_TARGET})
  target_compile_features(${CEF_TARGET} PRIVATE cxx_std_20)
  target_compile_definitions(${CEF_TARGET} PRIVATE CEF_USE_SANDBOX)
  target_link_libraries(${CEF_TARGET} PRIVATE PGloveAdblock PGloveFastPath libcef_dll_wrapper ${CEF_STANDARD_LIBS})
  add_dependencies(${CEF_TARGET} pglove_adblock_build pglove_fastpath_build pglove_dart_tooling_build)
  set_target_properties(${CEF_TARGET} PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${PGLOVE_INFO_PLIST}"
    MACOSX_BUNDLE_BUNDLE_NAME "PGlove"
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.techadityabro.pglove"
  )
  COPY_MAC_FRAMEWORK("${CEF_TARGET}" "${CEF_BINARY_DIR}"
    "${CEF_TARGET_OUT_DIR}/${PGLOVE_APP}")

  foreach(_suffix_list ${CEF_HELPER_APP_SUFFIXES})
    string(REPLACE ":" ";" _suffix_list "${_suffix_list}")
    list(GET _suffix_list 0 _name_suffix)
    list(GET _suffix_list 1 _target_suffix)
    list(GET _suffix_list 2 _plist_suffix)
    set(_helper_target "PGlove_Helper${_target_suffix}")
    set(_helper_name "PGlove Helper${_name_suffix}")
    set(_helper_plist "${CMAKE_CURRENT_BINARY_DIR}/Helper-Info${_target_suffix}.plist")
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/mac/Helper-Info.plist.in" _plist)
    string(REPLACE [=[${MACOSX_BUNDLE_EXECUTABLE_NAME}]=] "${_helper_name}" _plist "${_plist}")
    string(REPLACE [=[${PRODUCT_NAME}]=] "${_helper_name}" _plist "${_plist}")
    string(REPLACE [=[${BUNDLE_ID_SUFFIX}]=] "${_plist_suffix}" _plist "${_plist}")
    file(WRITE "${_helper_plist}" "${_plist}")

    add_executable(${_helper_target} MACOSX_BUNDLE src/main_mac_helper.mm)
    target_compile_features(${_helper_target} PRIVATE cxx_std_20)
    target_compile_definitions(${_helper_target} PRIVATE CEF_USE_SANDBOX)
    target_include_directories(${_helper_target} PRIVATE "${CEF_ROOT}")
    target_link_libraries(${_helper_target} PRIVATE libcef_dll_wrapper ${CEF_STANDARD_LIBS})
    set_target_properties(${_helper_target} PROPERTIES
      OUTPUT_NAME "${_helper_name}"
      MACOSX_BUNDLE_INFO_PLIST "${_helper_plist}"
      RUNTIME_OUTPUT_DIRECTORY "${CEF_TARGET_OUT_DIR}"
    )
    add_dependencies(${CEF_TARGET} ${_helper_target})
    add_custom_command(TARGET ${CEF_TARGET} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CEF_TARGET_OUT_DIR}/${_helper_name}.app"
        "${CEF_TARGET_OUT_DIR}/${PGLOVE_APP}/Contents/Frameworks/${_helper_name}.app"
      VERBATIM
    )
  endforeach()
else()
  message(FATAL_ERROR "Unsupported CEF target platform: ${CMAKE_SYSTEM_NAME}")
endif()

target_compile_features(${CEF_TARGET} PRIVATE cxx_std_20)
target_include_directories(${CEF_TARGET} PRIVATE "${CEF_ROOT}")
