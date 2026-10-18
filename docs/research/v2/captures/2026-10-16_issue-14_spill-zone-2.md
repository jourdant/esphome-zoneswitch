# V2.3 spill-zone capture (issue #14)

Source: [issue #14](https://github.com/jourdant/esphome-zoneswitch/issues/14),
attachment `ac-zones-9888a8-logs-1-listen-only.txt` (UART lines only, verbatim).

- PCB V2.3, protocol V2, Waveshare ESP32-C6-Zero-B, ESPHome 2026.9.1, commit `09473fe`
- 9600 8N1, UART-owned DE (GPIO20), `listen_only: true` (passive; every frame is
  wall touchpad node `0xDB` and controller `0x00`)
- Spill DIP switch ON, spill zone 2. Response ARG0 is `0x81` (V2.1 captures: `0x01`).

Owner-reported touchpad behaviour: when the last open zone (including zone 2) is
turned off, the zone-2 LED blinks (spill active). Turning any zone on, including
zone 2, shows a solid LED for only that zone.

Observations: status byte `[6]` bits 0..5 remain the selected zones. With every
zone closed the controller reports `0x40` instead of `0x00`; zone bits are clear,
so bit 6 is the spill-active flag. Toggling any zone from `0x40` yields just that
zone (e.g. `0x01`; `0x02` in logs-2 at 18:19:50). Bit 7 has not been observed.
Hypothesis (untested): ARG0 bit 7 (`0x81`) may reflect the spill DIP switch.

```text
[09:52:52.324][D][uart_debug:113]: <<< AA:00:DB:BB:01:00:02:3C:55
[09:52:52.336][D][uart_debug:113]: <<< AA:DB:00:BB:81:81:03:F9:55
[09:52:52.347][D][zoneswitch.v2:414]: Status candidate: node=0xDB arg0=0x81 confirmations=1/3
[09:52:57.124][D][uart_debug:113]: <<< AA:00:DB:BC:01:00:02:BA:55
[09:52:57.136][D][uart_debug:113]: <<< AA:DB:00:BC:81:81:01:C3:55
[09:52:57.147][D][zoneswitch.v2:414]: Status candidate: node=0xDB arg0=0x81 confirmations=2/3
[09:52:59.849][D][uart_debug:113]: <<< AA:00:DB:BD:01:00:04:E8:55
[09:52:59.861][D][uart_debug:113]: <<< AA:DB:00:BD:81:81:05:2D:55
[09:52:59.871][D][zoneswitch.v2:414]: Status candidate: node=0xDB arg0=0x81 confirmations=3/3
[09:52:59.872][D][zoneswitch.v2:426]: Locked node address: node=0xDB frame[5]=0x81
[09:52:59.873][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xBD mask=0x05
[09:53:02.799][D][uart_debug:113]: <<< AA:00:DB:BE:01:00:04:60:55
[09:53:02.811][D][uart_debug:113]: <<< AA:DB:00:BE:81:81:01:C4:55
[09:53:02.822][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xBE mask=0x01
[09:53:05.599][D][uart_debug:113]: <<< AA:00:DB:BF:01:00:08:4C:55
[09:53:05.611][D][uart_debug:113]: <<< AA:DB:00:BF:81:81:09:89:55
[09:53:05.622][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xBF mask=0x09
[09:53:09.549][D][uart_debug:113]: <<< AA:00:DB:C0:01:00:08:7E:55
[09:53:09.563][D][uart_debug:113]: <<< AA:DB:00:C0:81:81:01:79:55
[09:53:09.574][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC0 mask=0x01
[09:53:11.549][D][uart_debug:113]: <<< AA:00:DB:C1:01:00:10:AE:55
[09:53:11.561][D][uart_debug:113]: <<< AA:DB:00:C1:81:81:11:6B:55
[09:53:11.572][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC1 mask=0x11
[09:53:15.849][D][uart_debug:113]: <<< AA:00:DB:C2:01:00:10:26:55
[09:53:15.861][D][uart_debug:113]: <<< AA:DB:00:C2:81:81:01:7E:55
[09:53:15.872][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC2 mask=0x01
[09:53:17.974][D][uart_debug:113]: <<< AA:00:DB:C3:01:00:20:17:55
[09:53:17.986][D][uart_debug:113]: <<< AA:DB:00:C3:81:81:21:D2:55
[09:53:17.997][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC3 mask=0x21
[09:53:24.049][D][uart_debug:113]: <<< AA:00:DB:C4:01:00:20:91:55
[09:53:24.061][D][uart_debug:113]: <<< AA:DB:00:C4:81:81:01:77:55
[09:53:24.072][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC4 mask=0x01
[09:53:33.899][D][uart_debug:113]: <<< AA:00:DB:C5:01:00:01:63:55
[09:53:33.911][D][uart_debug:113]: <<< AA:DB:00:C5:81:81:40:E0:55
[09:53:33.922][W][zoneswitch.v2:393]: Ignoring status candidate with invalid zone mask: 0x40
[09:53:41.249][D][uart_debug:113]: <<< AA:00:DB:C6:01:00:01:EB:55
[09:53:41.261][D][uart_debug:113]: <<< AA:DB:00:C6:81:81:01:70:55
[09:53:41.271][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC6 mask=0x01
[09:53:46.374][D][uart_debug:113]: <<< AA:00:DB:C7:01:00:02:86:55
[09:53:46.386][D][uart_debug:113]: <<< AA:DB:00:C7:81:81:03:43:55
[09:53:46.397][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC7 mask=0x03
[09:53:48.099][D][uart_debug:113]: <<< AA:00:DB:C8:01:00:04:C1:55
[09:53:48.111][D][uart_debug:113]: <<< AA:DB:00:C8:81:81:07:B8:55
[09:53:48.122][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC8 mask=0x07
[09:53:49.899][D][uart_debug:113]: <<< AA:00:DB:C9:01:00:08:ED:55
[09:53:49.911][D][uart_debug:113]: <<< AA:DB:00:C9:81:81:0F:F5:55
[09:53:49.922][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xC9 mask=0x0F
[09:53:51.824][D][uart_debug:113]: <<< AA:00:DB:CA:01:00:10:3A:55
[09:53:51.836][D][uart_debug:113]: <<< AA:DB:00:CA:81:81:1F:E0:55
[09:53:51.846][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xCA mask=0x1F
[09:53:54.024][D][uart_debug:113]: <<< AA:00:DB:CB:01:00:20:0B:55
[09:53:54.036][D][uart_debug:113]: <<< AA:DB:00:CB:81:81:3F:4C:55
[09:53:54.047][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xCB mask=0x3F
[09:53:58.468][D][uart_debug:113]: <<< FF
[09:53:58.848][D][uart_debug:113]: <<< AA:00:DB:CC:01:00:01:F0:55
[09:53:58.861][D][uart_debug:113]: <<< AA:DB:00:CC:81:81:3E:94:55
[09:53:58.872][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xCC mask=0x3E
[09:54:00.749][D][uart_debug:113]: <<< AA:00:DB:CD:01:00:02:9D:55
[09:54:00.761][D][uart_debug:113]: <<< AA:DB:00:CD:81:81:3C:A7:55
[09:54:00.772][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xCD mask=0x3C
[09:54:02.674][D][uart_debug:113]: <<< AA:00:DB:CE:01:00:04:C8:55
[09:54:02.686][D][uart_debug:113]: <<< AA:DB:00:CE:81:81:38:4E:55
[09:54:02.697][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xCE mask=0x38
[09:54:04.624][D][uart_debug:113]: <<< AA:00:DB:CF:01:00:08:E4:55
[09:54:04.637][D][uart_debug:113]: <<< AA:DB:00:CF:81:81:30:03:55
[09:54:04.648][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xCF mask=0x30
[09:54:06.624][D][uart_debug:113]: <<< AA:00:DB:D0:01:00:10:19:55
[09:54:06.637][D][uart_debug:113]: <<< AA:DB:00:D0:81:81:20:3C:55
[09:54:06.648][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xD0 mask=0x20
[09:54:08.873][D][uart_debug:113]: <<< AA:00:DB:D1:01:00:20:28:55
[09:54:08.886][D][uart_debug:113]: <<< AA:DB:00:D1:81:81:40:D6:55
[09:54:08.897][W][zoneswitch.v2:393]: Ignoring status candidate with invalid zone mask: 0x40
[09:54:16.149][D][uart_debug:113]: <<< AA:00:DB:D2:01:00:01:DD:55
[09:54:16.161][D][uart_debug:113]: <<< AA:DB:00:D2:81:81:01:46:55
[09:54:16.171][D][zoneswitch.v2:494]: Status: node=0xDB seq=0xD2 mask=0x01
[09:54:23.302][D][uart_debug:113]: <<< FF
```
