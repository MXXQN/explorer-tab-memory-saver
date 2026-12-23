# Explorer Tab Memory Saver

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/mxxqn)

Ever closed File Explorer and immediately wished you had those tabs back? Open **Home** or **This PC** and Saver brings them back in one window, starting with the folder you were using. If you open a folder directly, that folder stays selected.

There are no new buttons or shortcuts to learn. Just enable the mod in Windhawk.

If you also want pinned tabs, search and separate workspaces, [see Explorer Tab Manager in action](https://github.com/MXXQN/explorer-tab-manager#readme). Disable Saver before switching to Manager.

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
