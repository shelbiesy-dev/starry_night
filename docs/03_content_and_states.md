# 03 — Content and Interface States

## Interface copy

| State | Displayed text |
|---|---|
| Initial | Optional soft pressure glow; no main instruction or numbers |
| Disconnected | Top-left **Connect** button |
| Unsupported browser | "Please open this page in Chrome or Edge." |
| Serial image failure | "The canvas is empty. Please reload." |
| Lost board data | "The night is hidden. Connect the star." |
| Pressure fault | "The painting is unfinished. Check the sensor." |
| Morning credits | Credits from the approved copy in `01_overview.md` |

Typography: **Inria Serif** for all interface text.

## State inventory

### 1. Boot

- Load `board/web/starry-night.jpg`.
- Render the painting in its inset frame.
- Use 10% brightness.
- Keep LED off.
- Reset all timers and ending state.

### 2. Disconnected

- Show the top-left Connect button.
- A lost-data state is detected only after three seconds without a valid board reading.
- Fog is shown over the painting.
- Board LED breathes on a two-second cycle.
- Check for new readings every second.

### 3. Connected idle

- Read pressure every 50 ms.
- If shown, render pressure feedback as a soft glow that grows with pressure; never display pressure numbers or a numbered bar.
- Keep painting at its current brightness.
- Below 500, dim if currently above 10%.

### 4. Light press

- Pressure at or above 500.
- Brightness rises at 5% per second.
- Reveal Windows, houses, then stars according to the brightness sequence.
- Board LED follows the painting brightness.

### 5. Hard press

- At or above 2500, while already lit, stars and house lights twinkle every 0.5 s.
- Board LED blinks at 0.5 s.
- The hard-press state does not change the 100% brightness gate.

### 6. Fully lit

- One completion ding.
- Sky drift begins at approximately 2 px/s.
- Press at or above 2500 can trigger twinkle.
- Hold full brightness for 30 s to enter morning.

### 7. Morning and credits

- Morning palette fades in for 15 s.
- Moon becomes sun.
- Play one ding.
- Display the approved closing credits for 10 s.
- Fade to black.
- Restart at the initial dark state.

### 8. Image failure

- Render an empty canvas with a few pale brush marks.
- Show "The canvas is empty. Please reload."
- Do not simulate a successful painting load.

### 9. Pressure fault

- When pressure remains at or above 4000 for 30 continuous seconds, switch to a pencil-sketch treatment.
- Show "The painting is unfinished. Check the sensor."
- Return to normal immediately once pressure falls below 4000.
