add_library(scanner SHARED)
target_sources(scanner
  PRIVATE classic_scanner.c
  PUBLIC FILE_SET HEADERS
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
  FILES classic_scanner.h
)
target_compile_features(scanner PRIVATE c_std_17)
target_link_libraries(scanner PUBLIC common PRIVATE bthprops ws2_32)
