$ErrorActionPreference = "Stop"
$proj = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$c = Get-Content (Join-Path $proj "hardware\hw_jy901s.c") -Raw
$h = Get-Content (Join-Path $proj "hardware\hw_jy901s.h") -Raw
if ($c -notmatch "jy901s_uart_parse_byte") { throw "missing jy901s_uart_parse_byte parser entry" }
if ($c -notmatch "0x53") { throw "missing JY angle frame type 0x53" }
if ($c -notmatch "int16_t") { throw "missing signed int16_t conversion" }
if ($c -notmatch "32768\.0f" -or $c -notmatch "180\.0f") { throw "missing angle scale raw/32768*180" }
if ($c -notmatch "Tuoluoyi_INST_IRQHandler") { throw "missing UART2/Tuoluoyi IRQ handler" }
if ($h -notmatch "jy901s_uart_parse_byte") { throw "missing parser declaration in header" }
"JY901S UART parser static checks passed"
