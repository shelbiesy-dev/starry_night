# 03 — Content and Interface States

## Interface copy

| State | Displayed text |
|---|---|
| Initial | Centered "The Night is Hidden / Connect the Star" title and **Connect** button over the darkened painting; remains until clicked |
| Connection in progress | Keep the start screen visible while reusing an allowed port or showing the port picker |
| Unsupported browser | "Please open this page in Chrome or Edge." |
| Serial image failure | "The canvas is empty. Please reload." |
| No board / lost board data (Error 2, fog) | "The night is hidden. Connect the star." with the **Connect** button |
| Pressure fault | "The painting is unfinished. Check the sensor." |
| Morning credits | Credits from the approved copy in `01_overview.md` |

Typography: **Inria Serif** for all interface text.

## State inventory

### 1. Boot

- Load `board/web/starry-night.jpg`.
- Render the painting edge-to-edge, filling the viewport without distortion.
- Use the darkened start-screen treatment until a connection succeeds; then use 10% brightness.
- Keep LED off.
- Reset all timers and ending state.
- Show the centered welcome overlay on every page load, even if a board was previously allowed.
- On **Connect** click, query `navigator.serial.getPorts()` and open a previously allowed port; only request a port if none is allowed.
- Hide the welcome overlay only after the port opens successfully; use 10% brightness as the interactive idle level.

### 2. Disconnected (Error 2, fog)

- Keep the centered start screen and **Connect** button visible until the first **Connect** attempt. The start screen itself is never fogged.
- If an allowed board exists, connect to it on click without opening the port picker.
- Otherwise, show the port picker on click.
- Fog is shown over the painting (the dark painting at 10%), with "The night is hidden. Connect the star.", in three cases:
  1. **Connect** is clicked, but no board is connected, or the port list is closed without choosing a board.
  2. **Connect** tries the previously allowed board, but it is not plugged in.
  3. At any time after connecting, no valid board reading arrives for three seconds (for example, the USB cable is pulled out).
- While the fog shows, the start title is hidden and the **Connect** button stays visible so the visitor can try again.
- When an allowed board is plugged back in, the page reconnects by itself (`navigator.serial` `connect` event).
- When valid data arrives again, the fog slowly clears (3 s) and the piece continues from the dark painting at 10%.
- Not pressing is not an error: the board keeps sending 0, so pressure below 500 never shows fog.
- Board LED breathes on a two-second cycle.
- Check for new readings every second.

### 3. Connected idle

- Read pressure every 50 ms.
- If shown, render pressure feedback as a soft glow that grows with pressure; never display pressure numbers or a numbered bar.
- Keep painting at its current brightness.
- Before night mode, below 500, dim if currently above 10%.
- Once back at 10% after a press, the idle reset (state 10) applies.

### 4. Light press

- Pressure at or above 500.
- Brightness rises at 5% per second.
- Reveal Windows, houses, then stars according to the brightness sequence.
- Board LED follows the painting brightness.

### 5. Hard press

- Nine seconds after the full-light ding, fade a deep navy luminosity layer in over 3 s.
- Once the layer is fully in, the scene is in night mode. Each new press at or above 2500 creates 5–8 stars in a loose group in the sky only: four sizes (20%, 50%, 80% and 100% of a base size, with more small ones than big ones), at least 60 px apart and within about 350 px of the group centre, never on the village, hills or cypress tree, mostly white with a soft warm-yellow tint (some slightly more yellow). Each fades in, shines for 1.5–3 s, then fades out.
- About two in three hard presses also create a diagonal shooting star across the upper sky in about 1 s, and while pressure stays at or above 2500 there is at least one every 3 s.
- Board LED blinks once when stars appear and twice for a shooting star.
- The hard-press state does not change the 100% brightness gate.

### 6. Fully lit

- One completion ding.
- Sky flow begins: the sky's brushstrokes shift a few pixels along the swirls at about 2 px/s, as if the clouds are slowly flowing; the village, hills and cypress tree stay still.
- A new press at or above 2500, after the navy layer is fully in (night mode), creates stars.
- Hold full brightness for 30 s to enter morning.

### 6a. Night mode

- Starts when the navy layer is fully in (12 s after the full-light ding).
- Navy sky with the painting, ready for stars; brightness stays at 100%.
- Letting go (below 500) for less than 10 s changes nothing.
- Morning still starts 30 s after full light, when the pad is pressed.

### 6b. Letting go in night mode

- After 10 s below 500: remove all stars and fade the screen to black over 5 s.
- Pressing again (500 or more) during the fade, or within 10 s after it is fully black, goes straight back to night mode; the black lifts in 1 s. The start screen is not shown again. Morning then follows after 18 s more of holding.
- Once fully black, the idle reset (state 10) applies.
- The board LED fades out with the screen.

### 7. Ending (SUNRISE → MORNING_HOLD → CREDITS → RESET)

Each state has its own start time and the next state starts only when the current one's time is finished.

- **SUNRISE, 15 s:** the crescent moon in the top-right turns into the sun as one smooth change (the dark part fills in until it is a full round disc, its colour changes from pale yellow to warm gold, and its glow grows larger and softer, with the painting's brushstrokes still visible); the whole painting slowly changes into morning light at the same time.
- **MORNING_HOLD, 10 s:** starts when the sun is complete. Play one ding. The full morning painting stays completely still — no colour change, no fading, no credits.
- **CREDITS, 10 s:** the approved closing credits stay fully visible.
- **RESET, 2 s:** fade the credits and the screen to black, then restart at the initial dark state.

### 7a. Letting go during the ending

- Below 500 during SUNRISE or MORNING_HOLD: pause the state where it is and fade the screen (and the board LED) toward black over 5 s.
- 500 or more again while fading or dark: the black lifts in 1 s and the same state continues from where it paused (SUNRISE continues the sunrise; MORNING_HOLD shows the full morning again).
- Once fully dark, the idle reset (state 10) applies.
- Letting go during CREDITS does not stop them.

### 8. Image failure

- Render an empty canvas with a few pale brush marks.
- Show "The canvas is empty. Please reload."
- Do not simulate a successful painting load.

### 9. Pressure fault

- When pressure remains at or above 4000 for 30 continuous seconds, switch to a pencil-sketch treatment.
- Show "The painting is unfinished. Check the sensor."
- Return to normal immediately once pressure falls below 4000.

### 10. Idle reset

- Applies everywhere: whenever the screen has faded to dark — lighting back at 10% after letting go, fully black in night mode, or fully black during SUNRISE or MORNING_HOLD — a 10 s idle timer starts.
- Pressure below 500 for the whole 10 s: reset to the dark screen shown right after Connect — 10% brightness, no stars, no night mode, no morning progress, all timers cleared, LED off. The console logs `IDLE RESET`.
- The board stays connected; the start screen and **Connect** button are not shown again.
- Pressure of 500 or more before the 10 s end cancels the timer, and the piece continues as in the states above.
