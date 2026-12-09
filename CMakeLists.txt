cmake_minimum_required(VERSION 4.4.3)
project(bluetooth_variant1 LANGUAGES C)

if(NOT WIN32)
  message(FATAL_ERROR "This laboratory work targets Windows 10/11 with a Bluetooth adapter.")
endif()

add_subdirectory(common)
add_subdirectory(scanner)
add_subdirectory(spp_client)
add_subdirectory(app)
