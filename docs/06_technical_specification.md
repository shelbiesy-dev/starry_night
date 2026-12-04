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
- Error 2 (fog, `fogOn`): after the first **Connect** attempt has finished (`connectTried`), enter fog when (1) the attempt ends without an open port — no board, the port list closed (`NotFoundError`), or the allowed board not plugged in / failing to open — or (2) the once-a-second check finds no valid data for 3 s (`DATA_TIMEOUT_MS`), e.g. after the cable is pulled out. Before the first attempt and while the port list is open (`choosingBoard`), no fog is shown. The board sends a value every 50 ms even when nobody presses, so pressure below 500 never causes fog.
- During the fog the welcome overlay gets the `fog` class: the title and blue overlay are hidden and **Connect** stays visible. Clicking it closes a port that is open but silent, then tries again (`getPorts()` first, then the port list).
- `navigator.serial` `connect` event: after the first attempt, when no port is open, open the plugged-in board automatically.
- Only a valid pressure line clears the fog. It then resets to the dark painting (`resetToDarkStart`: 10%, no stars, no night mode, no morning progress) and `fogLevel` fades from 1 to 0 over 3 s (`FOG_CLEAR_MS`); the fog fades in over 1 s (`FOG_IN_MS`). The console logs `[board] …` lines for fog on, reconnecting and data back.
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
- Night-mode let-go: 10 s below 500, then all stars removed and a 5 s fade to black; a press of 500 or more within the fade or the following 10 s of black returns to night mode (black lifts in 1 s, morning clock set as if the navy layer had just come in); otherwise the idle reset applies.
- Serial-loss LED breath: 2 s cycle.
- Serial recovery check: 1 s.
- Ending state machine (`ENDING_DURATIONS_MS`): SUNRISE 15 s → MORNING_HOLD 10 s (ding on entry) → CREDITS 10 s → RESET 2 s. Each state stores its own start time from `performance.now()`; the next state starts only when the current state's elapsed time reaches its duration. No `setTimeout`/`setInterval` or CSS animation drives the ending; the credits' only CSS is a 350 ms opacity transition when they appear.
- Let go in SUNRISE or MORNING_HOLD: the state's clock is frozen (its start time is shifted by the paused time on resume), black fades in over 5 s and lifts in 1 s on a new press; once fully dark, the idle reset applies. CREDITS and RESET ignore pressure.
- Idle reset (`IDLE_RESET_MS` = 10 s, `updateIdleReset`): one timer for the whole piece. The screen counts as dark when brightness is back at 10% in the lighting stage, or `blackLevel` is 1 in the night-mode let-go or a paused SUNRISE/MORNING_HOLD. The timer is armed by any press of 500 or more, so the untouched dark start never resets itself. When dark and below 500, it starts; a press of 500 or more clears it. After 10 s it logs `IDLE RESET` and calls `resetToDarkStart`: brightness 10%, stars and shooting stars cleared, mode back to lighting, ending and morning clocks cleared, LED blink queue cleared and LED off, sky flow stopped. The serial port stays open and the welcome overlay stays hidden.
- Every state change, let-go, return and reset is logged to the console as `[ending] …` with seconds.
- Sky flow (`SKY_FLOW`): brushstrokes shift up to 6 painting px (of 1920 × 1520) along the swirl direction, as a sine wave with a 10 s period travelling left to right (peak about 2 px/s on screen). It eases in over 2.5 s after full brightness and eases out over 2.5 s when the ending starts or the painting is no longer fully lit.

## Rendering model

- The original artwork is a source image, not a generated substitute.
- Brightness and reveal masks should be composited over the painting.
- The sky flow is a mesh warp of the sky only. A swirl direction field (`SKY_FLOW_SWIRLS`: the large swirl, the small swirl, the moon and some star halos, plus a gentle left-to-right wind) is multiplied by a soft mask that is zero over the cypress, the hills, the church spire and the village (`SKY_FLOW_STILL_SHAPES`). A 64-device-pixel triangle mesh over the sky moves each corner along that field, and each triangle is drawn with the matching affine stretch of the painting. Each new warped picture is drawn over 6 frames into a spare buffer and cross-faded in over 100 ms, so the motion stays smooth and each frame does only a small share of the work. It uses the 2D canvas only, so it also works when the page is opened from a file.
- Morning is a separate timed color and moon-to-sun treatment, drawn over the painted crescent at (0.906, 0.176) of the painting, radius 0.055 of its width. The crescent is a disc minus a darker inner disc (offset +0.27, −0.24 radii, radius 0.72 radii). Over the 15 s SUNRISE the inner disc shrinks and fades until the disc is full, the colour moves from pale yellow `rgb(250, 240, 176)` to warm gold `rgb(255, 184, 62)`, and the glow (drawn with `screen` blending) grows from 1.6 to 3.8 radii while its edge softens. A greyscale `soft-light` pass of the painting keeps the brushstrokes visible through it.
- Sunrise light (`SUNRISE_LIGHT`): no flat fill. A vertical warm gradient — gold `rgb(255, 172, 78)` at the horizon (0.58 of the painting's height), peach `rgb(255, 192, 148)` above, pale peach `rgb(248, 212, 188)` high up, lighter on the land — has a soft upper edge that rises from just above the hills to above the top of the painting over the SUNRISE. It is drawn twice, with `color` blending (hue only, so the strokes' light and dark stay) and with `soft-light` blending (lifts the night colours), plus a wide `screen` glow on the hills below the sun.
- MORNING_HOLD, CREDITS and RESET draw the morning at full progress, so nothing changes colour after the sun is complete.
- The navy layer uses the canvas `luminosity` blend mode. Stars and shooting-star trails are drawn over it and constrained to the upper sky, away from the cypress, hills, and village.

## Serial recovery

The web page should distinguish:

- Unsupported browser
- Port selection canceled
- Port opened
- Port disconnected
- No data for 3 s
- Board plugged back in (`connect` event, reconnect automatically)
- Valid data restored

Port selection canceled, a port that fails to open, and no data for 3 s all show Error 2 (fog). When valid data returns, clear the fog slowly and continue from the dark painting.
