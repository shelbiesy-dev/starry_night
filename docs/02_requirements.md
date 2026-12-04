# 02 — Requirements

## Functional requirements

| ID | Requirement |
|---|---|
| FR-01 | Display the painting edge-to-edge, filling the viewport without distortion. |
| FR-02 | Start the connected interactive scene at 10% brightness with the LED off and no active animation. |
| FR-03 | Show the centered start screen on every page load until **Connect** is clicked; reuse a previously allowed port via `navigator.serial.getPorts()`, or show the port picker when none is allowed. |
| FR-04 | Read pressure over USB every 50 ms and keep the latest valid value. |
| FR-05 | Convert ESP32 raw values to pressure with `4095 - raw`. |
| FR-06 | Activate when pressure reaches 500. |
| FR-07 | Increase visible brightness by 5 percentage points each second until 100%. |
| FR-08 | Continue the sequence from the current brightness after a brief release. |
| FR-09 | Before night mode, decrease visible brightness by 10 percentage points each second while pressure is below 500. |
| FR-10 | Reveal lights in windows, then surrounding areas, then stars. |
| FR-11 | At 100% brightness, play one "ding", let the sky's brushstrokes flow gently and continuously along the swirls (about 2 px/s) while the village, hills and cypress stay still, and begin the held-duration timer. |
| FR-12 | Nine seconds after the full-light ding, fade in a deep navy luminosity layer over 3 s. Once it is fully visible, the scene is in night mode. In night mode, each new hard press at or above 2500 creates 5–8 stars in a loose group in the sky only: four sizes (20%, 50%, 80% and 100% of a base size, with more small ones than big ones), at least 60 px apart and within about 350 px of the group centre, never on the village, hills or cypress tree, mostly white with a soft warm-yellow tint (some slightly more yellow); each fades in, shines for 1.5–3 s, and fades out. |
| FR-13 | About two in three hard presses also create a one-second diagonal shooting star in the upper sky, with at least one every 3 s while pressure stays at or above 2500. Blink the board LED once for new stars and twice for a shooting star. |
| FR-13a | In night mode, pressure below 500 for less than 10 s changes nothing. After 10 s below 500, remove all stars and fade the screen to black over 5 s. |
| FR-13b | Pressure of 500 or more during that fade, or within 10 s after the screen is fully black, returns straight to night mode (navy sky with the painting, ready for stars; the black lifts in 1 s), not to the start screen. Morning then follows after 18 s more of holding, as it does after the navy layer first comes in. |
| FR-13c | Once the screen is fully black, the idle reset (FR-18) applies. |
| FR-14 | After 30 s at full brightness (releases shorter than 10 s in night mode do not reset this), run the ending as one state machine, one state at a time: SUNRISE (15 s) → MORNING_HOLD (10 s) → CREDITS (10 s) → RESET. In SUNRISE the moon turns into the sun and the whole painting changes into morning light at the same time. Entering MORNING_HOLD plays one "ding"; the full morning painting then stays completely still for 10 s (no colour change, no fading, no credits). CREDITS keeps the credits fully visible for 10 s. During SUNRISE, the crescent moon in the top-right turns into the sun as one smooth change: its dark part fills in until it is a full round disc, its colour changes from pale yellow to warm gold, and its glow grows larger and softer, with the painting's brushstroke texture kept around and through it. |
| FR-14a | If pressure drops below 500 during SUNRISE or MORNING_HOLD, pause that state's clock and fade the screen toward black over 5 s. Pressure of 500 or more while fading or dark lifts the black in 1 s and continues the same state from where it paused. Once the screen is fully dark, the idle reset (FR-18) applies. Letting go during CREDITS does not stop them. |
| FR-15 | After CREDITS, RESET fades the credits and screen to black over 2 s and resets to the initial 10% dark state. |
| FR-15a | Log every ending state change to the browser console with the state name and its timing in seconds. |
| FR-16 | Never display a number on screen; an optional pressure indicator is a soft glow that grows with pressure, not a number or numbered bar. |
| FR-17 | Handle missing image, missing serial data, and sustained pressure values of 4000 or more. |
| FR-17a | Error 2 (fog): show the fog over the sky with "The night is hidden. Connect the star." when (1) **Connect** is clicked but no board is connected or the port list is closed without a choice, (2) **Connect** tries the previously allowed board but it is not plugged in, or (3) at any time after connecting, no valid data arrives for 3 s. While the fog shows, keep the **Connect** button visible. When an allowed board is plugged in, reconnect automatically using the `navigator.serial` `connect` event. When valid data arrives again, clear the fog slowly (3 s) and continue from the dark painting at 10%. Pressure below 500 is not an error and never shows fog; the start screen before the first **Connect** click is never fogged. |
| FR-18 | Idle reset, everywhere in the piece: whenever the screen has faded to dark (letting go while lighting up until back at 10%, fully black in night mode, or fully black during SUNRISE or MORNING_HOLD), start a 10 s idle timer. If pressure stays below 500 for those 10 s, reset everything to the dark screen shown right after Connect: 10% brightness, no stars, no night mode, no morning progress, all timers cleared, LED off. Keep the board connected; do not show the start screen or the Connect button again. Log `IDLE RESET` to the console. Pressure of 500 or more before the 10 s end cancels the timer and the piece continues as before. |

## Non-functional requirements

- Work at laptop sizes and at 390 px-wide phone size (iPhone 16).
- At phone width, fill the screen height with the painting and show its center, including the village and large swirl.
- Smooth visual changes should avoid distracting abrupt transitions.
- Pressure readings and drawing updates must remain synchronized at a usable frame rate.
- Serial handling must continue after transient reads and must recover after reconnect, including reconnecting by itself when the board is plugged back in.
- The experience must start with no persistent state.
- The interface must remain understandable without instructions on the idle canvas.

## Accessibility and fallback

- The painting remains the primary visual; text is limited to controls and errors.
- All text is rendered in **Inria Serif**.
- The page provides explicit, plain-language error messages.
- Pressure feedback, if displayed, uses a soft glow that grows with pressure; never show pressure numbers or numbered bars.

## Out of scope

- Multiple simultaneous users or individual finger tracking.
- Data persistence across reload or power-off.
- Mobile pressure hardware control.
- External network services or accounts.
