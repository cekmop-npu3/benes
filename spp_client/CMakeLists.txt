add_library(spp_client SHARED)
target_sources(spp_client
  PRIVATE spp_client.c
  PUBLIC FILE_SET HEADERS
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
  FILES spp_client.h
)
target_compile_features(spp_client PRIVATE c_std_17)
target_link_libraries(spp_client PUBLIC common PRIVATE ws2_32)
