# 07 — Acceptance Criteria

## Initial and connection

- [ ] The app opens with the inset painting at 10% brightness.
- [ ] The board LED is off.
- [ ] No number is shown on screen; an optional idle pressure indicator is a soft glow that grows with pressure, not a number or numbered bar.
- [ ] The Connect control is in the top-left and uses Inria Serif.
- [ ] Chrome or Edge can select and open the ESP32 serial port.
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
- [ ] Pressure at or above 2500 twinkles stars and windows every 0.5 s.
- [ ] The board LED blinks every 0.5 s during hard press.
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
- [ ] Desktop framing preserves the original aspect ratio.
- [ ] At 390 px phone width (iPhone 16), the painting fills the screen height and shows its center, including the village and large swirl.
- [ ] Other small viewports crop only as needed to fill the frame.
- [ ] Every on-screen text element uses Inria Serif.
- [ ] The initial screen remains nearly dark and free of large instructional text.
