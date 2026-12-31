# tab5-router

Turn an M5Stack Tab5 into a small Wi-Fi AP/router using Arduino-ESP32.

```text
phone Wi-Fi tethering
        │ STA
        ▼
M5Stack Tab5 (STA + SoftAP + DHCP + NAPT)
        │ Wi-Fi AP
        ├── Mac
        └── M5Stack Basic
```

Status: working AP+STA+NAPT spike. Mac internet access through Tab5 is
confirmed; M5Stack Basic and UIFlow2 bridge tests are pending. See
[docs/notes.md](docs/notes.md).

## Setup

```sh
cp secrets.example.h secrets.h
```

Edit `secrets.h`:

- `UPSTREAM_WIFI_SSID` / `UPSTREAM_WIFI_PASS`: phone tethering Wi-Fi
- `AP_SSID` / `AP_PASS`: Wi-Fi broadcast by Tab5 (WPA2, 8+ characters)

`secrets.h` is ignored by git.

## Build and flash

Requires Arduino-ESP32 3.3.13 and M5Unified 0.3.1.

```sh
arduino-cli compile --fqbn esp32:esp32:m5stack_tab5 .
arduino-cli upload -p <port> --fqbn esp32:esp32:m5stack_tab5 .
arduino-cli monitor -p <port> -c baudrate=115200
```

Flashing replaces UIFlow2 temporarily; back up borrowed boards first.

## Behavior

- STA connects to the upstream phone Wi-Fi.
- Tab5 broadcasts `AP_SSID` and serves DHCP on `192.168.4.1/24`.
- After the STA gets an IP, NAPT is enabled for AP clients.
- The screen and serial log show upstream status, AP IP, clients, and NAPT.
- Connect the Mac and M5Stack Basic to the Tab5 AP; use the Mac's
  `192.168.4.x` address in UIFlow2 `connect bridge`.

## Limitations

Local experiment only. AP+STA+NAPT over ESP-Hosted works with a phone Wi-Fi
hotspot; throughput and the Basic/UIFlow2 bridge test are still unverified. The
AP channel follows the upstream channel, DNS is `8.8.8.8`, and there is no
configuration UI or persistence.

## License

MIT OR Apache-2.0. See `LICENSE`, `LICENSE-MIT`, and `LICENSE-APACHE`.
