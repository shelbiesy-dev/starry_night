# 04 — Visual Design

## Art direction

The experience uses the original *Starry Night* as the sole visual stage. On the first screen, a dark blue overlay carries a centered two-line title and a large rounded, translucent Connect control, matching the provided reference. After a board is allowed, the control is hidden.

Source artwork:

- `board/web/starry-night.jpg`
- Original image dimensions are preserved, but the live view crops to fit the frame and phone viewport.

## Layout

- Full browser viewport.
- Painting fills the full browser viewport and remains the visual focus.
- Before board permission, center the title "The Night is Hidden / Connect the Star" above a large rounded **Connect** button.
- Darken the start screen with a translucent blue overlay.
- At 390 px phone width (iPhone 16), the painting fills the screen height and shows the center of the painting, including the village and large swirl.
- A small idle pressure glow may be placed without competing with the artwork. It grows with pressure and never shows a number or numbered bar.
- Error copy is legible at its visual center or in a reserved lower area where it does not obscure the scene.

## Frame and image behavior

- Desktop: fill the viewport, preserve the painting aspect ratio, and crop as needed.
- Phone at 390 px wide: fill the screen height and center the painting in the frame, showing the village and large swirl.
- Other small viewports: fill the frame and crop only as needed.
- Never stretch or distort the artwork.
- The artwork fills the viewport with no inset frame.

## Color and treatments

- Connected interactive idle: 10% effective brightness. Before permission, keep the painting very dark beneath the dark overlay, as shown in the start-screen reference.
- Lit painting: progressively recover the blue, yellow, cream, and cypress silhouette palette.
- Nine seconds after the full-light ding, fade a deep navy luminosity layer over the painting across 3 s, keeping the artwork visible but darkened.
- After the layer is fully in (night mode), each hard press creates 5–8 stars in a loose group in the upper sky only: at least 60 px apart, within about 350 px of the group centre, never on the village, hills or cypress tree.
- Stars come in four sizes: 20%, 50%, 80% and 100% of a base size (base core radius 2 px, glow radius 12 px), picked in a 4 : 3 : 2 : 1 ratio, so there are more small stars than big ones.
- Star colour is mostly white with a soft warm-yellow tint, like the stars in the painting; about one in four stars is slightly more yellow. Each has a bright cream-white center, a faint warm glow, and thin rays; stars fade in, shine for 1.5–3 s, then fade out.
- About two in three hard presses add a thin-tailed diagonal shooting star across the upper sky in about 1 s; while the pad stays hard-pressed there is at least one every 3 s.
- Letting go in night mode for 10 s removes all stars and fades the screen to black over 5 s; pressing again lifts the black in 1 s.
- Fog state (Error 2): translucent neutral-blue-gray veil over the sky and village, over the dark painting. It fades in over 1 s and slowly clears over 3 s when board data returns. The start title and blue overlay are hidden; the **Connect** button stays centered and the message "The night is hidden. Connect the star." shows in the lower message area.
- Pencil fault: monochrome sketch treatment derived from the artwork.
- Sunrise: over 15 s a real sunrise light comes over the painting — not a flat colour layer: it starts warm and low near the hills on the horizon, slowly spreads up into the sky, and the blues gently turn into soft gold and peach, with the brushstrokes kept visible — while the painted crescent moon in the top-right turns into the sun as one smooth change, not an image swap: the dark part of the crescent fills in until it is a full round disc, its colour goes from pale yellow to warm gold, and its glow grows larger and softer. The painting's brushstroke texture stays visible around and through the moon/sun. Once complete, the full morning painting stays completely still on screen for 10 s before the credits.
- Letting go during the sunrise or the morning: the screen fades toward black over 5 s; pressing again lifts it in 1 s.
- Credits: high contrast over the morning, fully visible for 10 s, then a 2 s fade to black.
- End: black fade.

## Light reveal order

1. Windows of the houses.
2. Surrounding house and village areas.
3. Stars and sky highlights.

The sky flow is separate from brightness progression and begins only after full brightness. Only the sky moves: its brushstrokes shift gently back and forth along the direction of the swirls, as a slow wave travelling left to right, as if the clouds are flowing. The village, the hills and the cypress tree stay completely still.

## Typography

- Font: **Inria Serif**.
- Use one consistent font family for the title, Connect, status copy, pressure feedback, errors, and credits.
- Set the desktop start-screen title to 48 pt and the Connect label to 32 px; scale the title down on narrow screens to prevent overflow.
- Size the rounded Connect button from its label and padding rather than a fixed width or height.
- The start title and Connect control are intentionally prominent, as shown in the reference.
