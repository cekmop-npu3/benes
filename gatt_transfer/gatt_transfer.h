#pragma once

#include <stddef.h>
#include <stdint.h>

typedef int (*gatt_write_without_response)(const void *data, size_t size, void *context);
typedef int (*gatt_wait_ack)(uint32_t *next_offset, uint32_t *crc32, void *context);

int transfer_file_over_gatt(const char *path, size_t mtu, gatt_write_without_response write_chunk,
                            gatt_wait_ack wait_ack, void *context);
uint32_t calculate_file_crc32(const char *path);
