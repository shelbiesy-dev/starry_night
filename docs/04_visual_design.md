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
- After the layer is fully in, hard presses while fully lit create 5–8 sharp white stars at random upper-sky positions only. Each has a crisp bright center, faint blue-white glow, and thin rays; stars fade in, shine for 1.5–3 s, then fade out.
- About one in three hard presses adds a thin-tailed diagonal shooting star across the upper sky in about 1 s.
- Fog state: translucent neutral-blue-gray veil over the sky and village.
- Pencil fault: monochrome sketch treatment derived from the artwork.
- Morning: warm yellow-orange wash; moon/sun replacement or mask.
- Credits: high contrast over the morning and final fade.
- End: black fade.

## Light reveal order

1. Windows of the houses.
2. Surrounding house and village areas.
3. Stars and sky highlights.

The sky drift is separate from brightness progression and begins only after full brightness.

## Typography

- Font: **Inria Serif**.
- Use one consistent font family for the title, Connect, status copy, pressure feedback, errors, and credits.
- Set the desktop start-screen title to 48 pt and the Connect label to 32 px; scale the title down on narrow screens to prevent overflow.
- Size the rounded Connect button from its label and padding rather than a fixed width or height.
- The start title and Connect control are intentionally prominent, as shown in the reference.
