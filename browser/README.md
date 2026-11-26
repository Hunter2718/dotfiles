# LibreWolf Rice

A privacy-first, container-based LibreWolf configuration using the Tokyo Night color scheme.

## Features

- LibreWolf with Resist Fingerprinting enabled.
- Default-deny JavaScript policy using uBlock Origin.
- Selective cookie persistence.
- Sidebery vertical tabs, containers, panels and tab trees.
- Dark Reader with Tokyo Night colors.
- Customized browser interface and internal pages.
- Casual I2P browsing through a local i2pd HTTP proxy.
- JetBrainsMono Nerd Font Mono typography.

## Dependencies

- LibreWolf
- JetBrainsMono Nerd Font Mono
- Sidebery
- Dark Reader
- uBlock Origin
- i2pd (optional, for I2P browsing)

## Installation

1. Install LibreWolf and the required extensions.
2. Open `about:profiles` and locate the active profile's root directory.
3. Close LibreWolf.
4. Copy `librewolf/chrome` into the profile directory.
5. Review and copy `librewolf/user.js` into the profile directory.
6. Restart LibreWolf.
7. Import `sidebery/settings.json` through Sidebery's settings.
8. Open the Sidebery sidebar and verify the custom styling.
9. Import `darkreader/settings.json` through Dark Reader's settings.
10. Import `ublock/rules.txt` under My rules and commit the imported rules.
11. Open the hamburger menu and go to setting->appearances->manage themes then click dark.
12. Right click the bookmark bar notification and click hide.

## I2P

The included Sidebery configuration expects an i2pd HTTP proxy at `127.0.0.1:4444`.

Install and configure i2pd separately if you intend to use the I2P container.

Browser containers are not a complete anonymity or security boundary.

## Privacy

Website data, credentials, session snapshots, browsing history and personal permission exceptions are intentionally excluded from this repository.

JavaScript, persistent cookies and other permissions should be granted individually to trusted websites.

## Credits

The browser configuration was originally inspired by dacctal's browser setup:

- [Original dotfiles](https://git.symlinx.net/daccfiles/tree/.config/browser_stuff)
- [The only browser I'm happy using](https://www.youtube.com/watch?v=6QttX3K7pRc)

The derived stylesheets have been modified to use Tokyo Night colors, rounded borders, custom typography and an expanded browser interface.

Derived CSS is distributed under GPLv3. See the accompanying license.
