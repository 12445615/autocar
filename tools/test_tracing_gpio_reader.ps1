$ErrorActionPreference = "Stop"
$proj = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$c = Get-Content (Join-Path $proj "hardware\hw_tracing.c") -Raw
$sys = Get-Content (Join-Path $proj "empty.syscfg") -Raw
if ($c -notmatch "huidu_PORT") { throw "missing huidu_PORT GPIO reader" }
foreach ($idx in 0..7) {
    if ($c -notmatch "huidu_PIN_${idx}_PIN") { throw "missing huidu_PIN_${idx}_PIN reader" }
}
if ($c -notmatch "tracing_data_O\s*=\s*0") { throw "missing tracing_data_O reconstruction" }
if ($c -match "get_tracing_data\(TRACING_ADDRESS\)\s*;\s*O_TO_B\(\)") { throw "tracing_Digital still depends on old I2C read path" }
foreach ($pin in "PB1","PB2","PB3","PB4","PB5","PB6","PB12","PB13") {
    if ($sys -notmatch [regex]::Escape($pin)) { throw "missing syscfg pin $pin" }
}
"Tracing GPIO reader static checks passed"
