#include "ble_scanner.h"
#include <cstdlib>

int main(int argc, char **argv) {
  return scan_ble_devices(argc > 1 ? atoi(argv[1]) : 15);
}
