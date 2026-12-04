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
- [ ] Before night mode, pressure below 500 dims the painting by 10% per second until it reaches 10%.
- [ ] Values at or above 500 raise brightness by 5% each second.
- [ ] Full brightness is reached in approximately 20 s from 10%.
- [ ] Windows reveal before surrounding house areas and stars.
- [ ] Letting go reverses lights by approximately 10% each second.
- [ ] Repressing resumes from the current brightness.

## Full light and ending

- [ ] The completion ding fires exactly once at 100%.
- [ ] Sky flow begins at 100%: the sky's brushstrokes move gently and continuously along the swirls at about 2 px/s, and the village, hills and cypress tree stay completely still.
- [ ] Nine seconds after the full-light ding, a deep navy luminosity layer fades in over 3 s and leaves the painting visible underneath.
- [ ] After the layer is fully in (night mode), each new hard press at or above 2500 creates 5–8 stars; each fades in, shines for 1.5–3 s, then fades out.
- [ ] Stars come in four sizes (20%, 50%, 80%, 100% of a base size), with more small ones than big ones.
- [ ] Stars in a burst form a loose group: at least 60 px apart and no more than about 350 px from the group centre, never on the village, hills or cypress tree.
- [ ] Stars are mostly white with a soft warm-yellow tint; some are slightly more yellow than others.
- [ ] About two in three hard presses create a thin-tailed shooting star crossing the upper sky diagonally in about 1 s.
- [ ] While the pad stays hard-pressed in night mode, at least one shooting star appears every 3 s.
- [ ] In night mode, letting go for less than 10 s changes nothing.
- [ ] In night mode, 10 s below 500 removes all stars and fades the screen to black over 5 s.
- [ ] Pressing (500 or more) during that fade, or within 10 s after it is fully black, returns straight to night mode, not to the dark start screen.
- [ ] More than 10 s fully black without a press triggers the idle reset.
- [ ] The board LED blinks once when stars appear and twice for a shooting star.
- [ ] Holding fully lit for 30 s starts morning.
- [ ] SUNRISE lasts 15 s: the moon turns into the sun while the whole painting changes into morning light.
- [ ] The morning light is not a flat orange layer: it starts warm and low at the hills, slowly spreads up into the sky, the blues turn into soft gold and peach, and the brushstrokes stay visible.
- [ ] During it, the crescent moon in the top-right turns into the sun in one smooth change: the dark part fills in to a full round disc, the colour goes from pale yellow to warm gold, and the glow grows larger and softer. No image visibly switches to another.
- [ ] The painting's brushstroke texture stays visible around and through the moon/sun.
- [ ] When the sun is complete, the buzzer dings once and the full morning painting stays completely still for 10 s (no colour change, no fading, no credits).
- [ ] The credits then stay fully visible for 10 s, then fade out over 2 s.
- [ ] Letting go during SUNRISE or MORNING_HOLD fades the screen toward black over 5 s; pressing again lifts it in 1 s and continues the same step from where it paused.
- [ ] Fully dark during SUNRISE or MORNING_HOLD with no press for 10 s triggers the idle reset.
- [ ] Letting go during the credits does not stop them.
- [ ] The Chrome console logs each ending state change with its timing: SUNRISE, MORNING_HOLD (15 s later), CREDITS (10 s later), RESET (10 s later).
- [ ] The experience fades to black and resets without reload.

## Idle reset

- [ ] After letting go while lighting up, once brightness is back at 10%, 10 s below 500 triggers the idle reset.
- [ ] The idle reset also triggers after 10 s fully black in night mode, in SUNRISE and in MORNING_HOLD.
- [ ] The idle reset returns to the dark screen shown right after Connect: 10% brightness, no stars, no night mode, no morning progress, LED off.
- [ ] The board stays connected; the start screen and Connect button do not appear again.
- [ ] The Chrome console logs `IDLE RESET` when it happens.
- [ ] Pressing 500 or more before the 10 s end cancels the reset and the piece continues as before.
- [ ] The untouched dark start right after Connect does not reset itself.

## Errors

- [ ] Missing image shows the empty-canvas fallback and reload copy.
- [ ] Clicking Connect with no board connected, or closing the port list without choosing a board, shows fog and "The night is hidden. Connect the star."
- [ ] Clicking Connect when the previously allowed board is not plugged in shows the fog.
- [ ] At any time after connecting, no valid board data for 3 s (e.g. the USB cable pulled out) shows the fog.
- [ ] While the fog shows, the Connect button is visible and clicking it tries again.
- [ ] The start screen before the first Connect click is never fogged.
- [ ] Not pressing the sensor never shows fog.
- [ ] Plugging the board back in reconnects automatically without clicking Connect.
- [ ] When valid data comes again, the fog slowly clears and the piece continues from the dark painting at 10%.
- [ ] Serial-loss LED breathes every 2 s.
- [ ] The page checks for recovery every 1 s.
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
