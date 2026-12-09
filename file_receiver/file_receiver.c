#include "file_receiver.h"
#include "logger.h"

#include <stdint.h>
#include <stdio.h>
#include <winsock2.h>
#include <ws2bth.h>

static uint32_t crc32_update(uint32_t crc, const unsigned char *data, size_t size) {
  for (size_t i = 0; i < size; ++i) { crc ^= data[i]; for (int b = 0; b < 8; ++b) crc = (crc >> 1) ^ (0xEDB88320U & -(int)(crc & 1)); }
  return crc;
}

int run_rfcomm_file_server(unsigned long channel, const char *output_path) {
  WSADATA data; SOCKET listener, client; SOCKADDR_BTH local = {0}, peer = {0}; int peer_size = sizeof(peer);
  FILE *file; uint64_t expected = 0, written = 0; uint32_t crc = 0xFFFFFFFFU; char buffer[4096]; int count;
  if (WSAStartup(MAKEWORD(2, 2), &data)) return 1;
  listener = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
  local.addressFamily = AF_BTH; local.port = channel;
  if (listener == INVALID_SOCKET || bind(listener, (SOCKADDR *)&local, sizeof(local)) == SOCKET_ERROR || listen(listener, 1) == SOCKET_ERROR) {
    log_message(LOG_ERROR, "RFCOMM server start failed: %d", WSAGetLastError()); WSACleanup(); return 1;
  }
  log_message(LOG_INFO, "RFCOMM server waits on channel %lu", channel);
  client = accept(listener, (SOCKADDR *)&peer, &peer_size);
  if (client == INVALID_SOCKET) { closesocket(listener); WSACleanup(); return 1; }
  log_message(LOG_SUCCESS, "Client connected: %012llX", (unsigned long long)peer.btAddr);
  if (recv(client, (char *)&expected, sizeof(expected), MSG_WAITALL) != sizeof(expected)) { closesocket(client); closesocket(listener); WSACleanup(); return 1; }
  file = fopen(output_path, "wb"); if (!file) { log_message(LOG_ERROR, "Cannot create %s", output_path); closesocket(client); closesocket(listener); WSACleanup(); return 1; }
  while (written < expected && (count = recv(client, buffer, (int)sizeof(buffer), 0)) > 0) {
    fwrite(buffer, 1, (size_t)count, file); crc = crc32_update(crc, (unsigned char *)buffer, (size_t)count); written += (uint64_t)count;
    log_message(LOG_INFO, "Received %llu / %llu bytes", (unsigned long long)written, (unsigned long long)expected);
  }
  fclose(file); crc = ~crc;
  log_message(written == expected ? LOG_SUCCESS : LOG_ERROR, "Saved %s; size=%llu; CRC32=%08X", output_path, (unsigned long long)written, crc);
  closesocket(client); closesocket(listener); WSACleanup(); return written == expected ? 0 : 1;
}
