# Experiment notes

## Goal

Use an M5Stack Tab5 as a local Wi-Fi AP/router:

```text
phone Wi-Fi tethering -> Tab5 (STA + SoftAP + NAPT) -> Mac + M5Stack Basic
```

## Verification checklist

- [x] Arduino CLI build succeeds for `esp32:esp32:m5stack_tab5`
- [x] Tab5 screen and serial log show AP/STA status
- [x] Mac can join the Tab5 AP and receives a `192.168.4.x` address
- [x] Mac can reach the Tab5 AP gateway (`192.168.4.1`)
- [x] Mac can reach the internet through Tab5 NAPT
- [x] M5Stack Basic can join the Tab5 AP and reach the Mac
- [x] UIFlow2 sample can talk to `vpl-bridge` on the Mac through the Tab5 AP

## Results

- Upstream: phone Wi-Fi tethering (2.4 GHz) via STA
- Tab5 AP: DHCP on `192.168.4.1/24`; Mac received `192.168.4.2`
- NAPT enabled after upstream got an IP; Mac internet access confirmed
- First STA attempts failed with `reason=204` (`HANDSHAKE_TIMEOUT`); the cause
  was a wrong upstream Wi-Fi password. Fixing the password in `secrets.h` and
  reflashing resolved it.
- M5Stack Basic joined the Tab5 AP and reached `vpl-bridge` on the Mac from UIFlow2 (end-to-end verified)
