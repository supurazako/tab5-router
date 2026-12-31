# Experiment notes

## Goal

Use an M5Stack Tab5 as a local Wi-Fi AP/router:

```text
phone Wi-Fi tethering -> Tab5 (STA + SoftAP + NAPT) -> Mac + M5Stack Basic
```

## Verification checklist

- [ ] Arduino CLI build succeeds for `esp32:esp32:m5stack_tab5`
- [ ] Tab5 screen and serial log show AP/STA status
- [ ] Mac can join the Tab5 AP and receives a `192.168.4.x` address
- [ ] Mac can reach the Tab5 AP gateway (`192.168.4.1`)
- [ ] Mac can reach the internet through Tab5 NAPT
- [ ] M5Stack Basic can join the Tab5 AP and reach the Mac
- [ ] UIFlow2 sample can talk to `vpl-bridge` on the Mac through the Tab5 AP
