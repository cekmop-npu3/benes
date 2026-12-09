#include "ble_scanner.h"

#include <chrono>
#include <cstdio>
#include <map>
#include <thread>
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Foundation.h>

using namespace winrt;
using namespace Windows::Devices::Bluetooth::Advertisement;

int scan_ble_devices(int duration_seconds) {
  init_apartment();
  BluetoothLEAdvertisementWatcher watcher;
  std::map<uint64_t, int> samples;
  watcher.ScanningMode(BluetoothLEScanningMode::Passive);
  auto token = watcher.Received([&](const auto &, const BluetoothLEAdvertisementReceivedEventArgs &event) {
    const auto address = event.BluetoothAddress();
    const auto count = ++samples[address];
    const auto name = event.Advertisement().LocalName();
    printf("%012llX | %s | RSSI %d dBm | sample %d | address type %s\n",
           static_cast<unsigned long long>(address), to_string(name).c_str(), event.RawSignalStrengthInDBm(), count,
           event.BluetoothAddressType() == BluetoothAddressType::Public ? "public" : "random");
  });
  puts("BLE passive scan started (MAC | local name | RSSI | RSSI sample | address type)");
  watcher.Start();
  std::this_thread::sleep_for(std::chrono::seconds(duration_seconds));
  watcher.Stop();
  watcher.Received(token);
  printf("RSSI table contains %zu device(s). Select an address and use Windows GATT browser/API for service reading.\n", samples.size());
  return 0;
}
