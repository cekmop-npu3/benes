#include "classic_scanner.h"
#include "logger.h"

#include <bluetoothapis.h>
#include <stdio.h>
#include <winsock2.h>
#include <ws2bth.h>

static void print_device(const BLUETOOTH_DEVICE_INFO *device) {
  char address[32];
  WSAPROTOCOL_INFO protocol;
  (void)protocol;
  sprintf_s(address, sizeof(address), "%02X:%02X:%02X:%02X:%02X:%02X",
            device->Address.rgBytes[5], device->Address.rgBytes[4], device->Address.rgBytes[3],
            device->Address.rgBytes[2], device->Address.rgBytes[1], device->Address.rgBytes[0]);
  wprintf(L"  %ls | %S | CoD: 0x%06lX\n", device->szName[0] ? device->szName : L"(unknown)",
          address, device->ulClassofDevice);
}

int scan_classic_devices(void) {
  BLUETOOTH_DEVICE_SEARCH_PARAMS parameters = {0};
  BLUETOOTH_DEVICE_INFO device = {0};
  HBLUETOOTH_DEVICE_FIND finder;

  parameters.dwSize = sizeof(parameters);
  parameters.fReturnAuthenticated = TRUE;
  parameters.fReturnRemembered = TRUE;
  parameters.fReturnUnknown = TRUE;
  parameters.fReturnConnected = TRUE;
  parameters.fIssueInquiry = TRUE;
  parameters.cTimeoutMultiplier = 4;
  device.dwSize = sizeof(device);
  log_message(LOG_INFO, "Classic Inquiry scan started");
  finder = BluetoothFindFirstDevice(&parameters, &device);
  if (finder == NULL) {
    log_message(LOG_WARNING, "No devices found or inquiry failed: %lu", GetLastError());
    return 1;
  }
  do {
    print_device(&device);
    device.dwSize = sizeof(device);
  } while (BluetoothFindNextDevice(finder, &device));
  BluetoothFindDeviceClose(finder);
  log_message(LOG_SUCCESS, "Inquiry scan completed");
  return 0;
}
