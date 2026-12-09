add_library(common SHARED)
target_sources(common
  PRIVATE logger.c
  PUBLIC FILE_SET HEADERS
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
  FILES logger.h
)
target_compile_features(common PRIVATE c_std_17)
target_link_libraries(common PRIVATE kernel32)
