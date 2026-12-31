# tab5-router

Experimental Wi-Fi AP/router for M5Stack Tab5 using Arduino-ESP32.

```text
phone Wi-Fi tethering
        │ STA
        ▼
M5Stack Tab5 (STA + SoftAP + DHCP + NAPT)
        │ Wi-Fi AP
        ├── Mac
        └── M5Stack Basic
```

The goal is to turn Tab5 into a small local router so a Mac and an M5Stack
Basic can be on the same LAN even when only a phone tethering connection is
available.

## Status

Initial spike. Compiles for `esp32:esp32:m5stack_tab5`; hardware validation is
pending.

## Tested environment

- M5Stack Tab5 (ESP32-P4 + ESP32-C6 via ESP-Hosted)
- Arduino-ESP32 3.3.13
- M5Unified / M5GFX 0.3.1
- Arduino CLI 1.6.1

## Setup

Copy the example secrets file and edit it locally:

```sh
cp secrets.example.h secrets.h
```

Set:

- `UPSTREAM_WIFI_SSID` / `UPSTREAM_WIFI_PASS`: phone tethering Wi-Fi
- `AP_SSID` / `AP_PASS`: Wi-Fi network broadcast by Tab5 (WPA2, password at
  least 8 characters)

`secrets.h` is ignored by git. Do not commit real Wi-Fi credentials.

Flashing this sketch replaces the UIFlow2 firmware temporarily. Back up any
borrowed board's full flash before writing.

## Build and upload

```sh
arduino-cli compile --fqbn esp32:esp32:m5stack_tab5 .
arduino-cli upload -p /dev/cu.usbmodem... --fqbn esp32:esp32:m5stack_tab5 .
arduino-cli monitor -p /dev/cu.usbmodem... -c baudrate=115200
```

Replace the serial port with the one shown by `arduino-cli board list`.

## Expected behavior

- Tab5 connects to the upstream phone Wi-Fi as a station (STA).
- Tab5 broadcasts the AP SSID and serves DHCP on `192.168.4.1/24`
  (clients get addresses from `192.168.4.2`).
- When the upstream STA gets an IP address, `WiFi.AP.enableNAPT(true)` is
  called so AP clients can use the upstream connection through NAT.
- The Tab5 screen and serial log show upstream status, AP IP, client count,
  and NAPT state.

Connect the Mac and M5Stack Basic to the Tab5 AP. They should receive
addresses in `192.168.4.x` and be able to communicate with each other. When
running the Moqumoqu bridge on the Mac, use the Mac's `192.168.4.x` address in
`connect bridge`.

## Known limitations / next checks

- ESP-Hosted AP+STA concurrency and NAPT on Tab5 still need hardware testing.
- The AP channel follows the upstream STA channel on ESP32.
- DNS advertised to clients is `8.8.8.8`; if upstream blocks it, use another
  resolver or improve DNS forwarding.
- No captive portal, UI controls, or persistent configuration yet.
- Do not expose this AP to untrusted networks; it is a local development
  experiment.

## License

Licensed under either of MIT or Apache License, Version 2.0 at your option
(`MIT OR Apache-2.0`). See `LICENSE`, `LICENSE-MIT`, and `LICENSE-APACHE`.
