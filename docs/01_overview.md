# 01 — Overview: Starry Night, Held Still

## 1. What is it, in one sentence?

A web page where Van Gogh's *Starry Night* slowly lights up while you press a pressure sensor, and gains stars when you press hard, so the sky only comes back when you stop and stay with it.

## 2. Who uses it, and what do they do?

One visitor at a laptop. They press the round pressure pad with a finger and hold it. They can press lightly or hard.

## 3. What does it notice?

How hard the pad is pressed, as a number from 0 to 4095, read by the ESP32 every 50 ms and sent to the page over USB.

## 4. What does it do back, and where?

On the screen: the painting lights up, moves and gains stars after a hard press. On the board: an LED gets brighter with the painting and gives a short blink for new stars (two blinks for a shooting star), and a buzzer plays a "ding". The page tells the board when to do both.

## 5. What does the screen show before anyone does anything?

The darkened painting with the centered title "The Night is Hidden / Connect the Star" and a large Connect button, matching the provided start-screen reference. LED off.

The painting fills the screen. The start title and **Connect** button are centered over a dark blue overlay. All on-screen interface text uses **Inria Serif**. The start screen appears on every page load and stays until **Connect** is clicked. On click, a previously allowed board connects without the port list; otherwise, the visitor chooses a board from the port list.

## 6. What are the numbers?

- Pressed: 500 or more. Light press is about 1100, hard press about 3100.
- Hard press: 2500 or more.
- Lighting up: brightness +5% every second, full in 20 s, starting from the windows of the houses, then around them, then the stars.
- When fully lit: buzzer "ding" once, the oil-paint sky drifts 2 px per second.
- Nine seconds after the full-light ding, a deep navy luminosity layer fades in over 3 s.
- Once the navy layer is in, each new hard press while fully lit creates 5–8 sharp white stars at random sky-only positions. Each fades in, shines for 1.5–3 s, then fades out. About one in three presses also creates a one-second diagonal shooting star in the upper sky.
- The board LED blinks once when stars appear and twice for a shooting star.
- Held for 30 s after fully lit: morning comes over 15 s (yellow-orange, the moon becomes the sun), buzzer "ding", closing credits for 10 s, fade to black, back to the start.
- Let go: lights turn off in reverse, −10% every second (dark in 10 s). Pressing again continues from the current brightness.

## 7. What turns it on, and what turns it off again?

Pressing 500 or more turns it on. Letting go turns it off in reverse. The morning ending returns to the start by itself.

## 8. What happens if a second person uses it while it is already running?

There is one pad, so only one press counts. A second person pressing too just adds to the pressure.

## 9. What happens when something goes wrong?

- The painting image does not load: an empty canvas with a few brush marks, "The canvas is empty. Please reload."
- No data from the board for 3 s (not connected, or the cable comes out): fog covers the sky, "The night is hidden. Connect the star." The LED breathes every 2 s. It checks again every 1 s.
- Pressure stays at 4000 or more for 30 s: the painting turns into a pencil sketch, "The painting is unfinished. Check the sensor." It goes back to normal when pressure drops below 4000.

## 10. Does it keep anything after it is switched off?

No. It always starts dark.

## Hardware

- ESP32-S3 (PlatformIO, board `esp32-s3-devkitc-1`)
- Pressure module AO on GPIO 1
- The module reads high when not pressed, so `pressure = 4095 - raw`
- LED on GPIO 13
- Buzzer on GPIO 21
- Board code is in the `board` folder

The web page is in `board/web/` and connects to the board with Web Serial in Chrome. When **Connect** is clicked, it checks `navigator.serial.getPorts()` and opens a previously allowed board, or shows the port list if none has been allowed. The page sends LED brightness and buzzer commands back to the board.

## Design assets

- Painting file: `board/web/starry-night.jpg`
- Flow: `docs/Starry_night_Figjam.pdf`

## Clarified design decisions

- The painting fills the screen, preserving its aspect ratio and cropping only as needed.
- The first screen has a dark blue overlay, centered two-line title, and large rounded translucent **Connect** button, matching the provided reference.
- The welcome screen remains visible on page load, including when a board has been allowed, until **Connect** is clicked.
- On laptop layouts, the painting fills the viewport, preserving its aspect ratio and cropping only as needed.
- At 390 px phone width (iPhone 16), the painting fills the screen height and shows its center, including the village and large swirl.
- All on-screen text, including controls and errors, uses **Inria Serif**.
- Never show a number on screen. An idle pressure indicator, if shown, is a soft glow that grows with pressure, not a number or a bar with numbers.
- The closing credits read:

```text
Hold the Night

You stayed until morning.
Thank you for staying.

Painting: The Starry Night
Vincent van Gogh, 1889

Made by Seoyoung Chang
BDI310 Creative Coding, 2026
```
