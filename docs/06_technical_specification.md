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
  - 0.5 s blink during hard-pressure twinkle
  - breathing every 2 s in serial-loss state

## Web Serial behavior

- Web page files are in `board/web/`; the painting asset is `board/web/starry-night.jpg`.
- Use `navigator.serial.requestPort()`.
- Open the selected port at 115200 baud.
- Parse serial input line by line.
- Enter fog whenever no valid data has arrived for 3 s, including when the port is disconnected.
- Retry recovery checks once per second.
- Send LED and buzzer commands to the board using a small, documented text protocol.

## Timing model

- Sensor samples: every 50 ms.
- Brightness increase: 5% per second.
- Brightness decrease: 10% per second.
- Twinkle and LED blink: 0.5 s.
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
- A hard-press twinkle uses isolated highlights on stars and house windows.

## Serial recovery

The web page should distinguish:

- Unsupported browser
- Port selection canceled
- Port opened
- Port disconnected
- No data for 3 s
- Valid data restored

When valid data returns, clear the serial-loss state.
