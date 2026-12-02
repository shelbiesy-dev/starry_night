# 04 — Visual Design

## Art direction

The experience uses the original *Starry Night* as the sole visual stage. The interface remains restrained: a neutral framed canvas, one small Connect control, tiny pressure feedback, and only necessary error copy.

Source artwork:

- `board/web/starry-night.jpg`
- Original image dimensions are preserved, but the live view crops to fit the frame and phone viewport.

## Layout

- Full browser viewport.
- Neutral background surrounding an inset painting frame.
- Painting frame is the visual focus.
- **Connect** is top-left.
- At 390 px phone width (iPhone 16), the painting fills the screen height and shows the center of the painting, including the village and large swirl.
- A small idle pressure glow may be placed without competing with the artwork. It grows with pressure and never shows a number or numbered bar.
- Error copy is legible at its visual center or in a reserved lower area where it does not obscure the scene.

## Frame and image behavior

- Desktop: preserve the painting aspect ratio within the frame.
- Phone at 390 px wide: fill the screen height and center the painting in the frame, showing the village and large swirl.
- Other small viewports: fill the frame and crop only as needed.
- Never stretch or distort the artwork.
- The frame and artwork may share the same proportions, but the outer inset remains visible.

## Color and treatments

- Initial painting: 10% effective brightness, retaining the deep blues and a nearly black sky.
- Lit painting: progressively recover the blue, yellow, cream, and cypress silhouette palette.
- Hard press: subtle 0.5 s twinkles on stars and house windows.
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
- Use one consistent font family for Connect, status copy, pressure feedback, errors, and credits.
- Keep text quiet and readable; no oversized decorative HUD treatment.
