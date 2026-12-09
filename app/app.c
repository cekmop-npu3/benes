#include "classic_scanner.h"
#include "spp_client.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
  if (argc == 1 || strcmp(argv[1], "scan") == 0) return scan_classic_devices();
  if (argc == 4 && strcmp(argv[1], "send") == 0) return send_spp_message(argv[2], argv[3]);
  puts("Usage:\n  bluetooth_variant1 scan\n  bluetooth_variant1 send AA:BB:CC:DD:EE:FF \"text\"");
  return 1;
}
