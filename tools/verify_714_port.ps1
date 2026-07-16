$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)

function Read-ProjectFile([string]$relativePath) {
    $path = Join-Path $projectRoot $relativePath
    if (-not (Test-Path -LiteralPath $path)) {
        throw "Missing project file: $relativePath"
    }
    return Get-Content -LiteralPath $path -Raw
}

$syscfg = Read-ProjectFile "empty.syscfg"
$motor = Read-ProjectFile "hardware/hw_motor.c"
$encoder = Read-ProjectFile "hardware/hw_encoder.c"
$key = Read-ProjectFile "hardware/hw_key.c"
$button = Read-ProjectFile "middle/mid_button.c"
$oled = Read-ProjectFile "hardware/hw_oled.c"
$remind = Read-ProjectFile "hardware/hw_remind.c"
$ccxml = Read-ProjectFile "targetConfigs/MSPM0G3507.ccxml"

$failures = [System.Collections.Generic.List[string]]::new()

function Assert-Match([string]$name, [string]$text, [string]$pattern) {
    if ($text -notmatch $pattern) {
        $failures.Add($name)
    }
}

function Assert-NotMatch([string]$name, [string]$text, [string]$pattern) {
    if ($text -match $pattern) {
        $failures.Add($name)
    }
}

# SysConfig pin and peripheral contract.
Assert-Match "TB6612 PA14/PA15/PA12/PA13" $syscfg '(?s)\$name\s*=\s*"TB6612".*assignedPin\s*=\s*"14".*assignedPin\s*=\s*"15".*assignedPin\s*=\s*"12".*assignedPin\s*=\s*"13"'
Assert-Match "Motor PWM uses TIMA1" $syscfg '(?s)\$name\s*=\s*"PWM_MOTOR".*peripheral\.\$assign\s*=\s*"TIMA1"'
Assert-Match "Motor PWM PB0/PA16" $syscfg '(?s)ccp0Pin\.\$assign\s*=\s*"PB0".*ccp1Pin\.\$assign\s*=\s*"PA16"'
Assert-Match "Motor PWM period 5000" $syscfg 'timerCount\s*=\s*5000'
Assert-Match "Left encoder PA27/PA26" $syscfg '(?s)\$name\s*=\s*"ENCODER".*assignedPin\s*=\s*"27".*assignedPin\s*=\s*"26"'
Assert-Match "Right encoder PA31/PA28" $syscfg '(?s)\$name\s*=\s*"ENCODER".*assignedPin\s*=\s*"31".*assignedPin\s*=\s*"28"'
Assert-Match "JY901 SDA PB16" $syscfg '(?s)\$name\s*=\s*"GYRO_IIC".*GYRO_SDA.*assignedPort\s*=\s*"PORTB".*assignedPin\s*=\s*"16"'
Assert-Match "JY901 SCL PB15" $syscfg '(?s)\$name\s*=\s*"GYRO_IIC".*GYRO_SCL.*assignedPort\s*=\s*"PORTB".*assignedPin\s*=\s*"15"'
Assert-Match "Four task keys" $syscfg '(?s)\$name\s*=\s*"KEY".*associatedPins\.create\(4\).*assignedPin\s*=\s*"25".*assignedPin\s*=\s*"24".*assignedPin\s*=\s*"24".*assignedPin\s*=\s*"25"'
Assert-Match "Tracking PA0/PA1" $syscfg '(?s)\$name\s*=\s*"TRACKING_IIC".*assignedPin\s*=\s*"0".*assignedPin\s*=\s*"1"'
Assert-Match "OLED SPI1 PB9/PB8/PB7" $syscfg '(?s)\$name\s*=\s*"SPI_OLED".*peripheral\.\$assign\s*=\s*"SPI1".*sclkPin\.\$assign\s*=\s*"PB9".*mosiPin\.\$assign\s*=\s*"PB8".*misoPin\.\$assign\s*=\s*"PB7"'
Assert-Match "OLED control PB10/PB11/PB14" $syscfg '(?s)\$name\s*=\s*"OLED".*assignedPin\s*=\s*"10".*assignedPin\s*=\s*"11".*assignedPin\s*=\s*"14"'
Assert-Match "LED PB22" $syscfg '(?s)\$name\s*=\s*"LED".*assignedPort\s*=\s*"PORTB".*assignedPin\s*=\s*"22"'
Assert-Match "Reminder PB17" $syscfg '(?s)\$name\s*=\s*"REMIND".*assignedPort\s*=\s*"PORTB".*assignedPin\s*=\s*"17"'
Assert-Match "20 ms TIMA0 control timer" $syscfg '(?s)\$name\s*=\s*"TIMER_TICK".*timerPeriod\s*=\s*"20ms".*peripheral\.\$assign\s*=\s*"TIMA0"'
Assert-Match "SWD PA19/PA20" $syscfg '(?s)swdioPin\.\$suggestSolution\s*=\s*"PA19".*swclkPin\.\$suggestSolution\s*=\s*"PA20"|(?s)swclkPin\.\$suggestSolution\s*=\s*"PA20".*swdioPin\.\$suggestSolution\s*=\s*"PA19"'
Assert-NotMatch "No unused conflicting modules" $syscfg 'POWER_ADC|SPARE_PWM|OLED_IIC|UART2|SERVO_IIC|RANGING_IIC|BLE_UART|PWM_BEEP'

# Driver contract.
Assert-Match "Motor uses TB6612 directions" $motor 'TB6612_(AIN1|AIN2|BIN1|BIN2)'
Assert-Match "Motor uses TimerA PWM" $motor 'DL_TimerA_setCaptureCompareValue\(\s*PWM_MOTOR_INST'
Assert-NotMatch "Motor no longer uses four PWM inputs" $motor 'PWM_MOTORL|PWM_MOTORR'
Assert-Match "Encoder reads PA26 left B" $encoder 'ENCODER_E1B_PIN'
Assert-Match "Encoder reads PA28 right B" $encoder 'ENCODER_E2B_PIN'
Assert-Match "Encoder only clears A phases" $encoder 'ENCODER_E1A_PIN\s*\|\s*ENCODER_E2A_PIN'
Assert-NotMatch "No center key hardware read" $key 'CENTER|\.mid'
Assert-NotMatch "No center key registration" $button 'BUTTON_MID|button_mid_read'
Assert-Match "OLED uses SPI transmit" $oled 'DL_SPI_transmitData8\(SPI_OLED_INST'
Assert-Match "OLED controls CS/DC/RES" $oled 'OLED_(CS|DC|RES)_(Set|Clr)'
Assert-NotMatch "OLED no software I2C transport" $oled 'OLED_SCL_|OLED_SDA_'
Assert-Match "Reminder is digital PB17 output" $remind 'REMIND_REMIND_PIN_PIN'
Assert-NotMatch "Reminder no PWM calls" $remind 'DL_Timer[A-Z]_setCaptureCompareValue|PWM_BEEP'
Assert-Match "J-Link target configuration" $ccxml 'segger_j-link|J-Link|SEGGER'

if ($failures.Count -gt 0) {
    Write-Host "714 port verification FAILED ($($failures.Count) checks):" -ForegroundColor Red
    foreach ($failure in $failures) {
        Write-Host "  - $failure"
    }
    exit 1
}

Write-Host "714 port verification PASSED (all static mappings and driver contracts)." -ForegroundColor Green
