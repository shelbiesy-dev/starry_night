# Findings — first build

# Findings — first build

1. [X] Keep the start screen on every page load; after a prior permission, Connect should open the allowed board without showing the port picker.
2. [X] The first screen does not match my Figma start screen (docs/design/screen-1-start.png).
3. [ ] At phone width, the moon is cut off. The moon must be visible, because it turns into the sun in the morning.
4. [ ] The morning looks like a flat orange layer on top of the painting. It should look like real sunrise light, warm and gradual.
5. [X] While the painting lights up, there is a hard line across the screen, like the picture is split in two. It should fade in smoothly from the bottom, with no line.
6. [X] There are too few twinkles when I press hard.
7. [X] The twinkles always appear in the same places. They should appear in random places each time I press, then fade away.
8. [X] The twinkles are too orange. They should be closer to white.
9. [X] The sky moves as one whole picture. Instead, the brushstrokes in the sky should move a little along the direction of the swirls, as if the clouds are slowly flowing, while the village, the hills and the cypress tree stay still.
10. [X] On a laptop screen, the painting does not fill the screen and the canvas shows on the left and right. The painting should fill the whole screen, even if some of the edges are cut off, but the moon must always stay visible.
11. [X] On a laptop screen, the bottom-left corner of the painting is a black block and the painting cannot be seen there.
12. [x] The page shows "Connected", but pressing the sensor does nothing. — Not a code bug: I had not uploaded the new board code yet. After uploading, it worked.
13. [X] After the navy night sky appears, letting go for 10 s should fade to black, and pressing again should bring back the night sky (not the start). The stars are too close together, all the same size, too white, and shooting stars are too rare.
14. [X] Ending as one state machine: SUNRISE (15 s, moon turns into the sun in one smooth change while the painting turns to morning light) → MORNING_HOLD (10 s, ding, full morning painting completely still) → CREDITS (10 s, fully visible) → RESET (2 s fade). Letting go during SUNRISE or MORNING_HOLD pauses the step and fades toward dark; pressing again continues it; 10 s fully dark resets to the dark start. Letting go during the credits does not stop them. — Cause of the cut-short morning and credits: any single reading below 500 (or 3 s without board data) immediately started a 5 s fade back to the dark start, which also faded the credits away.
