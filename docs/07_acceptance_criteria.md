# 07 — Acceptance Criteria

## Initial and connection

- [ ] After connecting, the interactive scene starts with the painting filling the viewport at 10% brightness.
- [ ] The board LED is off.
- [ ] No number is shown on screen; an optional idle pressure indicator is a soft glow that grows with pressure, not a number or numbered bar.
- [ ] Without an allowed board, the start screen shows the centered title and rounded Connect control over a darkened painting.
- [ ] Connect uses Inria Serif and the start screen remains visible on every page load until clicked.
- [ ] Clicking Connect reuses a previously allowed ESP32 port without opening the picker; if none is allowed, it opens the picker.
- [ ] The start screen disappears only after the port opens successfully, and the interactive painting begins at 10% brightness.
- [ ] Unsupported browsers show the browser guidance.

## Pressure and lighting

- [ ] The board reports pressure as `4095 - raw`.
- [ ] Pressure below 500 always dims the painting by 10% per second until it reaches 10%.
- [ ] Values at or above 500 raise brightness by 5% each second.
- [ ] Full brightness is reached in approximately 20 s from 10%.
- [ ] Windows reveal before surrounding house areas and stars.
- [ ] Letting go reverses lights by approximately 10% each second.
- [ ] Repressing resumes from the current brightness.

## Full light and ending

- [ ] The completion ding fires exactly once at 100%.
- [ ] Sky drift begins at 100% and visually moves 2 px/s.
- [ ] Nine seconds after the full-light ding, a deep navy luminosity layer fades in over 3 s and leaves the painting visible underneath.
- [ ] After the layer is fully in, each new fully lit hard press at or above 2500 creates 5–8 sharp white stars at random sky-only positions; each fades in, shines for 1.5–3 s, then fades out.
- [ ] About one in three hard presses creates a thin-tailed shooting star crossing the upper sky diagonally in about 1 s.
- [ ] The board LED blinks once when stars appear and twice for a shooting star.
- [ ] Holding fully lit for 30 s starts morning.
- [ ] Morning lasts 15 s and includes a yellow-orange palette and sun/moon change.
- [ ] Approved credits remain visible for 10 s.
- [ ] The experience fades to black and resets without reload.

## Errors

- [ ] Missing image shows the empty-canvas fallback and reload copy.
- [ ] No valid board data for 3 s shows fog and "The night is hidden. Connect the star."
- [ ] Serial-loss LED breathes every 2 s.
- [ ] The page checks for recovery every 1 s.
- [ ] Valid data after recovery removes fog.
- [ ] Pressure at or above 4000 for 30 s displays the pencil sketch and pressure-fault copy.
- [ ] The pencil state ends when pressure falls below 4000.

## Visual

- [ ] The painting is never visibly stretched or distorted.
- [ ] Desktop framing fills the viewport and preserves the original aspect ratio.
- [ ] At 390 px phone width (iPhone 16), the painting fills the screen height and shows its center, including the village and large swirl.
- [ ] Other small viewports crop only as needed to fill the frame.
- [ ] Every on-screen text element uses Inria Serif.
- [ ] The desktop start-screen title is 48 pt and Connect is 32 px; the button rectangle fits its label and padding.
- [ ] The initial screen matches the darkened, centered start-screen design.
