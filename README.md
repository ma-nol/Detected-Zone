# Plane Defense Game

A simple arcade-style game where you defend a circular zone by shooting down incoming planes before they escape.

## Overview

This is a C-based game built with the **TIGR (TIny GRaphics Library)** that combines action and strategy. Your goal is to intercept planes flying across the screen using aim-and-shoot mechanics. The game features progressive difficulty levels, lives system, and a score-based progression system.

## Game Features

- **Circular Defense Zone**: A designated safe zone in the center of the screen that you must protect
- **Progressive Difficulty**: Game gets harder as you advance through levels
- **Score System**: Earn points by shooting down planes; advance to the next level after reaching score milestones
- **Lives System**: Start with 5 lives; lose one each time a plane escapes the zone
- **Dynamic Enemy Speed**: Planes spawn with increasing speed as you progress
- **Mouse-Aiming System**: Aim and shoot using your mouse cursor
- **Bullet Management**: Limited bullet capacity per round with heat management

## Game Mechanics

- **Score Threshold**: Every 5 planes shot advances you to the next level
- **Speed Scaling**: Enemy speed increases with each level
- **Bonus Lives**: Gain an extra life when advancing to a new level
- **Zone Detection**: Planes turn red when they enter your defense zone

## Requirements

- **Windows OS**
- **GCC Compiler** (MinGW or similar)
- **OpenGL** drivers
- **GDI32** library

## Building & Running

### Option 1: Using the Build Script
Simply run the batch file:
```cmd
build.bat
```

### Option 2: Using VS Code
Use the build task in VS Code:
- Press `Ctrl+Shift+B` to run the build task
- Or run: `gcc main.c tigr.c -o program.exe -lopengl32 -lgdi32`

Then run the compiled executable:
```cmd
program.exe
```

## Controls

- **Mouse Movement**: Aim your shots
- **Mouse Click**: Fire bullets at incoming planes
- **Window Close**: Exit the game

## Project Structure

```
├── main.c          # Game logic and main loop
├── tigr.c          # TIGR graphics library implementation
├── tigr.h          # TIGR graphics library header
├── build.bat       # Build script
└── README.md       # This file
```

## Technical Details

- **Language**: C
- **Graphics Library**: TIGR (TIny GRaphics Library v3.2)
- **Graphics API**: OpenGL 32 with GDI32
- **Screen Resolution**: 900x700 pixels
- **Maximum Planes**: 3 active planes at once
- **Maximum Bullets**: 10 active bullets at once

## Game Rules

1. Planes spawn from the left side and move right
2. If a plane reaches the right edge without being shot, you lose a life
3. Shoot planes while they're in or approaching your circular defense zone
4. Reach a score of 5 to advance to the next level
5. Game ends when lives reach 0

## Future Enhancement Ideas

- Sound effects and background music
- Power-ups (rapid fire, bigger bullets, shield)
- Different enemy types
- High score leaderboard
- Pause menu
- Different difficulty modes

## License

This project uses the TIGR library, which is released into the public domain (CC0).

---

**Developed with**: C, TIGR Graphics Library, GCC
