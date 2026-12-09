#include "gatt_transfer.h"
#include "logger.h"

#include <stdio.h>
#include <time.h>

enum { packet_data = 1, packet_finish = 2 };
typedef struct transfer_packet { uint8_t kind; uint32_t offset; uint16_t length; unsigned char data[1]; } transfer_packet;

static uint32_t crc_update(uint32_t crc, const unsigned char *data, size_t size) {
  for (size_t i = 0; i < size; ++i) { crc ^= data[i]; for (int bit = 0; bit < 8; ++bit) crc = (crc >> 1) ^ (0xEDB88320U & -(int)(crc & 1)); }
  return crc;
}
uint32_t calculate_file_crc32(const char *path) {
  FILE *file = fopen(path, "rb"); unsigned char data[4096]; size_t count; uint32_t crc = 0xFFFFFFFFU;
  if (!file) return 0; while ((count = fread(data, 1, sizeof(data), file)) != 0) crc = crc_update(crc, data, count); fclose(file); return ~crc;
}
int transfer_file_over_gatt(const char *path, size_t mtu, gatt_write_without_response write_chunk, gatt_wait_ack wait_ack, void *context) {
  FILE *file = fopen(path, "rb"); long size; uint32_t expected_crc, ack_offset = 0, ack_crc = 0; size_t payload; unsigned char packet[517]; clock_t started;
  if (!file || mtu < 24 || mtu > sizeof(packet)) { if (file) fclose(file); return 1; }
  fseek(file, 0, SEEK_END); size = ftell(file); rewind(file); expected_crc = calculate_file_crc32(path); payload = mtu - 7; started = clock();
  log_message(LOG_INFO, "GATT file transfer: %ld bytes, CRC32=%08X, MTU=%zu", size, expected_crc, mtu);
  while (ack_offset < (uint32_t)size) {
    transfer_packet *chunk = (transfer_packet *)packet; size_t count;
    fseek(file, ack_offset, SEEK_SET); count = fread(chunk->data, 1, payload, file); chunk->kind = packet_data; chunk->offset = ack_offset; chunk->length = (uint16_t)count;
    if (write_chunk(chunk, count + 7, context) != 0) { log_message(LOG_WARNING, "Link lost at %u; reconnect and call again with ACK offset", ack_offset); fclose(file); return 2; }
    ack_offset += (uint32_t)count;
    if (ack_offset % (payload * 16) == 0 || ack_offset == (uint32_t)size) {
      double seconds = (double)(clock() - started) / CLOCKS_PER_SEC; double rate = seconds ? ack_offset / seconds : 0;
      log_message(LOG_INFO, "%u/%ld bytes (%.1f%%), %.0f B/s, ETA %.1f s", ack_offset, size, 100.0 * ack_offset / size, rate, rate ? (size - ack_offset) / rate : 0.0);
    }
  }
  packet[0] = packet_finish; *(uint32_t *)(packet + 1) = expected_crc;
  if (write_chunk(packet, 5, context) != 0 || wait_ack(&ack_offset, &ack_crc, context) != 0 || ack_offset != (uint32_t)size || ack_crc != expected_crc) {
    log_message(LOG_ERROR, "CRC ACK invalid: offset=%u crc=%08X", ack_offset, ack_crc); fclose(file); return 1;
  }
  log_message(LOG_SUCCESS, "Transfer acknowledged; CRC32 verified: %08X", expected_crc); fclose(file); return 0;
}
