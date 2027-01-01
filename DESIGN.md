# PGlove website design system

## Reference and scope
- Reference page inspected: https://www.google.com/chrome/ (live Firecrawl capture, 1 January 2027).
- Existing product site inspected: https://pglove.jo3.org/ (live Firecrawl capture, 1 January 2027).
- This is a design translation, not a reproduction. Do not use Google's logo, proprietary illustrations, exact copy, or claim affiliation.

## Observed reference characteristics
- Light canvas with generous whitespace and a restrained blue action color.
- Product-first headline and a clear primary download action.
- Navigation groups product topics such as safety, mobile, extensions and updates.
- Alternating feature sections, explanatory copy and large product imagery/video.
- Rounded controls and cards; simple typography and clear content hierarchy.
- Extracted brand colors: primary #1A73E8, secondary #E8F0FE, accent #1967D2, background #FFFFFF, primary text #202124, link #1967D2.
- Extracted font families: Google Sans / Google Sans Text. PGlove should use its own available font stack (Inter, Arial, sans-serif) rather than load Google's proprietary font.
- Extracted card radius: 24px; primary button radius: 32px. These are reference values, not requirements for every PGlove component.

## PGlove translation
- Brand: retain PGlove name, logo and original product voice.
- Palette: white canvas, #202124 text, #5F6368 muted text, #1769E0 primary action, #F6F9FE soft section background, #DADCE0 dividers.
- Typography: Inter/Arial with tight product headlines and readable body copy.
- Layout: centered content width, spacious hero, clear navigation, alternating feature/story sections, real screenshots and video.
- Components: pill-shaped primary actions, 24–28px rounded media/cards, subtle borders and restrained shadows.
- Motion: use short transitions only where they clarify interaction; honor prefers-reduced-motion.
- Avoid: neon gradients, excessive glowing cards, fake interface mockups presented as real screenshots, invented performance claims, generic AI-sounding slogans, decorative badges repeated in every section.

## Content and evidence rules
- Clearly distinguish legacy v1.x, current v2.x development work, prototypes and verified releases.
- Screenshots/video must come from an installed, launched build. Label the build/platform and capture date.
- Never claim privacy, speed, compatibility or feature parity without test evidence.
- Keep downloads linked to the official GitHub Releases page and show channel/status clearly.

## Implementation
- `assets/product-site.css` is a progressive override loaded by `index.html`.
- Secondary pages use the shared `assets/product-site.css` plus their own semantic page content.
- Validate desktop and mobile layout, keyboard focus, contrast, reduced motion, and links before deployment.
- Source: Google Chrome public product page, https://www.google.com/chrome/ (accessed 2027-01-01).
