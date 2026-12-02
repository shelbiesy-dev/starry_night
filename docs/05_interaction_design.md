# 05 — Interaction Design

## Primary interaction

The visitor presses and holds the round pressure pad.

| Pressure | Page behavior |
|---|---|
| 0–499 | No lighting activation; always dim by 10% per second until brightness reaches 10% |
| 500–2499 | Light press; raise brightness |
| 2500–3999 | Hard press; twinkle while fully lit |
| 4000+ for 30 s | Pressure fault sketch state |

The board reports the inverted pressure value from 0 to 4095.

## Brightness timing

- Pressed: `+5%` per second, reaching 100% after 20 s from 10%.
- Pressure below 500: `-10%` per second until brightness reaches 10%.
- Repressing resumes from the current brightness rather than restarting from 10%.

## Full-light sequence

1. Continue the brightness progression until 100%.
2. Fire the completion ding once.
3. Begin 2 px/s sky drift.
4. Start the 30 s full-lit hold timer.
5. While at 100%, hard pressure can twinkle every 0.5 s.
6. A release does not preserve the 30 s timer; return to the normal dimming state.

## Ending sequence

At 30 continuous seconds at full brightness:

1. Morning transition lasts 15 s.
2. Moon becomes the sun.
3. Play one ding.
4. Keep the approved credits visible for 10 s.
5. Fade to black.
6. Reset to 10% brightness and the initial idle state.

## Error recovery

- Serial loss: enter fog immediately after 3 s with no valid data.
- Reconnect: recover as soon as board data arrives again.
- Pressure fault: remain in sketch state until pressure drops below 4000.
- Image failure: leave the fallback visible until a reload or successful reinitialization.
