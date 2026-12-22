$ErrorActionPreference = "Stop"

# Добавляем UCRT64 в PATH, чтобы PowerShell видел cmake, ninja и g++
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH

if (-not (Test-Path "build")) {
    cmake -S . -B build -G Ninja
}

cmake --build build

Write-Host "--- Запуск TemplateProject ---" -ForegroundColor Cyan
.\build\TemplateProject.exe
