$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force build | Out-Null
Write-Host "Building C11 engine as a Windows DLL..."
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -shared c_engine\*.c -o build\deltarescue.dll
if ($LASTEXITCODE -ne 0) { throw "C engine DLL build failed." }
Write-Host "Created build\deltarescue.dll"
