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
- Brightness decrease: 10% per second (before night mode only).
- Navy luminosity layer: starts 9 s after the full-light ding and fades in over 3 s. Night mode begins when it is fully in (12 s after the ding).
- Stars: 5–8 per hard-press edge in night mode, sky-only, with 1.5–3 s shine duration plus fade-in/out.
- Star sizes: 20%, 50%, 80%, 100% of a 2 px core / 12 px glow base, weighted 4 : 3 : 2 : 1.
- Star placement: a random sky-only group centre; each star within 350 px of it and at least 60 px from every other visible star (up to 6 centres are tried to fit the group).
- Star colour: white tinted toward warm yellow, `rgb(255, 255 − 28w, 255 − 100w)` with warmth `w` = 0.2–0.5 for most stars and 0.6–0.9 for about one in four.
- Shooting star: approximately one-second diagonal traversal, on about two in three hard presses, and at least one every 3 s while pressure stays at or above 2500.
- Night-mode let-go: 10 s below 500, then all stars removed and a 5 s fade to black; a press of 500 or more within the fade or the following 10 s of black returns to night mode (black lifts in 1 s, morning clock set as if the navy layer had just come in); otherwise reset to the 10% dark start.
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
