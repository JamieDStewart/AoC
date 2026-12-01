<#
.SYNOPSIS
    Creates a new Advent of Code day: years/<Year>/days/day_XX.cpp from the
    template, plus empty input and sample files. Existing files are left alone.
.EXAMPLE
    ./scripts/new_day.ps1 -Year 2026 -Day 1 "Secret Entrance"
#>
param(
    [Parameter(Mandatory = $true)][ValidateRange(2015, 2100)][int]$Year,
    [Parameter(Mandatory = $true)][ValidateRange(1, 25)][int]$Day,
    [Parameter(Position = 0)][string]$Title = "",
    # Skip opening the new file in VS Code.
    [switch]$NoOpen
)

$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $PSScriptRoot
$yearDir = Join-Path $root "years/$Year"
$dayName = 'day_{0:D2}' -f $Day
if ([string]::IsNullOrWhiteSpace($Title)) { $Title = "Day $Day" }

$daysDir = Join-Path $yearDir 'days'
New-Item -ItemType Directory -Force -Path $daysDir, (Join-Path $yearDir 'input'), (Join-Path $yearDir 'sample') | Out-Null

$sourcePath = Join-Path $daysDir "$dayName.cpp"
if (Test-Path $sourcePath) {
    Write-Host "Already exists: $sourcePath"
}
else {
    $template = Get-Content -Raw (Join-Path $root 'templates/day.cpp.template')
    $source = $template.Replace('{{YEAR}}', "$Year").Replace('{{DAY}}', "$Day").Replace('{{TITLE_STRING}}', $Title.Replace('"', '\"')).Replace('{{TITLE}}', $Title)
    [System.IO.File]::WriteAllText($sourcePath, $source, (New-Object System.Text.UTF8Encoding $false))
    Write-Host "Created:        $sourcePath"
}

foreach ($kind in 'input', 'sample') {
    $dataPath = Join-Path $yearDir "$kind/$dayName.txt"
    if (-not (Test-Path $dataPath)) {
        New-Item -ItemType File -Path $dataPath | Out-Null
        Write-Host "Created:        $dataPath"
    }
}

Write-Host ""
Write-Host "Paste the puzzle input into years/$Year/input/$dayName.txt and the example into years/$Year/sample/$dayName.txt."
Write-Host "The next build picks the new file up."

if (-not $NoOpen -and (Get-Command code -ErrorAction SilentlyContinue)) {
    code --reuse-window $sourcePath
}
