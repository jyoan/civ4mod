# Promotion Icon Generation

## Design Policy

- Match the classic Civilization IV: Beyond the Sword interface.
- Use pictograms, heraldic emblems, and embossed symbols.
- Prioritize readability at 64 x 64 pixels.
- Use subject-appropriate colors rather than enforcing a gold-only palette.
- Keep the composition simple and consistent.
- Use a dark blue background by default, but allow alternatives when appropriate.
- Do not generate an outer frame. Frames and transparency masks are applied during conversion.

## Positive Prompt

A classic Civilization IV unit promotion icon depicting {subject}, stylized heraldic pictogram, bold simplified emblem, thick recognizable silhouette, shallow embossed relief, bright beveled edges, subtle dark drop shadow, limited subject-appropriate color palette, strong color contrast, centered composition, large symbol filling most of the canvas, designed for readability at 64x64 pixels, classic 2005 PC strategy game UI aesthetic, dark background, square composition, no outer border.

## Negative Prompt

photorealistic, realistic illustration, oil painting, intricate details, thin lines, complex scenery, busy background, tiny objects, excessive ornamentation, excessive gloss, modern mobile game icon, text, watermark, signature, outer frame, gold border

## Exceptions

- Historical emblems may contain lettering when essential.
- Multicolored heraldry is allowed.
- Background colors may vary to improve contrast.
- Secondary symbols are allowed if they remain readable at 64 x 64 pixels.

## Subject Definitions

Read the corresponding Type and subject from docs/graphics-list.md.

## Style References

Use the original Civilization IV promotion icon contact sheets in art-src/reference/ as visual references.

## Output

- PNG
- Square aspect ratio
- 1024 x 1024 pixels or higher recommended
- Filename: corresponding Type name + .png
- Example: PROMOTION_BUSHIDO.png