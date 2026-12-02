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
| FR-11 | At 100% brightness, play one "ding", drift the oil-paint sky 2 px/s, and begin the held-duration timer. |
| FR-12 | Nine seconds after the full-light ding, fade in a deep navy luminosity layer over 3 s. Once it is fully visible, the scene is in night mode. In night mode, each new hard press at or above 2500 creates 5–8 stars in a loose group in the sky only: four sizes (20%, 50%, 80% and 100% of a base size, with more small ones than big ones), at least 60 px apart and within about 350 px of the group centre, never on the village, hills or cypress tree, mostly white with a soft warm-yellow tint (some slightly more yellow); each fades in, shines for 1.5–3 s, and fades out. |
| FR-13 | About two in three hard presses also create a one-second diagonal shooting star in the upper sky, with at least one every 3 s while pressure stays at or above 2500. Blink the board LED once for new stars and twice for a shooting star. |
| FR-13a | In night mode, pressure below 500 for less than 10 s changes nothing. After 10 s below 500, remove all stars and fade the screen to black over 5 s. |
| FR-13b | Pressure of 500 or more during that fade, or within 10 s after the screen is fully black, returns straight to night mode (navy sky with the painting, ready for stars; the black lifts in 1 s), not to the start screen. Morning then follows after 18 s more of holding, as it does after the navy layer first comes in. |
| FR-13c | If nobody presses for more than 10 s after the screen is fully black, reset to the normal dark start at 10% brightness. |
| FR-14 | After 30 s at full brightness (releases shorter than 10 s in night mode do not reset this), run the 15 s morning transition and then the 10 s credits. |
| FR-15 | Fade to black after credits and reset to the initial 10% dark state. |
| FR-16 | Never display a number on screen; an optional pressure indicator is a soft glow that grows with pressure, not a number or numbered bar. |
| FR-17 | Handle missing image, missing serial data, and sustained pressure values of 4000 or more. |

## Non-functional requirements

- Work at laptop sizes and at 390 px-wide phone size (iPhone 16).
- At phone width, fill the screen height with the painting and show its center, including the village and large swirl.
- Smooth visual changes should avoid distracting abrupt transitions.
- Pressure readings and drawing updates must remain synchronized at a usable frame rate.
- Serial handling must continue after transient reads and must recover after reconnect.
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
