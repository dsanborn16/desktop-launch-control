# Desktop Launch Control System - Git Setup Script
# This script initializes a git repository and pushes to GitHub
# 
# Usage:
#   1. Create a new repository on GitHub (don't initialize with README)
#   2. Update the GITHUB_REPO variable below with your repo URL
#   3. Run this script: .\setup-git.ps1
#
# Author: Senior IoT Engineer
# Date: December 22, 2025

# ============================================
# Configuration
# ============================================
$GITHUB_REPO = "https://github.com/YOUR_USERNAME/desktop-launch-control.git"
# Example: "https://github.com/johndoe/desktop-launch-control.git"

# ============================================
# Color Output Functions
# ============================================
function Write-Success {
    param([string]$Message)
    Write-Host "OK $Message" -ForegroundColor Green
}

function Write-Info {
    param([string]$Message)
    Write-Host "-> $Message" -ForegroundColor Cyan
}

function Write-Warning {
    param([string]$Message)
    Write-Host "!! $Message" -ForegroundColor Yellow
}

function Write-Error {
    param([string]$Message)
    Write-Host "XX $Message" -ForegroundColor Red
}

# ============================================
# Check Git Installation
# ============================================
Write-Host "`n=== Desktop Launch Control - Git Setup ===" -ForegroundColor Magenta
Write-Host ""

Write-Info "Checking Git installation..."
try {
    $gitVersion = git --version
    Write-Success "Git is installed: $gitVersion"
} catch {
    Write-Error "Git is not installed!"
    Write-Host "Please install Git from: https://git-scm.com/download/win"
    exit 1
}

# ============================================
# Verify Repository URL
# ============================================
Write-Host ""
Write-Info "Repository URL: $GITHUB_REPO"

if ($GITHUB_REPO -eq "https://github.com/YOUR_USERNAME/desktop-launch-control.git") {
    Write-Warning "Please update the GITHUB_REPO variable in this script with your actual repository URL!"
    Write-Host ""
    Write-Host "Steps:"
    Write-Host "  1. Create a new repository on GitHub"
    Write-Host "  2. Copy the repository URL (https://github.com/username/repo.git)"
    Write-Host "  3. Edit this script and update GITHUB_REPO variable"
    Write-Host "  4. Run the script again"
    Write-Host ""
    exit 1
}

# ============================================
# Initialize Git Repository
# ============================================
Write-Host ""
Write-Info "Initializing Git repository..."

if (Test-Path ".git") {
    Write-Warning "Git repository already exists!"
    $response = Read-Host "Do you want to continue? This will not reinitialize. (y/n)"
    if ($response -ne "y") {
        Write-Info "Setup cancelled."
        exit 0
    }
} else {
    git init
    if ($LASTEXITCODE -eq 0) {
        Write-Success "Git repository initialized"
    } else {
        Write-Error "Failed to initialize Git repository"
        exit 1
    }
}

# ============================================
# Configure Git User (if not set)
# ============================================
Write-Host ""
Write-Info "Checking Git configuration..."

$gitUser = git config user.name
$gitEmail = git config user.email

if (-not $gitUser) {
    Write-Warning "Git user name not set"
    $userName = Read-Host "Enter your name for Git commits"
    git config user.name "$userName"
    Write-Success "Git user name set to: $userName"
}

if (-not $gitEmail) {
    Write-Warning "Git email not set"
    $userEmail = Read-Host "Enter your email for Git commits"
    git config user.email "$userEmail"
    Write-Success "Git email set to: $userEmail"
}

# ============================================
# Add Files to Git
# ============================================
Write-Host ""
Write-Info "Adding files to Git..."

git add .
if ($LASTEXITCODE -eq 0) {
    Write-Success "Files added to staging area"
} else {
    Write-Error "Failed to add files"
    exit 1
}

# ============================================
# Check Git Status
# ============================================
Write-Host ""
Write-Info "Git status:"
git status --short

# ============================================
# Create Initial Commit
# ============================================
Write-Host ""
Write-Info "Creating initial commit..."

git commit -m "Initial commit: Desktop Launch Control System

Features:
- ESP32 firmware with RFID authentication
- Dual OLED display support
- SK9822 LED strip control
- Python PC monitoring script
- Complete documentation and wiring guide"

if ($LASTEXITCODE -eq 0) {
    Write-Success "Initial commit created"
} else {
    Write-Warning "Commit may have failed (or no changes to commit)"
}

# ============================================
# Add Remote Repository
# ============================================
Write-Host ""
Write-Info "Adding remote repository..."

# Check if remote already exists
$remoteExists = git remote get-url origin 2>$null
if ($remoteExists) {
    Write-Warning "Remote 'origin' already exists: $remoteExists"
    $response = Read-Host "Do you want to update it to $GITHUB_REPO? (y/n)"
    if ($response -eq "y") {
        git remote set-url origin $GITHUB_REPO
        Write-Success "Remote URL updated"
    }
} else {
    git remote add origin $GITHUB_REPO
    if ($LASTEXITCODE -eq 0) {
        Write-Success "Remote repository added"
    } else {
        Write-Error "Failed to add remote repository"
        exit 1
    }
}

# ============================================
# Set Default Branch to 'main'
# ============================================
Write-Host ""
Write-Info "Setting default branch to 'main'..."

$currentBranch = git branch --show-current
if ($currentBranch -ne "main") {
    git branch -M main
    Write-Success "Branch renamed to 'main'"
}

# ============================================
# Push to GitHub
# ============================================
Write-Host ""
Write-Info "Pushing to GitHub..."
Write-Warning "You may be prompted for GitHub credentials"

git push -u origin main

if ($LASTEXITCODE -eq 0) {
    Write-Success "Successfully pushed to GitHub!"
    Write-Host ""
    Write-Host "Setup Complete!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Your repository is now available at:" -ForegroundColor Cyan
    Write-Host "  $GITHUB_REPO" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor Cyan
    Write-Host "  1. Visit your repository on GitHub"
    Write-Host "  2. Update RFID tag UIDs in firmware/include/config.h"
    Write-Host "  3. Build and upload firmware: cd firmware && pio run --target upload"
    Write-Host "  4. Install Python dependencies: cd host && pip install -r requirements.txt"
    Write-Host "  5. Run monitor script: python monitor.py --auto"
    Write-Host ""
} else {
    Write-Error "Failed to push to GitHub"
    Write-Host ""
    Write-Host "Possible issues:" -ForegroundColor Yellow
    Write-Host "  1. Repository doesn't exist on GitHub - create it first"
    Write-Host "  2. Authentication failed - check your credentials"
    Write-Host "  3. Network issues - check your internet connection"
    Write-Host ""
    Write-Host "Manual push command:" -ForegroundColor Cyan
    Write-Host "  git push -u origin main"
    exit 1
}
