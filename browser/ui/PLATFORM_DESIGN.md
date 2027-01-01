# PGlove platform-aware desktop design

PGlove should keep one recognizable product identity while respecting the
operating system hosting the desktop browser. These are design references and
acceptance criteria, not a claim that PGlove embeds three native UI frameworks.

## Windows — Fluent / WinUI influence

Reference: [Microsoft WinUI XAML](https://github.com/microsoft/microsoft-ui-xaml)
and [Windows design guidelines](https://learn.microsoft.com/windows/apps/design/).

- Prefer clear command hierarchy, predictable navigation and responsive layouts.
- Use familiar control sizing, keyboard focus, hover/pressed/disabled states and
  high-DPI scaling.
- Use restrained elevation and translucent materials only where the host
  supports them; do not imitate Mica with a costly blur on every surface.
- Keep PGlove's brand accent, but allow system light/dark preferences.

WinUI is a native Windows framework. PGlove's current desktop shell is CEF
Views/C++, so this PR borrows interaction and visual principles rather than
adding a WinUI dependency or claiming XAML controls are in use.

## macOS — Human Interface Guidelines

Reference: [Designing for macOS](https://developer.apple.com/design/human-interface-guidelines/designing-for-macos)
and [The menu bar](https://developer.apple.com/design/human-interface-guidelines/the-menu-bar).

- Respect the native menu bar and standard File, Edit, View, Window and Help
  command placement.
- Support keyboard shortcuts, trackpad navigation, full-screen and resizable
  windows; keep commands discoverable without relying on pointer hover.
- Use system typography and familiar macOS spacing in the web start page.
- Native menus, titlebar integration and window restoration remain native-host
  work; CSS cannot provide those system-level behaviours.

## Linux — desktop environment conventions

Reference: [Linux GUI components overview](https://www.tutorialspoint.com/article/working-and-components-of-linux-gui-with-examples).

- Do not assume one Linux desktop. GNOME, KDE Plasma and other environments
  can differ in window management, theme, decoration and toolkit conventions.
- Respect system fonts, light/dark preferences, keyboard navigation, display
  scaling and desktop file/dialog behaviour where the host exposes them.
- Keep the browser usable under common X11 and Wayland sessions. Avoid hard
  dependencies on GTK or Qt solely to style the CEF-rendered start page.
- Native file pickers, portal integration and desktop-environment testing are
  separate native-host tasks.

## Shared product rules

- Keep the PGlove brand, information hierarchy and core browser workflows
  consistent across platforms.
- Use semantic HTML, visible keyboard focus, sufficient contrast and reduced
  motion support.
- Prefer system font stacks and responsive layouts over fixed pixel sizing.
- Avoid platform spoofing: adapt only the start page's typography, spacing and
  surface treatment. Do not pretend the browser has native menus or dialogs
  until the native host implements and tests them.

## Implementation status

This change adds platform detection and CSS tokens to the start-page prototype.
The start page is still not connected to the native CEF browser host, as noted
in [the browser implementation status](../README.md). The native CEF window
currently uses Alloy Views. Native menu bars, OS-specific titlebar behaviour,
GTK/Qt/portal integration and end-to-end desktop UX tests are not delivered by
this CSS layer and must be implemented and tested separately.
