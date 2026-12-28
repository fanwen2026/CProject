cmake_minimum_required(VERSION 3.20)
project(cproject VERSION 0.1.0 LANGUAGES C)

# ------------------------------------------------------------------ standards
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Emit compile_commands.json so cpptools / clangd can resolve includes exactly.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Pin every artifact under build/<preset>/ so .gitignore stays a one-liner.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# -------------------------------------------------------------------- options
option(ENABLE_WERROR     "Treat compiler warnings as errors" OFF)
option(ENABLE_SANITIZERS "Enable AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
option(BUILD_TESTING     "Build unit tests" ON)

# ------------------------------------------------------------------- warnings
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
  -Wall
  -Wextra
  -Wpedantic
  -Wshadow
  -Wformat=2
  -Wcast-qual
  -Wstrict-prototypes
  -Wmissing-prototypes
  -Wvla
  -Wpointer-arith
  $<$<BOOL:${ENABLE_WERROR}>:-Werror>
)

# ----------------------------------------------------------------- sanitizers
if(ENABLE_SANITIZERS)
  add_library(project_sanitizers INTERFACE)
  target_compile_options(project_sanitizers INTERFACE
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
    -g
  )
  target_link_options(project_sanitizers INTERFACE
    -fsanitize=address,undefined
  )
endif()

# ---------------------------------------------------------------- core library
# Business logic lives here so it can be unit tested without a main().
add_library(core STATIC
  src/greet.c
  src/linked_list.c
)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(core PRIVATE project_warnings)
if(ENABLE_SANITIZERS)
  target_link_libraries(core PUBLIC project_sanitizers)
endif()

# -------------------------------------------------------------------- the app
add_executable(app src/main.c)
target_link_libraries(app PRIVATE core project_warnings)

# Fail the build early if the linked artifact is not a native Linux ELF.
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/CheckElf.cmake)
check_elf(app)

# ---------------------------------------------------------------------- tests
if(BUILD_TESTING)
  enable_testing()
  add_subdirectory(tests)
endif()