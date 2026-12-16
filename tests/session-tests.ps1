param([Parameter(Mandatory)][string]$Compiler)
$ErrorActionPreference = 'Stop'
$dir = Join-Path ([IO.Path]::GetTempPath()) ("ExplorerTabSaverTests-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $dir | Out-Null
try {
    $source = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\explorer-tab-memory.wh.cpp'))
    $start = $source.IndexOf('static bool restore(IShellWindows*')
    $end = $source.IndexOf('static BOOL CALLBACK collectExplorerFrame(')
    $logic = $source.Substring($start, $end - $start)
    $logic = $logic.Replace('location(tabs.front().browser.Get())','Sim::path(tabs.front())')
    $logic = $logic.Replace('location(tabs[anchor].browser.Get())','Sim::path(tabs[anchor])')
    $logic = $logic.Replace('location(tab.browser.Get())','Sim::path(tab)')
    $mock = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'fake-shell.cpp'))
    $source = $source.Substring(0,$start) + $mock + [Environment]::NewLine + $logic
    $source = '#define Wh_GetModStoragePath(...) 0' + [Environment]::NewLine + $source
    $test = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'session-tests.cpp'))
    $cpp = Join-Path $dir 'test.cpp'
    $binary = Join-Path $dir 'ExplorerTabSaverTests.exe'
    [IO.File]::WriteAllText($cpp, $source + [Environment]::NewLine + $test)
    & $Compiler -target x86_64-w64-mingw32 -std=c++23 -fms-extensions -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -D_WIN32_IE=0x0A00 -DNTDDI_VERSION=0x0A000008 -static -O1 $cpp -o $binary -municode -lole32 -loleaut32 -lshell32 -luuid -ladvapi32 -lcrypt32
    if ($LASTEXITCODE) { throw 'Could not build session tests' }
    & $binary (Join-Path $dir 'test.bin')
    if ($LASTEXITCODE) { throw "Session tests failed ($LASTEXITCODE)" }
} finally {
    foreach ($name in 'test.cpp','ExplorerTabSaverTests.exe','test.bin') {
        $item = Join-Path $dir $name
        if (Test-Path -LiteralPath $item) { Remove-Item -LiteralPath $item }
    }
    if (!(Get-ChildItem -LiteralPath $dir -Force)) { Remove-Item -LiteralPath $dir }
}
