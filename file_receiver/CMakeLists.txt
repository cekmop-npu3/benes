add_library(file_receiver SHARED)
target_sources(file_receiver PRIVATE file_receiver.c PUBLIC FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} FILES file_receiver.h)
target_compile_features(file_receiver PRIVATE c_std_17)
target_link_libraries(file_receiver PUBLIC common PRIVATE ws2_32)
