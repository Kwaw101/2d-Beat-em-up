# 2D Beat 'em Up

A classic 2D arcade beat 'em up game inspired by **Streets of Rage** franchise. Built from the ground up in **C++** using the **SFML**.

---

## Key Features

* **Classic Arcade Combat:** Responsive player movement and melee combat mechanics with real-time HP bars for both the player and enemies.
* **State Machine Architecture:** Clean game flow managed by a dedicated state machine , handling transitions between the Main Menu, Story Intro, Gameplay, and Game Over screens.
* **Dynamic Camera & Level Progression:** Smooth camera tracking following the action across all non-boss levels.
* **Audio & Story Intro:** Narrative introduction sequence paired with background combat music and sound effects (SFX).
* **Modular DLL Design:** Core game mechanics, entities, and state logic are encapsulated inside a dedicated C++ Dynamic-Link Library.

---

## Tech Stack

* **Language:** C++
* **Graphics & Audio Framework:** [SFML](https://www.sfml-dev.org/) (Graphics, Window, Audio, System modules)
* **IDE / Build System:** Microsoft Visual Studio

## Getting Started

### Prerequisites

* **Visual Studio 2019 / 2022** with the *Desktop development with C++* workload installed.
* **SFML** (2.5.x or 2.6.x) downloaded and configured on your machine.

### Building & Running

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/](https://github.com/)<your-username>/2d-Beat-em-up.git
   cd 2d-Beat-em-up
   ```
2. **Open the solution:**
   Open the `.sln` file in Visual Studio.
3. **Configure SFML paths (if needed):**
   Ensure the project properties point to your local SFML `include` and `lib` directories, and that the required SFML `.dll` files (`sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`, `sfml-audio-2.dll`) are present in the output executable folder.
4. **Build and Run:**
   Select `Release` or `Debug` (x64/x86 matching your SFML build) and press **F5** to compile and launch the game.
