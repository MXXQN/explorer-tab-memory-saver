# Explorer Tab Memory Saver

Close the last File Explorer window with your tabs open. Reopen Explorer to **Home** or **This PC** and the folder you were using appears first. The other tabs reopen in the same window. If you open a specific folder, it stays selected.

This is the session-only mod. It does not group separate windows, add buttons or change keyboard shortcuts. If you use [Explorer Tab Manager](https://github.com/MXXQN/explorer-tab-manager), leave Saver disabled.

## Install

Saver restores tabs in one window with Windhawk alone. [Explorer Tabs Session Saver](https://windhawk.net/mods/explorer-tabs-session-saver) and [Explorer Tabs Session Saver Revamped](https://windhawk.net/mods/explorer-tabs-session-saver-revamped) need a separate utility to group the restored folders in one window.

Install [Explorer Tab Memory Saver](https://windhawk.net/mods/explorer-tab-memory) in Windhawk on Windows 11 with native tabs. Enable only one tab restoration mod at a time.

## What's new in 1.0.0

* The active folder opens before the remaining tabs. Supported builds use background tabs to avoid switching through every folder.
* Opening a saved folder selects its existing position. Duplicate tabs are preserved.
* Closing during a partial restore keeps the last complete session. The mod reuses the encrypted session format from 0.3.0.

Windows supplies the initial order, which may differ after dragging tabs. Each Windows account has separate encrypted storage. The optional Windows account SID setting limits which account runs the mod.

## Tests

Run `tests/session-tests.ps1 -Compiler "path\to\Windhawk\Compiler\bin\clang++.exe"` in PowerShell 7 on Windows. The tests use temporary folders and synthetic paths.

[Maxxwell Quinn](https://github.com/MXXQN) · [MIT license](LICENSE)
