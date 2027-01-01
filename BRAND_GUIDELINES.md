# PGlove brand and motion guidelines

## Identity
The PGlove mark is an original open-loop symbol: a continuous browser-like path held inside an incomplete orbit, with a small mint signal point. It is designed to read as navigation, curiosity and forward movement without resembling another browser's trademark.

## Logo files
- `assets/pglove-mark.svg` — primary vector symbol with restrained built-in motion.
- Use the SVG for the website header, loader and app/web identity where SVG is supported.
- Keep the viewBox square and preserve clear space of at least 12% of the mark width.
- Do not recolour the mark into a four-colour browser-wheel arrangement, stretch it, add outlines, or place it on busy backgrounds.

## Motion
- The outer loop rotates slowly; the signal point gently breathes.
- Header use should remain visually quiet. The loader may use a slightly larger scale drift.
- Motion is decorative and must never be required to understand a control.
- The SVG and page CSS both respect `prefers-reduced-motion: reduce`.

## Website navigation
- Primary navigation stays short: Overview, Features, Explore, Development, Demo and Get PGlove.
- Explore groups the secondary destinations into a compact panel with a short description for each.
- The menu uses native `details/summary` semantics so it works without a JavaScript dependency and remains keyboard operable.
- On small screens, the menu becomes a single-column disclosure inside the mobile navigation panel.

## Design references
- Arc's former compact sidebar/navigation ideas are used only as broad interaction inspiration.
- Dia's product-first storytelling informs concise, human feature descriptions.
- Chrome's AI innovations page informs the use of focused feature demonstrations and motion-led explanations.
- PGlove keeps its own name, symbol, copy, palette and product UI. No third-party logos, exact layouts or proprietary assets are reused.

## Accessibility and validation
- Keep visible keyboard focus.
- Test menu open/close with keyboard and touch.
- Check at 320px, 390px, 768px, 1280px and 1440px widths.
- Confirm reduced-motion mode stops decorative logo/menu motion.
- Do not use mockups as proof of a shipped browser feature; label concepts and capture actual application screenshots separately.
