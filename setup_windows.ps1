# 1. Install modern C++20 compiler via WinGet
winget install --id BrechtSanders.WinLibs.POSIX.UCRT -e --accept-source-agreements --accept-package-agreements

# 2. Add F5 / Ctrl+F5 keybindings to VS Code
$kbDir = "$env:APPDATA\Code\User"
$kbFile = "$kbDir\keybindings.json"
if (!(Test-Path $kbDir)) { New-Item -ItemType Directory -Path $kbDir | Out-Null }

$bindings = @(
    @{ key = "f5"; command = "workbench.action.tasks.runTask"; args = "CP: Run (Terminal)"; when = "editorLangId == cpp" },
    @{ key = "ctrl+f5"; command = "workbench.action.tasks.runTask"; args = "CP: Run (File Output)"; when = "editorLangId == cpp" }
)

if (Test-Path $kbFile) {
    $raw = (Get-Content $kbFile -Raw) -replace '(?m)^\s*//.*$', ''
    $existing = if ($raw.Trim()) { $raw | ConvertFrom-Json } else { @() }
    $existing = @($existing) + $bindings
    $existing | ConvertTo-Json -Depth 4 | Set-Content $kbFile
} else {
    $bindings | ConvertTo-Json -Depth 4 | Set-Content $kbFile
}

Write-Host "Setup complete! Restart VS Code, open the folder, and press F5 on any .cpp file." -ForegroundColor Green
