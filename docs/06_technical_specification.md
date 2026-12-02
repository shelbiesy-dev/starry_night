# 06 — Technical Specification

## Hardware

| Component | Assignment |
|---|---|
| Board | ESP32-S3 DevKitC-1 |
| Pressure sensor AO | GPIO 1 |
| LED | GPIO 13 |
| Buzzer | GPIO 21 |
| Serial monitor speed | 115200 baud |

The pressure module uses active-high behavior in the opposite direction from useful pressure: `pressure = 4095 - raw`.

## ESP32 behavior

- Read `analogRead(PRESS_PIN)` regularly.
- Calculate `pressure = 4095 - raw`.
- Send the pressure to the browser by serial line output.
- Receive LED brightness and buzzer commands from the browser.
- Keep serial output stable and parseable.
- LED command behavior:
  - proportional brightness during lighting
  - off when idle/dark
  - one blink for each new star burst and two blinks for a shooting star
  - breathing every 2 s in serial-loss state
- The board also breathes its LED locally if no LED command arrives for 3 s, so the indication continues if the serial link drops while the board remains powered.

## Web Serial behavior

- Web page files are in `board/web/`; the painting asset is `board/web/starry-night.jpg`.
- On **Connect** click, use `navigator.serial.getPorts()` to open a previously allowed board without showing the picker.
- If no allowed port exists, use `navigator.serial.requestPort()` to show the port picker.
- Keep the start screen visible on every page load until a port opens successfully.
- Open the selected port at 115200 baud.
- Parse serial input line by line.
- Enter fog whenever no valid data has arrived for 3 s, including when the port is disconnected.
- Retry recovery checks once per second.
- Send `LED:<0-255>` to set PWM brightness and `BEEP` to play the two-tone ding. Each command ends with a newline.
- The board sends one decimal pressure value from 0 to 4095 per line.
- Send an LED command at least once per second as a heartbeat; the board enters its local breathing pattern after 3 s without one.

## Timing model

- Sensor samples: every 50 ms.
- Brightness increase: 5% per second.
- Brightness decrease: 10% per second.
- Navy luminosity layer: starts 9 s after the full-light ding and fades in over 3 s.
- Stars: 5–8 per hard-press edge, sky-only, with 1.5–3 s shine duration plus fade-in/out.
- Shooting star: approximately one-second diagonal traversal, on about one in three hard presses.
- Serial-loss LED breath: 2 s cycle.
- Serial recovery check: 1 s.
- Morning transition: 15 s.
- Credits: 10 s.
- Sky drift: 2 px/s.

## Rendering model

- The original artwork is a source image, not a generated substitute.
- Brightness and reveal masks should be composited over the painting.
- The sky drift is a small continuous image or layer transform.
- Morning is a separate timed color and sun/moon treatment.
- The navy layer uses the canvas `luminosity` blend mode. Stars and shooting-star trails are drawn over it and constrained to the upper sky, away from the cypress, hills, and village.

## Serial recovery

The web page should distinguish:

- Unsupported browser
- Port selection canceled
- Port opened
- Port disconnected
- No data for 3 s
- Valid data restored

When valid data returns, clear the serial-loss state.
