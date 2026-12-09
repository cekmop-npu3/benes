#include "rfcomm_chat.h"
#include "logger.h"

#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <winsock2.h>
#include <ws2bth.h>

static const GUID chat_service_uuid = {0x4c2b3b87, 0x0e98, 0x4c7a, {0x9d, 0x4e, 0x87, 0x22, 0x19, 0x42, 0x31, 0x66}};

static int chat_loop(SOCKET socket_handle) {
  char line[512], received[512]; fd_set readable;
  log_message(LOG_SUCCESS, "Chat connected; enter /quit to end session");
  for (;;) {
    FD_ZERO(&readable); FD_SET(socket_handle, &readable);
    if (select(0, &readable, NULL, NULL, &(struct timeval){0, 1000}) > 0) {
      int count = recv(socket_handle, received, sizeof(received) - 1, 0);
      if (count <= 0) break; received[count] = '\0'; log_message(LOG_INFO, "Peer: %s", received);
    }
    if (_kbhit() && fgets(line, sizeof(line), stdin)) {
      if (strncmp(line, "/quit", 5) == 0) break;
      send(socket_handle, line, (int)strlen(line), 0); log_message(LOG_INFO, "Me: %s", line);
    }
  }
  return 0;
}

int run_chat_server(unsigned long channel) {
  WSADATA data; SOCKADDR_BTH local = {0}, peer = {0}; SOCKET listener, client; int peer_size = sizeof(peer); WSAQUERYSET registration = {0};
  if (WSAStartup(MAKEWORD(2, 2), &data)) return 1;
  listener = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM); local.addressFamily = AF_BTH; local.port = channel;
  if (bind(listener, (SOCKADDR *)&local, sizeof(local)) == SOCKET_ERROR || listen(listener, 1) == SOCKET_ERROR) { log_message(LOG_ERROR, "Server error %d", WSAGetLastError()); return 1; }
  registration.dwSize = sizeof(registration); registration.lpszServiceInstanceName = "Bluetooth RFCOMM Chat";
  registration.lpServiceClassId = (LPGUID)&chat_service_uuid; registration.dwNameSpace = NS_BTH;
  if (WSASetService(&registration, RNRSERVICE_REGISTER, 0) == SOCKET_ERROR) log_message(LOG_WARNING, "SDP registration failed: %d", WSAGetLastError());
  log_message(LOG_INFO, "Chat service UUID %08lX; listening RFCOMM channel %lu", chat_service_uuid.Data1, channel);
  client = accept(listener, (SOCKADDR *)&peer, &peer_size);
  if (client != INVALID_SOCKET) chat_loop(client);
  WSASetService(&registration, RNRSERVICE_DELETE, 0); closesocket(client); closesocket(listener); WSACleanup(); return 0;
}

int run_chat_client(const char *address_text) {
  unsigned int b[6]; BTH_ADDR address = 0; WSADATA data; SOCKADDR_BTH peer = {0}; SOCKET socket_handle;
  if (sscanf_s(address_text, "%x:%x:%x:%x:%x:%x", &b[5], &b[4], &b[3], &b[2], &b[1], &b[0]) != 6) return 1;
  for (int i = 5; i >= 0; --i) address = (address << 8) | b[i];
  WSAStartup(MAKEWORD(2, 2), &data); socket_handle = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
  peer.addressFamily = AF_BTH; peer.btAddr = address; peer.port = BT_PORT_ANY; peer.serviceClassId = chat_service_uuid;
  log_message(LOG_INFO, "Searching SDP for chat UUID; Winsock resolves its RFCOMM channel automatically");
  if (connect(socket_handle, (SOCKADDR *)&peer, sizeof(peer)) == SOCKET_ERROR) { log_message(LOG_ERROR, "Connection/SDP resolution failed: %d", WSAGetLastError()); return 1; }
  chat_loop(socket_handle); closesocket(socket_handle); WSACleanup(); return 0;
}
