#include "gatt_transfer.h"

#include <stdio.h>

static int unavailable_write(const void *data, size_t size, void *context) {
  (void)data; (void)size; (void)context;
  puts("Connect this protocol core to a Windows GATT WriteWithoutResponseAsync characteristic.");
  return 1;
}
static int unavailable_ack(uint32_t *offset, uint32_t *crc, void *context) { (void)offset; (void)crc; (void)context; return 1; }
int main(int argc, char **argv) {
  if (argc != 2) { puts("Usage: bluetooth_variant8 file-to-send"); return 1; }
  return transfer_file_over_gatt(argv[1], 247, unavailable_write, unavailable_ack, NULL);
}
