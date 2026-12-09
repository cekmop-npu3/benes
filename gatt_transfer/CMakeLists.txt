add_library(gatt_transfer SHARED)
target_sources(gatt_transfer PRIVATE gatt_transfer.c PUBLIC FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} FILES gatt_transfer.h)
target_compile_features(gatt_transfer PRIVATE c_std_17)
target_link_libraries(gatt_transfer PUBLIC common)
