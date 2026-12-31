$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force build | Out-Null
Write-Host "`n[1/8] Compiling C engine..."
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic c_engine\*.c -o build\deltarescue.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation failed." }

$commands = @(
    @("test"),
    @("demo"),
    @("event-demo"),
    @("priority-demo"),
    @("carr-demo"),
    @("integration-demo"),
    @("solve-csv", "data\sample_network.csv", "5", "0", "3"),
    @("benchmark", "results\benchmark.csv")
)
$i = 2
foreach ($argsList in $commands) {
    Write-Host "`n[$i/8] Running: deltarescue $($argsList -join ' ')"
    & .\build\deltarescue.exe @argsList
    if ($LASTEXITCODE -ne 0) { throw "Command failed: $($argsList -join ' ')" }
    $i++
}
Write-Host "`nAll Phase 8 validation commands completed."
Write-Host "Benchmark output: results\benchmark.csv"
