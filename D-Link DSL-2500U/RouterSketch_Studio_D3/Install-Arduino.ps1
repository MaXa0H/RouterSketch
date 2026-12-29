param(
    [string]$Sketchbook=(Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'Arduino'),
    [string]$Zig
)
$ErrorActionPreference='Stop'
if (!$Zig) {
    $paths=@($env:ROUTERSKETCH_ZIG)
    $Zig=$paths | Where-Object { $_ -and (Test-Path -LiteralPath $_ -PathType Leaf) } | Select-Object -First 1
    if (!$Zig) { $Zig=(Get-Command zig -ErrorAction Stop).Source }
}
$compiler=(Resolve-Path -LiteralPath $Zig).Path.Replace('\','/')
$headers=(Join-Path (Split-Path -Parent $compiler) 'lib/include').Replace('\','/')
if (!(Test-Path -LiteralPath (Join-Path $headers 'stdint.h'))) { throw 'Select Zig 0.13.0 with lib/include.' }
$python=(& py -3 -c 'import sys; print(sys.executable)').Trim().Replace('\','/')
if ($LASTEXITCODE -ne 0 -or !(Test-Path -LiteralPath $python)) { throw 'Python 3 is required for the image packer.' }
$board=Join-Path $Sketchbook 'hardware/rsstudio/mips'
$marker=Join-Path $board 'boards.txt'
if ((Test-Path -LiteralPath $board) -and (!(Test-Path -LiteralPath $marker) -or
    !((Get-Content -LiteralPath $marker -Raw).Contains('DSL2500U_D3_STUDIO')))) { throw 'This board folder already belongs to another platform.' }
$null=New-Item -ItemType Directory -Force -Path (Join-Path $board 'cores/studio'),(Join-Path $board 'tools')
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'ide/boards.txt'),(Join-Path $PSScriptRoot 'ide/platform.txt') -Destination $board -Force
Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot 'core') -File | Copy-Item -Destination (Join-Path $board 'cores/studio') -Force
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'tools/pack.py') -Destination (Join-Path $board 'tools') -Force
$settings="compiler.tool=$compiler`ncompiler.headers=$headers`ncompiler.python=$python`n"
[IO.File]::WriteAllText((Join-Path $board 'platform.local.txt'),$settings,[Text.UTF8Encoding]::new($false))
Write-Output "Installed RouterSketch Studio D3 in $board"
