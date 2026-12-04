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
- When fully lit: buzzer "ding" once, and the brushstrokes of the sky slowly flow along the swirls (about 2 px per second), while the village, the hills and the cypress tree stay still.
- Nine seconds after the full-light ding, a deep navy luminosity layer fades in over 3 s.
- Once the navy layer is in, the scene is in **night mode**: the navy sky with the painting, ready for stars.
- In night mode, each new hard press creates 5–8 stars in a loose group in the sky only: four sizes (20%, 50%, 80% and 100% of a base size, with more small ones than big ones), at least 60 px apart and within about 350 px of the group centre, never on the village, hills or cypress tree, mostly white with a soft warm-yellow tint (some slightly more yellow). Each fades in, shines for 1.5–3 s, then fades out.
- About two in three hard presses also create a one-second diagonal shooting star in the upper sky, and while the pad stays hard-pressed there is at least one shooting star every 3 s.
- The board LED blinks once when stars appear and twice for a shooting star.
- Held for 30 s after fully lit, the ending runs in three steps, one after the other:
  - **Sunrise (15 s):** the crescent moon in the top-right turns into the sun as one smooth change (the dark part fills in until it is a full round disc, its colour changes from pale yellow to warm gold, and its glow grows larger and softer, with the painting's brushstrokes still visible), and the whole painting slowly changes into morning light at the same time.
  - **Morning (10 s):** when the sun is complete, buzzer "ding", and the full morning painting stays completely still on screen for 10 s.
  - **Credits (10 s):** the closing credits stay fully visible for 10 s, then fade out with the screen to black (2 s), back to the dark start.
- Let go during Sunrise or Morning (below 500): that step pauses and the screen fades toward black over 5 s. Pressing again (500 or more) lifts the dark in 1 s and continues the step from where it paused. Once the screen is fully dark, the idle reset applies.
- Letting go during the Credits does not stop them.
- Let go before night mode: lights turn off in reverse, −10% every second (dark in 10 s). Pressing again continues from the current brightness. Once it is back at 10%, the idle reset applies.
- Let go in night mode: letting go for less than 10 s changes nothing. After 10 s below 500, all stars are removed and the screen fades to black over 5 s. Pressing again (500 or more) during the fade, or within 10 s after it is fully black, goes straight back to night mode (the black lifts in 1 s). Once it is fully black, the idle reset applies.
- **Idle reset (everywhere):** whenever the screen has faded to dark — from letting go while lighting up (back at 10%), in night mode, in the sunrise or in the morning — a 10 s idle timer starts. If pressure stays below 500 for those 10 s, everything resets to the dark screen that appears right after Connect: 10% brightness, no stars, no night mode, no morning progress, all timers cleared, LED off. The board stays connected and the start screen and Connect button do not come back. The console logs `IDLE RESET`. Pressing 500 or more before the 10 s end cancels the timer and the piece continues as above.

## 7. What turns it on, and what turns it off again?

Pressing 500 or more turns it on. Letting go turns it off in reverse; in night mode, letting go for 10 s fades to black; letting go during Sunrise or Morning pauses it and fades toward dark. Whenever the screen has faded to dark, 10 s without a press returns it to the dark screen shown right after Connect (the board stays connected). The morning ending returns to the start by itself after the credits.

## 8. What happens if a second person uses it while it is already running?

There is one pad, so only one press counts. A second person pressing too just adds to the pressure.

## 9. What happens when something goes wrong?

- The painting image does not load: an empty canvas with a few brush marks, "The canvas is empty. Please reload."
- No board (Error 2): fog covers the sky, "The night is hidden. Connect the star." This shows in three cases:
  1. The visitor clicks **Connect**, but no board is connected, or they close the port list without choosing a board.
  2. **Connect** tries the board that was allowed before (without the port list), but that board is not plugged in.
  3. At any time after connecting, no data comes from the board for 3 s (for example, the USB cable is pulled out).
  - While the fog shows, the **Connect** button stays visible so the visitor can try again. The LED breathes every 2 s. It checks again every 1 s.
  - When the board is plugged back in, the page reconnects by itself (the `navigator.serial` `connect` event). When valid data comes again, the fog slowly clears (3 s) and the piece continues from the dark painting (10%).
  - Not pressing the sensor is not an error: the board keeps sending 0, so no fog is shown just because nobody is pressing. The start screen before the first **Connect** click is never fogged.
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
