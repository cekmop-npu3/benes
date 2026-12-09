#include "rfcomm_chat.h"

#include <stdlib.h>
#include <string.h>
int main(int argc, char **argv) {
  if (argc >= 2 && strcmp(argv[1], "server") == 0) return run_chat_server(argc > 2 ? strtoul(argv[2], NULL, 10) : 1);
  if (argc == 3 && strcmp(argv[1], "client") == 0) return run_chat_client(argv[2]);
  puts("Usage: bluetooth_variant7 server [channel] | bluetooth_variant7 client AA:BB:CC:DD:EE:FF");
  return 1;
}
