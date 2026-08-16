<div align="center">

<!-- Project Cover / Showcase -->
<img src="./cover.png" alt="Dino Runner Console Cover" width="100%">

# 🦖 Dino Runner Console - Multi-Theme Pro Edition

**Un motor de juego recreación de Chrome Dino de alto rendimiento para la consola de Windows en C++17 y PowerShell con detección adaptativa de Hz (hasta 360 FPS), salto analógico por presión y 5 temas de tendencia en 100% Pure ASCII.**

[![Language](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](#)
[![Platform](https://img.shields.io/badge/Plataforma-Windows%20Console-0078D6?style=for-the-badge&logo=windows&logoColor=white)](#)
[![PowerShell](https://img.shields.io/badge/1--Click%20Play-PowerShell%20iex-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](#)
[![FPS](https://img.shields.io/badge/Tasa%20de%20Refresco-Hasta%20360%20FPS-brightgreen?style=for-the-badge)](#)
[![License](https://img.shields.io/badge/Licencia-MIT-yellow.svg?style=for-the-badge)](LICENSE)

<br>

<a href="https://www.linkedin.com/in/ldmsboy"><img src="https://img.shields.io/badge/LinkedIn-0077B5?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn"></a>
<a href="https://peerlist.io/ldmsboy"><img src="https://img.shields.io/badge/Peerlist-00CA51?style=for-the-badge&logo=peerlist&logoColor=white" alt="Peerlist"></a>
<a href="https://x.com/LuisDaniel38815"><img src="https://img.shields.io/badge/X-000000?style=for-the-badge&logo=x&logoColor=white" alt="X"></a>
<a href="https://www.instagram.com/ldmsboy/"><img src="https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white" alt="Instagram"></a>
<a href="https://www.facebook.com/ldmsboy/"><img src="https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook"></a>

<br><br>

[🇪🇸 Documentación en Español](#-sobre-el-proyecto) | [🇬🇧 English Documentation (README.md)](./README.md)

---
</div>

## 📖 Tabla de Contenidos
1. [🚀 Sobre el Proyecto](#-sobre-el-proyecto)
2. [⚡ Jugar al Instante (Sin Instalar Nada)](#-jugar-al-instante-sin-instalar-nada)
3. [📹 Demostración en Video / GIF](#-demostración-en-video--gif)
4. [🎨 Los 5 Temas de Tendencia (100% Pure ASCII)](#-los-5-temas-de-tendencia-100-pure-ascii)
5. [🌟 Características Técnicas Destacadas](#-características-técnicas-destacadas)
6. [🕹️ Controles y Atajos](#️-controles-y-atajos)
7. [🏗️ Arquitectura del Motor](#️-arquitectura-del-motor)
8. [🛠️ Compilación y Ejecución Local](#️-compilación-y-ejecución-local)
9. [📁 Estructura del Proyecto](#-estructura-del-proyecto)
10. [👨‍💻 Autor y Licencia](#-autor-y-licencia)

---

## 🚀 Sobre el Proyecto

**Dino Runner Console** es una reinvención completa y profesional del clásico juego del dinosaurio de Google Chrome, desarrollada desde cero para la consola de Windows (PowerShell / Símbolo del Sistema / Windows Terminal).

A diferencia de los juegos de consola tradicionales que parpadean constantemente o sufren de tirones debido a llamadas lentas como `system("cls")`, este motor implementa un **pipeline de renderizado atómico por hardware mediante la API de Win32 (`WriteConsoleOutputA`)**. Toda la matriz de la pantalla se vuelca en un único ciclo de memoria, permitiendo tasas de refresco fluidas de **60 a 360 FPS** con físicas desacopladas por **Delta-Time**.

```text
       ___                                      
      / _ )                                (___)
    _/ /_                 |||              (___  _)
   /_// \                 |||
========================================================================
```

---

## ⚡ Jugar al Instante (Sin Instalar Nada)

**No necesitas instalar compiladores de C++ ni clonar el repositorio para jugarlo.**

Abre **PowerShell** y pega el siguiente comando de 1 sola línea:

```powershell
irm https://raw.githubusercontent.com/ldmsboy/dino-runner-console/main/play.ps1 | iex
```

> **¿Cómo funciona?** PowerShell descarga el script independiente en memoria, compila la capa de renderizado por hardware en C# al vuelo con `Add-Type`, y ejecuta el juego directamente en tu terminal.

---

## 📹 Demostración en Video / GIF

<div align="center">
  <img src="./demo.gif" alt="Dino Runner Gameplay Demo" width="90%">
</div>

---

## 🎨 Los 5 Temas de Tendencia (100% Pure ASCII)

Cambia de tema en tiempo real dentro del juego presionando la tecla <kbd>T</kbd> para abrir el selector visual, o mediante los números directos del <kbd>1</kbd> al <kbd>5</kbd>:

| Nº | Tecla | Tema | Personaje Jugable | Obstáculos Temáticos | Paleta de Colores |
|:---:|:---:|---|---|---|---|
| **1** | <kbd>1</kbd> | **Classic Dino** 🦖 | T-Rex clásico estilizado | Cactus pequeños, dobles, gigantes y Pterodáctilos | Verde Neón & Amarillo |
| **2** | <kbd>2</kbd> | **The Simpsons** 🍩 | **Bart Simpson** corriendo | Latas de **Duff**, **Donas**, **Skinner** y nubes radiactivas | Amarillo Springfield & Magenta |
| **3** | <kbd>3</kbd> | **Super Mario 8-Bit** 🍄 | **Mario** con gorra `[#M#]` y overol | Goombas, Koopas, Plantas Piraña y Balas Bill | Rojo Mario & Amarillo Moneda |
| **4** | <kbd>4</kbd> | **Cyberpunk 2077** 🤖 | **Netrunner V** con visor `[o_O]` | Firewalls `|FIRE|`, nodos láser `[WARN]` y drones | Cyan Neón & Amarillo |
| **5** | <kbd>5</kbd> | **Matrix Hacker** 💻 | **Agente Root** `{0101}` | Bugs de código `<BUG>`, Errores `[404]` y Daemons | Verde Terminal Matrix |

### 🔍 Vista Previa de Modelos Pure ASCII Compactos:
```text
  [ Classic Dino ]       [ Bart Simpson ]       [ Super Mario ]
       ___                   |\/|\/|                _[#M#]_ 
      / _ )                  | (o)(o)               [(o)(o)]
    _/ /_                    (C  _>                (C  [=]  
   /_// \                     /   \                 /HH HH\ 
```

---

## 🌟 Características Técnicas Destacadas

- ⚡ **Zero-Flicker Win32 API Hardware Rendering**: Volcado directo de la matriz de caracteres en memoria (`CHAR_INFO`) mediante `WriteConsoleOutputA`.
- 📺 **Detección Automática de Hz**: Detección nativa del refresco del monitor (**60Hz, 75Hz, 120Hz, 144Hz, 165Hz, 240Hz, 360Hz**) mediante `EnumDisplaySettingsA`.
- 🦘 **Física de Salto Analógica (Presión Continua)**:
  - **Pulsación corta**: Salto bajo para esquivar obstáculos pequeños.
  - **Mantener presionado**: Suspensión y elevación sostenida para librar obstáculos dobles o aéreos.
  - **Caída rápida**: Activación inmediata al pulsar agacharse con <kbd>S</kbd> o <kbd>▼</kbd>.
- 🏎️ **Aceleración Delta-Time Progresiva**: Velocidad calculada de forma continua con `std::chrono::high_resolution_clock`.
- 🔊 **Audio Retro Asíncrono**: Efectos de sonido multihilo (`std::thread` / `ThreadPool`) sin interrupción de la tasa de cuadros. Opción de mute con <kbd>M</kbd>.
- 💾 **Persistencia de High Score**: Récord guardado automáticamente en `highscore.txt`.

---

## 🕹️ Controles y Atajos

| Tecla | Acción |
|---|---|
| <kbd>ESPACIO</kbd> / <kbd>W</kbd> / <kbd>▲</kbd> | **Saltar** (Toque corto = Salto bajo / Mantener presionado = Salto alto) |
| <kbd>S</kbd> / <kbd>▼</kbd> | **Agacharse / Caída Rápida** |
| <kbd>T</kbd> | **Abrir selector de temas / Alternar tema** |
| <kbd>1</kbd> a <kbd>5</kbd> | **Seleccionar tema directo** (Dino, Simpsons, Mario, Cyberpunk, Matrix) |
| <kbd>F</kbd> o <kbd>+</kbd> / <kbd>-</kbd> | **Cambiar FPS Objetivo** (30, 60, 75, 120, 144, 240, 360 FPS) |
| <kbd>M</kbd> | **Alternar Audio (ON / MUTE)** |
| <kbd>P</kbd> | **Pausar / Reanudar** |
| <kbd>R</kbd> | **Reiniciar Partida tras Game Over** |
| <kbd>Q</kbd> / <kbd>ESC</kbd> | **Salir del juego** |

---

## 🏗️ Arquitectura del Motor

```mermaid
graph TD
    A[Bucle Principal Delta-Time] --> B[Input Asíncrono GetKeyState]
    A --> C[Física de Salto Proporcional & Gravedad]
    A --> D[Generador de Obstáculos Dinámico]
    A --> E[Detección de Colisiones Pixel-Perfect]
    A --> F[Matriz de Buffer CHAR_INFO]
    F --> G[Win32 WriteConsoleOutputA Hardware Render]
    B -->|Tecla M: Alternar Audio| H[Subproceso de Audio Asíncrono]
    B -->|Tecla T / 1-5: Cambiar Tema| I[Motor de Temas Pure ASCII]
```

---

## 🛠️ Compilación y Ejecución Local

### Prerrequisitos
- Windows 10/11
- GCC / MinGW con soporte para C++17 (ej. `g++`)

### Comando de Compilación:
```powershell
g++ -std=c++17 -O2 main.cpp -o dinosaurio.exe -lgdi32
.\dinosaurio.exe
```

### Con el Lanzador por Lotes:
Haz doble clic en:
```cmd
run.bat
```

---

## 📁 Estructura del Proyecto

```text
dino-runner-console/
├── .gitignore          # Exclusión de binarios y temporales
├── LICENSE             # Licencia de código abierto MIT
├── README.md           # Documentación principal en inglés
├── README.es.md        # Documentación completa en español
├── cover.png           # Portada gráfica retro del proyecto
├── demo.gif            # Demostración animada del juego
├── main.cpp            # Código fuente C++17 (Motor completo de render y físicas)
├── play.ps1            # Script portable para PowerShell / ejecución en 1 línea
└── run.bat             # Script de compilación y ejecución automática
```

---

## 👨‍💻 Autor y Licencia

Desarrollado por **Luis Daniel** ([@ldmsboy](https://github.com/ldmsboy)).  

Distribuido bajo la Licencia **MIT**. Consulta el archivo [LICENSE](LICENSE) para más detalles.
