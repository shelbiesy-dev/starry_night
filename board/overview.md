# Overview — Starry Night, Held Still

1. What is it, in one sentence?
A web page where Van Gogh's Starry Night slowly lights up while you press a pressure sensor, and gains stars when you press hard, so the sky only comes back when you stop and stay with it.

2. Who uses it, and what do they do?
One visitor at a laptop. They press the round pressure pad with a finger and hold it. They can press lightly or hard.

3. What does it notice?
How hard the pad is pressed, as a number from 0 to 4095, read by the ESP32 every 50 ms and sent to the page over USB.

4. What does it do back, and where?
On the screen: the painting lights up, moves and gains stars. On the board: an LED gets brighter with the painting and gives a short blink when stars appear, and a buzzer plays a "ding". The page tells the board when to do both.

5. What does the screen show before anyone does anything?
The painting at 10% brightness, almost dark, with no text. LED off.

6. What are the numbers?
- Pressed: 500 or more. Light press is about 1100, hard press about 3100.
- Hard press: 2500 or more.
- Lighting up: brightness +5% every second, full in 20 s, starting from the windows of the houses, then around them, then the stars.
- When fully lit: buzzer "ding" once, and the brushstrokes of the sky slowly flow along the swirls (about 2 px per second), while the village, the hills and the cypress tree stay still.
- Nine seconds after the full-light ding, a deep navy luminosity layer fades in over 3 s.
- Once the layer is fully in, each new hard press creates 5–8 sharp white stars at random positions in the sky only. Each shines for 1.5–3 s between fade-in and fade-out.
- About one in three hard presses creates a one-second diagonal shooting star in the upper sky. The LED blinks once for new stars and twice for a shooting star.
- Held for 30 s after fully lit: morning comes over 15 s (yellow-orange, the moon becomes the sun), buzzer "ding", closing credits for 10 s, fade to black, back to the start.
- Let go: lights turn off in reverse, −10% every second (dark in 10 s). Pressing again continues from the current brightness.

7. What turns it on, and what turns it off again?
Pressing 500 or more turns it on. Letting go turns it off in reverse. The morning ending returns to the start by itself.

8. What happens if a second person uses it while it is already running?
There is one pad, so only one press counts. A second person pressing too just adds to the pressure.

9. What happens when something goes wrong?
- The painting image does not load: an empty canvas with a few brush marks, "The canvas is empty. Please reload."
- No data from the board for 3 s (not connected, or the cable comes out): fog covers the sky, "The night is hidden. Connect the star." The LED breathes every 2 s. It checks again every 1 s.
- Pressure stays at 4000 or more for 30 s: the painting turns into a pencil sketch, "The painting is unfinished. Check the sensor." It goes back to normal when pressure drops below 4000.

10. Does it keep anything after it is switched off?
No. It always starts dark.

Hardware: ESP32-S3 (PlatformIO, board esp32-s3-devkitc-1). Pressure module AO on GPIO 1 (the module reads high when not pressed, so pressure = 4095 - raw). LED on GPIO 13. Buzzer on GPIO 21. The board code is in the folder "board".
The page connects to the board with Web Serial in Chrome, with a Connect button. The page sends the LED brightness and buzzer commands back to the board.
The painting file is starry-night.jpg. My FigJam flow and Figma screens are in docs/design.

Before you write anything, ask me about everything this overview does not answer, at most 5 questions, one at a time. Add my answers to this overview.
Then save this overview as docs/01_overview.md and write the other six documents into docs, numbered 02 to 07. Do not write any code yet.