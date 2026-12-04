# 05 — Interaction Design

## Primary interaction

The visitor presses and holds the round pressure pad.

| Pressure | Page behavior |
|---|---|
| 0–499 | No lighting activation; before night mode, dim by 10% per second until brightness reaches 10%; in night mode, see "Letting go in night mode"; during the sunrise or morning, see "Letting go during the ending" |
| 500–2499 | Light press; raise brightness |
| 2500–3999 | Hard press; create stars in night mode |
| 4000+ for 30 s | Pressure fault sketch state |

The board reports the inverted pressure value from 0 to 4095.

## Brightness timing

- Pressed: `+5%` per second, reaching 100% after 20 s from 10%.
- Pressure below 500 before night mode: `-10%` per second until brightness reaches 10%.
- Repressing resumes from the current brightness rather than restarting from 10%.

## Full-light sequence

1. Continue the brightness progression until 100%.
2. Fire the completion ding once.
3. Begin the sky flow: the sky's brushstrokes move gently along the swirls at about 2 px/s; the village, hills and cypress stay still.
4. Start the 30 s full-lit hold timer.
5. Nine seconds after the ding, fade in the deep navy luminosity layer over 3 s.
6. Once that layer is fully in, the scene is in **night mode**. Each new hard press at or above 2500 creates 5–8 stars in a loose sky-only group (four sizes at 20/50/80/100% of a base size, more small than big; at least 60 px apart; within about 350 px of the group centre; mostly white with a soft warm-yellow tint). Each fades in, shines for 1.5–3 s, then fades out.
7. About two in three hard presses also create a one-second shooting star, and while pressure stays at or above 2500 there is at least one every 3 s.
8. Blink the board LED once for new stars and twice for a shooting star.
9. A release before night mode does not preserve the 30 s timer; return to the normal dimming state. In night mode, a release shorter than 10 s changes nothing.

## Letting go in night mode

1. Pressure below 500 for less than 10 s: nothing changes.
2. Pressure below 500 for 10 s: remove all stars and fade the screen (and the LED) to black over 5 s.
3. Pressure of 500 or more during the fade, or within 10 s after the screen is fully black: go straight back to night mode — the navy sky with the painting, ready for stars. The black lifts in 1 s. The dark start screen is not shown. Morning then follows after 18 s more of holding.
4. Once the screen is fully black, the idle reset applies (see "Idle reset").

## Ending sequence

At 30 continuous seconds at full brightness, the ending runs as one state machine. Each state has its own start time, and the next state starts only when the current state's time is finished.

1. **SUNRISE, 15 s:** the moon turns into the sun in one smooth change (crescent fills in to a full disc, pale yellow to warm gold, glow grows larger and softer, brushstrokes kept) while the whole painting changes into morning light.
2. **MORNING_HOLD, 10 s:** when the sun is complete, play one ding; the full morning painting stays completely still.
3. **CREDITS, 10 s:** the approved credits stay fully visible.
4. **RESET, 2 s:** fade the credits and screen to black, then reset to 10% brightness and the initial idle state.

## Letting go during the ending

1. Pressure below 500 during SUNRISE or MORNING_HOLD: pause the state and fade the screen (and LED) toward black over 5 s.
2. Pressure of 500 or more while fading or dark: the black lifts in 1 s and the same state continues from where it paused.
3. Once the screen is fully dark, the idle reset applies (see "Idle reset").
4. Letting go during CREDITS does not stop them.

## Idle reset

One rule for the whole piece:

1. Whenever the screen has faded to dark — letting go while lighting up until brightness is back at 10%, fully black in night mode, or fully black during SUNRISE or MORNING_HOLD — start a 10 s idle timer.
2. Pressure below 500 for those 10 s: reset everything to the dark screen shown right after Connect — 10% brightness, no stars, no night mode, no morning progress, all timers cleared, LED off — and log `IDLE RESET` to the console. The board stays connected; the start screen and Connect button are not shown again.
3. Pressure of 500 or more before the 10 s end: cancel the idle timer and continue as described above.

## Error recovery

- No board (Error 2): enter fog when **Connect** finds no board (none connected, port list closed without a choice, or the previously allowed board not plugged in), and at any time after connecting when 3 s pass with no valid data. The **Connect** button stays visible during the fog.
- Not pressing is not an error: pressure below 500 never shows fog.
- Reconnect: when an allowed board is plugged back in, reconnect automatically (`navigator.serial` `connect` event). Clicking **Connect** during the fog also tries again.
- Recover as soon as valid board data arrives again: the fog slowly clears over 3 s and the piece continues from the dark painting at 10%.
- Pressure fault: remain in sketch state until pressure drops below 4000.
- Image failure: leave the fallback visible until a reload or successful reinitialization.
