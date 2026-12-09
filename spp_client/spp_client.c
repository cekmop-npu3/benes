#include "spp_client.h"
#include "logger.h"

#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <ws2bth.h>

static int parse_address(const char *text, BTH_ADDR *address) {
  unsigned int bytes[6];
  if (sscanf_s(text, "%02x:%02x:%02x:%02x:%02x:%02x", &bytes[5], &bytes[4], &bytes[3],
               &bytes[2], &bytes[1], &bytes[0]) != 6) return 0;
  *address = 0;
  for (int index = 5; index >= 0; --index) *address = (*address << 8) | bytes[index];
  return 1;
}

int send_spp_message(const char *address_text, const char *message) {
  WSADATA data;
  SOCKADDR_BTH address = {0};
  SOCKET socket_handle;
  char answer[512];
  int received;
  if (!parse_address(address_text, &address.btAddr)) {
    log_message(LOG_ERROR, "Address must have form AA:BB:CC:DD:EE:FF"); return 1;
  }
  if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
  socket_handle = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
  address.addressFamily = AF_BTH; address.serviceClassId = SerialPortServiceClass_UUID;
  address.port = BT_PORT_ANY;
  if (socket_handle == INVALID_SOCKET || connect(socket_handle, (SOCKADDR *)&address, sizeof(address)) == SOCKET_ERROR) {
    log_message(LOG_ERROR, "SPP connection failed: %d", WSAGetLastError()); WSACleanup(); return 1;
  }
  send(socket_handle, message, (int)strlen(message), 0);
  received = recv(socket_handle, answer, sizeof(answer) - 1, 0);
  if (received > 0) { answer[received] = '\0'; log_message(LOG_SUCCESS, "Response: %s", answer); }
  closesocket(socket_handle); WSACleanup(); return 0;
}
