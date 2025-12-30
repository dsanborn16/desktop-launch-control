#!/bin/bash
# Desktop Launch Control System - Git Setup Script (Linux/Mac)
# 
# Usage:
#   1. Create a new repository on GitHub (don't initialize with README)
#   2. Update the GITHUB_REPO variable below with your repo URL
#   3. Make script executable: chmod +x setup-git.sh
#   4. Run this script: ./setup-git.sh
#
# Author: Senior IoT Engineer
# Date: December 22, 2025

# ============================================
# Configuration
# ============================================
GITHUB_REPO="https://github.com/YOUR_USERNAME/desktop-launch-control.git"
# Example: "https://github.com/johndoe/desktop-launch-control.git"

# ============================================
# Color Output Functions
# ============================================
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

print_info() {
    echo -e "${CYAN}→ $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}⚠ $1${NC}"
}

print_error() {
    echo -e "${RED}✗ $1${NC}"
}

# ============================================
# Check Git Installation
# ============================================
echo ""
echo "=== Desktop Launch Control - Git Setup ==="
echo ""

print_info "Checking Git installation..."
if command -v git &> /dev/null; then
    GIT_VERSION=$(git --version)
    print_success "Git is installed: $GIT_VERSION"
else
    print_error "Git is not installed!"
    echo "Please install Git: https://git-scm.com/downloads"
    exit 1
fi

# ============================================
# Verify Repository URL
# ============================================
echo ""
print_info "Repository URL: $GITHUB_REPO"

if [ "$GITHUB_REPO" = "https://github.com/YOUR_USERNAME/desktop-launch-control.git" ]; then
    print_warning "Please update the GITHUB_REPO variable in this script!"
    echo ""
    echo "Steps:"
    echo "  1. Create a new repository on GitHub"
    echo "  2. Copy the repository URL (https://github.com/username/repo.git)"
    echo "  3. Edit this script and update GITHUB_REPO variable"
    echo "  4. Run the script again"
    echo ""
    exit 1
fi

# ============================================
# Initialize Git Repository
# ============================================
echo ""
print_info "Initializing Git repository..."

if [ -d ".git" ]; then
    print_warning "Git repository already exists!"
    read -p "Do you want to continue? (y/n): " response
    if [ "$response" != "y" ]; then
        print_info "Setup cancelled."
        exit 0
    fi
else
    git init
    if [ $? -eq 0 ]; then
        print_success "Git repository initialized"
    else
        print_error "Failed to initialize Git repository"
        exit 1
    fi
fi

# ============================================
# Configure Git User (if not set)
# ============================================
echo ""
print_info "Checking Git configuration..."

GIT_USER=$(git config user.name)
GIT_EMAIL=$(git config user.email)

if [ -z "$GIT_USER" ]; then
    print_warning "Git user name not set"
    read -p "Enter your name for Git commits: " user_name
    git config user.name "$user_name"
    print_success "Git user name set to: $user_name"
fi

if [ -z "$GIT_EMAIL" ]; then
    print_warning "Git email not set"
    read -p "Enter your email for Git commits: " user_email
    git config user.email "$user_email"
    print_success "Git email set to: $user_email"
fi

# ============================================
# Add Files to Git
# ============================================
echo ""
print_info "Adding files to Git..."

git add .
if [ $? -eq 0 ]; then
    print_success "Files added to staging area"
else
    print_error "Failed to add files"
    exit 1
fi

# ============================================
# Check Git Status
# ============================================
echo ""
print_info "Git status:"
git status --short

# ============================================
# Create Initial Commit
# ============================================
echo ""
print_info "Creating initial commit..."

git commit -m "Initial commit: Desktop Launch Control System

Features:
- ESP32 firmware with RFID authentication
- Dual OLED display support
- SK9822 LED strip control
- Python PC monitoring script
- Complete documentation and wiring guide"

if [ $? -eq 0 ]; then
    print_success "Initial commit created"
else
    print_warning "Commit may have failed (or no changes to commit)"
fi

# ============================================
# Add Remote Repository
# ============================================
echo ""
print_info "Adding remote repository..."

REMOTE_EXISTS=$(git remote get-url origin 2>/dev/null)
if [ -n "$REMOTE_EXISTS" ]; then
    print_warning "Remote 'origin' already exists: $REMOTE_EXISTS"
    read -p "Do you want to update it to $GITHUB_REPO? (y/n): " response
    if [ "$response" = "y" ]; then
        git remote set-url origin "$GITHUB_REPO"
        print_success "Remote URL updated"
    fi
else
    git remote add origin "$GITHUB_REPO"
    if [ $? -eq 0 ]; then
        print_success "Remote repository added"
    else
        print_error "Failed to add remote repository"
        exit 1
    fi
fi

# ============================================
# Set Default Branch to 'main'
# ============================================
echo ""
print_info "Setting default branch to 'main'..."

CURRENT_BRANCH=$(git branch --show-current)
if [ "$CURRENT_BRANCH" != "main" ]; then
    git branch -M main
    print_success "Branch renamed to 'main'"
fi

# ============================================
# Push to GitHub
# ============================================
echo ""
print_info "Pushing to GitHub..."
print_warning "You may be prompted for GitHub credentials"

git push -u origin main

if [ $? -eq 0 ]; then
    print_success "Successfully pushed to GitHub!"
    echo ""
    echo -e "${GREEN}🎉 Setup Complete!${NC}"
    echo ""
    echo -e "${CYAN}Your repository is now available at:${NC}"
    echo -e "${YELLOW}  $GITHUB_REPO${NC}"
    echo ""
    echo -e "${CYAN}Next steps:${NC}"
    echo "  1. Visit your repository on GitHub"
    echo "  2. Update RFID tag UIDs in firmware/include/config.h"
    echo "  3. Build and upload firmware: cd firmware && pio run --target upload"
    echo "  4. Install Python dependencies: cd host && pip install -r requirements.txt"
    echo "  5. Run monitor script: python monitor.py --auto"
    echo ""
else
    print_error "Failed to push to GitHub"
    echo ""
    echo -e "${YELLOW}Possible issues:${NC}"
    echo "  1. Repository doesn't exist on GitHub - create it first"
    echo "  2. Authentication failed - check your credentials"
    echo "  3. Network issues - check your internet connection"
    echo ""
    echo -e "${CYAN}Manual push command:${NC}"
    echo "  git push -u origin main"
    exit 1
fi
