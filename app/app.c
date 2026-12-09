#include "file_receiver.h"

#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv) {
  unsigned long channel = argc > 1 ? strtoul(argv[1], NULL, 10) : 1;
  return run_rfcomm_file_server(channel, argc > 2 ? argv[2] : "received.bin");
}
