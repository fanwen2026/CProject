# ------------------------------------------------------------------------------
# CheckElf.cmake
#
# Guard against shipping the wrong binary format. MinGW and MSVC both produce
# PE/COFF executables that look fine on Windows but cannot run on Linux at all.
# This post-build step inspects the freshly linked artifact with file(1) and
# aborts the build if it is not a native Linux ELF.
#
# Only active when the host is Linux (i.e. inside WSL) - on Windows there is no
# native ELF toolchain to check.
# ------------------------------------------------------------------------------

function(check_elf target)
  if(NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    message(STATUS "check_elf(${target}): skipped, host is ${CMAKE_HOST_SYSTEM_NAME}")
    return()
  endif()

  add_custom_command(TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo
            ">> verifying ELF header of $<TARGET_FILE_NAME:${target}>"
    COMMAND sh -c "file -b \"$<TARGET_FILE:${target}>\" | grep -q 'ELF.*for GNU/Linux' || { echo 'BUILD GUARD FAILED: artifact is not a Linux ELF binary'; file -b \"$<TARGET_FILE:${target}>\"; exit 1; }"
    VERBATIM
    COMMENT "Checking that ${target} is a native Linux ELF"
  )
endfunction()