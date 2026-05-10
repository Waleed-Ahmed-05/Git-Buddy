#!/usr/bin/env powershell
# AI Integration Setup and Verification Script for Git Buddy

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Git Buddy - AI Integration Setup" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Function to check if command exists
function Test-CommandExists {
    param($command)
    try {
        if (Get-Command $command -ErrorAction Stop) {
            return $true
        }
    }
    catch {
        return $false
    }
}

# Check prerequisites
Write-Host "[1/5] Checking Prerequisites..." -ForegroundColor Yellow
Write-Host ""

$requirements = @(
    @{ Name = "CMake"; Command = "cmake" },
    @{ Name = "Git"; Command = "git" },
    @{ Name = "Visual Studio Build Tools"; Command = "cmake" }  # Indirect check
)

foreach ($req in $requirements) {
    if (Test-CommandExists $req.Command) {
        Write-Host "  ✓ $($req.Name) found" -ForegroundColor Green
    }
    else {
        Write-Host "  ✗ $($req.Name) NOT found - Please install it!" -ForegroundColor Red
    }
}

Write-Host ""
Write-Host "[2/5] Checking Dependencies..." -ForegroundColor Yellow
Write-Host ""

# Check for required header
$json_header = ".\imgui\nlohmann\json.hpp"
if (Test-Path $json_header) {
    Write-Host "  ✓ nlohmann/json header found" -ForegroundColor Green
}
else {
    Write-Host "  ⚠ nlohmann/json header NOT found" -ForegroundColor Yellow
    Write-Host "    Download from: https://github.com/nlohmann/json/releases" -ForegroundColor Yellow
    Write-Host "    Extract json.hpp to: .\imgui\nlohmann\" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "[3/5] Verifying AI Services Files..." -ForegroundColor Yellow
Write-Host ""

$files = @(
    "AI_Services\ApiClient.h",
    "AI_Services\ApiClient.cpp",
    "AI_Services\GeminiAI.h",
    "AI_Services\GeminiAI.cpp",
    "AI_Services\GitChangeAnalyzer.h",
    "AI_Services\GitChangeAnalyzer.cpp",
    "AI_Services\AISettings.h",
    "AI_Services\AISettings.cpp",
    "AI_Services\AIIntegrationService.h",
    "AI_Services\AIIntegrationService.cpp",
    "AI_Services\AI_INTEGRATION_GUIDE.md",
    "AI_Services\GuiIntegrationExample.h"
)

$all_found = $true
foreach ($file in $files) {
    if (Test-Path $file) {
        Write-Host "  ✓ $file" -ForegroundColor Green
    }
    else {
        Write-Host "  ✗ $file MISSING!" -ForegroundColor Red
        $all_found = $false
    }
}

Write-Host ""
Write-Host "[4/5] Configuration Steps..." -ForegroundColor Yellow
Write-Host ""

Write-Host "  1. Get Free Gemini API Key:" -ForegroundColor Cyan
Write-Host "     - Visit: https://ai.google.dev/" 
Write-Host "     - Click 'Get API Key'"
Write-Host "     - Copy your key (starts with 'AIza...')"
Write-Host ""

Write-Host "  2. Install Dependencies (use vcpkg):" -ForegroundColor Cyan
Write-Host "     - vcpkg install curl:x64-windows"
Write-Host "     - vcpkg install nlohmann-json:x64-windows"
Write-Host ""

Write-Host "  3. Update CMakeLists.txt:" -ForegroundColor Cyan
Write-Host "     - Follow instructions in AI_INTEGRATION_GUIDE.md"
Write-Host ""

Write-Host ""
Write-Host "[5/5] Setup Instructions Summary..." -ForegroundColor Yellow
Write-Host ""

Write-Host "Next Steps:" -ForegroundColor Cyan
Write-Host ""
Write-Host "1. Read AI_INTEGRATION_GUIDE.md for detailed setup"
Write-Host "2. Update your CMakeLists.txt with AI_Services sources"
Write-Host "3. Install required dependencies (curl, nlohmann_json)"
Write-Host "4. Add includes to GuiMain.cpp (see GuiIntegrationExample.h)"
Write-Host "5. Build and test"
Write-Host ""

Write-Host "Quick Verification:" -ForegroundColor Cyan
Write-Host ""
Write-Host "  Internet Check:" -ForegroundColor Yellow
$internet_available = Test-Connection -ComputerName "google.com" -Count 1 -Quiet
if ($internet_available) {
    Write-Host "    ✓ Internet connection available" -ForegroundColor Green
}
else {
    Write-Host "    ✗ No internet connection (needed for AI features)" -ForegroundColor Red
}

Write-Host ""
Write-Host "Setup Complete! Follow the configuration steps above." -ForegroundColor Cyan
Write-Host ""

# Prompt to open documentation
$open_docs = Read-Host "Open AI_INTEGRATION_GUIDE.md? (Y/n)"
if ($open_docs -ne "n") {
    Start-Process "AI_Services\AI_INTEGRATION_GUIDE.md"
}
