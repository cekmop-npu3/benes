cmake_minimum_required(VERSION 4.4.3)
project(bluetooth_variant3 LANGUAGES C CXX)

if(NOT WIN32)
  message(FATAL_ERROR "This laboratory work targets Windows 10/11 with a Bluetooth adapter.")
endif()

add_subdirectory(common)
add_subdirectory(ble_scanner)
add_subdirectory(app)
