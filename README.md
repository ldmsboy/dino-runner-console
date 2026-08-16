<div align="center">

<!-- Project Cover / Showcase -->
<img src="./cover.png" alt="Dino Runner Console Cover" width="100%">

# 🦖 Dino Runner Console - Multi-Theme Pro Edition

**A high-performance, hardware-rendered Chrome Dino recreation built in C++17 and PowerShell with adaptive display refresh rate (up to 360 FPS), analog jump physics, and 5 trending Pure ASCII themes.**

[![Language](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](#)
[![Platform](https://img.shields.io/badge/Platform-Windows%20Console-0078D6?style=for-the-badge&logo=windows&logoColor=white)](#)
[![PowerShell](https://img.shields.io/badge/1--Click%20Play-PowerShell%20iex-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](#)
[![FPS](https://img.shields.io/badge/Frame%20Rate-Up%20to%20360%20FPS-brightgreen?style=for-the-badge)](#)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)

<br>

<a href="https://www.linkedin.com/in/ldmsboy"><img src="https://img.shields.io/badge/LinkedIn-0077B5?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn"></a>
<a href="https://peerlist.io/ldmsboy"><img src="https://img.shields.io/badge/Peerlist-00CA51?style=for-the-badge&logo=peerlist&logoColor=white" alt="Peerlist"></a>
<a href="https://x.com/LuisDaniel38815"><img src="https://img.shields.io/badge/X-000000?style=for-the-badge&logo=x&logoColor=white" alt="X"></a>
<a href="https://www.instagram.com/ldmsboy/"><img src="https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white" alt="Instagram"></a>
<a href="https://www.facebook.com/ldmsboy/"><img src="https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook"></a>

<br><br>

[🇬🇧 English Documentation](#-about-the-project) | [🇪🇸 Documentación en Español (README.es.md)](./README.es.md)

---
</div>

## 📖 Table of Contents
1. [🚀 About the Project](#-about-the-project)
2. [⚡ 1-Click Instant Play (No Setup Required)](#-1-click-instant-play-no-setup-required)
3. [📹 Gameplay Demonstration](#-gameplay-demonstration)
4. [🎨 5 Trending Themes (100% Pure ASCII)](#-5-trending-themes-100-pure-ascii)
5. [🌟 Key Engineering Features](#-key-engineering-features)
6. [🕹️ Controls & Keybindings](#️-controls--keybindings)
7. [🏗️ Engine Architecture](#️-engine-architecture)
8. [🛠️ Building & Compiling Locally](#️-building--compiling-locally)
9. [📁 Project Structure](#-project-structure)
10. [👨‍💻 Author & License](#-author--license)

---

## 🚀 About the Project

**Dino Runner Console** is a modern, standalone recreation of the famous Google Chrome offline T-Rex game, built from scratch for the Windows Console (PowerShell / Command Prompt / Windows Terminal).

Unlike standard terminal games that suffer from flickering, text tearing, and input lag caused by basic `system("cls")` or standard output streaming, this engine implements a **direct Win32 hardware rendering pipeline (`WriteConsoleOutputA`)**. The entire screen matrix is blitted in a single atomic memory pass, delivering silky-smooth frame rates between **60 FPS and 360 FPS** with decoupled **Delta-Time physics**.

```text
       ___                                      
      / _ )                                (___)
    _/ /_                 |||              (___  _)
   /_// \                 |||
========================================================================
```

---

## ⚡ 1-Click Instant Play (No Setup Required)

You do **not** need to install C++ compilers or clone the repository to test the game. 

Open **PowerShell** and paste the following one-line command:

```powershell
irm https://raw.githubusercontent.com/ldmsboy/dino-runner-console/main/play.ps1 | iex
```

> **How it works:** PowerShell downloads the lightweight standalone script into memory, compiles the C# hardware-render interop layer on the fly via `Add-Type`, and starts the game immediately in your terminal window.

---

## 📹 Gameplay Demonstration

<div align="center">
  <img src="./demo.gif" alt="Dino Runner Gameplay Demo" width="90%">
</div>

---

## 🎨 5 Trending Themes (100% Pure ASCII)

Switch themes seamlessly in real-time by pressing <kbd>T</kbd> to open the in-game theme menu or press numbers <kbd>1</kbd> through <kbd>5</kbd>:

| Nº | Key | Theme | Playable Character | Themed Obstacles | Color Palette |
|:---:|:---:|---|---|---|---|
| **1** | <kbd>1</kbd> | **Classic Dino** 🦖 | Stylized Classic T-Rex | Small, Double & Giant Cacti, Pterodactyls | Neon Green & Yellow |
| **2** | <kbd>2</kbd> | **The Simpsons** 🍩 | **Bart Simpson** Runner | **Duff** Cans, **Donuts**, **Skinner** & Radioactive Clouds | Springfield Yellow & Magenta |
| **3** | <kbd>3</kbd> | **Super Mario 8-Bit** 🍄 | **Mario** with `[#M#]` Cap & Overalls | Goombas, Koopas, Piranha Plants & Bullet Bills | Mario Red & Coin Yellow |
| **4** | <kbd>4</kbd> | **Cyberpunk 2077** 🤖 | **Netrunner V** with `[o_O]` Visor | Firewalls `|FIRE|`, Laser Nodes `[WARN]` & Drones | Neon Cyan & Yellow |
| **5** | <kbd>5</kbd> | **Matrix Hacker** 💻 | **Root Agent** `{0101}` | Software `<BUG>`, `[404]` Errors & System Daemons | Matrix Terminal Green |

### 🔍 Compact Pure ASCII Character Preview:
```text
  [ Classic Dino ]       [ Bart Simpson ]       [ Super Mario ]
       ___                   |\/|\/|                _[#M#]_ 
      / _ )                  | (o)(o)               [(o)(o)]
    _/ /_                    (C  _>                (C  [=]  
   /_// \                     /   \                 /HH HH\ 
```

---

## 🌟 Key Engineering Features

- ⚡ **Zero-Flicker Win32 API Hardware Rendering**: Direct buffer blitting into the console front-buffer with `WriteConsoleOutputA` using a `CHAR_INFO` memory block.
- 📺 **Automatic Monitor Hz Detection**: Queries native display refresh rates (**60Hz, 75Hz, 120Hz, 144Hz, 165Hz, 240Hz, 360Hz**) through `EnumDisplaySettingsA`.
- 🦘 **Analog Hold-to-Jump Physics**:
  - **Quick Tap**: Short hop to leap over small single obstacles.
  - **Hold Key Down**: Sustained upward acceleration to clear tall cacti or flying pterodactyls.
  - **Fast Fall**: Instant downward drop when ducking with <kbd>S</kbd> or <kbd>▼</kbd>.
- 🏎️ **Delta-Time Decoupled Engine**: Movement speed and jump gravity remain perfectly consistent across 30 FPS, 60 FPS, and 240+ FPS via `std::chrono::high_resolution_clock`.
- 🔊 **Asynchronous Multi-Threaded Audio**: Retro sound effects are dispatched on non-blocking background threads (`std::thread` / `ThreadPool`) ensuring zero frame drops during jump and score chimes.
- 💾 **Persistent High Score Storage**: Highest scores are automatically saved locally in `highscore.txt`.

---

## 🕹️ Controls & Keybindings

| Key | Action |
|---|---|
| <kbd>SPACE</kbd> / <kbd>W</kbd> / <kbd>▲</kbd> | **Jump** (Tap = low jump / Hold = high jump) |
| <kbd>S</kbd> / <kbd>▼</kbd> | **Duck / Fast Fall** |
| <kbd>T</kbd> | **Open Theme Selector / Cycle Theme** |
| <kbd>1</kbd> - <kbd>5</kbd> | **Direct Theme Selection** (Dino, Simpsons, Mario, Cyberpunk, Matrix) |
| <kbd>F</kbd> or <kbd>+</kbd> / <kbd>-</kbd> | **Cycle Target FPS** (30, 60, 75, 120, 144, 240, 360 FPS) |
| <kbd>M</kbd> | **Toggle Sound (ON / MUTE)** |
| <kbd>P</kbd> | **Pause / Resume Game** |
| <kbd>R</kbd> | **Restart Game** after Game Over |
| <kbd>Q</kbd> / <kbd>ESC</kbd> | **Quit Game** |

---

## 🏗️ Engine Architecture

```mermaid
graph TD
    A[Delta-Time Game Loop] --> B[Asynchronous Input: GetKeyState]
    A --> C[Analog Jump Physics & Variable Gravity]
    A --> D[Dynamic Obstacle Spawner & Textures]
    A --> E[Pixel-Perfect Character Collision Matrix]
    A --> F[CHAR_INFO Double Buffer]
    F --> G[Win32 WriteConsoleOutputA Hardware Render]
    B -->|Key M: Toggle Sound| H[Asynchronous Background Audio Thread]
    B -->|Key T / 1-5: Change Theme| I[Pure ASCII Theme Engine]
```

---

## 🛠️ Building & Compiling Locally

### Prerequisites
- Windows 10/11
- GCC / MinGW with C++17 support (e.g. `g++`)

### Compilation Command:
```powershell
g++ -std=c++17 -O2 main.cpp -o dinosaurio.exe -lgdi32
.\dinosaurio.exe
```

### Automated Batch Runner:
Double click on `run.bat` or run:
```cmd
run.bat
```

---

## 📁 Project Structure

```text
dino-runner-console/
├── .gitignore          # Exclusion rules for local binaries & cache
├── LICENSE             # Open Source MIT License
├── README.md           # Primary English Documentation
├── README.es.md        # Spanish Documentation (Documentación en Español)
├── cover.png           # Retro pixel-art project banner
├── demo.gif            # Gameplay demo animation
├── main.cpp            # C++17 Game Engine (Render pipeline, Physics, Audio)
├── play.ps1            # Standalone portable PowerShell 1-line script
└── run.bat             # Automated Windows compilation & launcher
```

---

## 👨‍💻 Author & License

Developed by **Luis Daniel** ([@ldmsboy](https://github.com/ldmsboy)).

Distributed under the **MIT License**. See [LICENSE](LICENSE) for more details.
