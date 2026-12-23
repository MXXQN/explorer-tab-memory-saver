# Explorer Tab Memory Saver

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/mxxqn)

Close the last File Explorer window with your tabs open. Reopen Explorer to **Home** or **This PC** and the folder you were using appears first. The other tabs reopen in the same window. If you open a specific folder, it stays selected.

Saver needs only Windhawk. It keeps your existing shortcuts and adds no buttons to Explorer.

Want to pin tabs, search open folders or organize projects into workspaces? [Explorer Tab Manager](https://github.com/MXXQN/explorer-tab-manager) includes session restore and all three features. Disable Saver before enabling Tab Manager.

[Watch the Explorer Tab Manager demo](https://github.com/MXXQN/explorer-tab-manager#demo) to see workspaces and custom shortcuts. These features are exclusive to Manager.

## Install

Install [Explorer Tab Memory Saver](https://windhawk.net/mods/explorer-tab-memory) in Windhawk on Windows 11 with native tabs. Enable only one tab restoration mod at a time.

## What's new in 1.0.0

* The initial wait on Home and This PC dropped from 360 ms to 45 ms. Your active folder appears first.
* On supported Windows 11 builds, the remaining tabs load in the background without flashing each folder on screen.
* Opening a saved folder selects its existing position. Duplicate tabs are preserved.
* Closing during a partial restore keeps the last complete session. The mod reuses the encrypted session format from 0.3.0.

Windows supplies the initial order, which may differ after dragging tabs. Each Windows account has separate encrypted storage. The optional Windows account SID setting limits which account runs the mod.

## Tests

Run `tests/session-tests.ps1 -Compiler "path\to\Windhawk\Compiler\bin\clang++.exe"` in PowerShell 7 on Windows. The tests use temporary folders and synthetic paths.

[Maxxwell Quinn](https://github.com/MXXQN) · [MIT license](LICENSE)
