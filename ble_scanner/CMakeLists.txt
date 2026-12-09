add_library(ble_scanner SHARED)
target_sources(ble_scanner PRIVATE ble_scanner.cpp PUBLIC FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} FILES ble_scanner.h)
target_compile_features(ble_scanner PRIVATE cxx_std_20)
target_link_libraries(ble_scanner PUBLIC common PRIVATE runtimeobject)
