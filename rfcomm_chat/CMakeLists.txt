add_library(rfcomm_chat SHARED)
target_sources(rfcomm_chat PRIVATE rfcomm_chat.c PUBLIC FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} FILES rfcomm_chat.h)
target_compile_features(rfcomm_chat PRIVATE c_std_17)
target_link_libraries(rfcomm_chat PUBLIC common PRIVATE ws2_32)
