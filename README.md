# Get Hutch Home — 2D Platformer (C++ / SFML)

A 5-level 2D puzzle-platformer built in **C++** and **SFML**, where you guide Hutch the dog to collect his bone and reach his kennel while navigating spikes, switches, pressure plates, and push-blocks.

## Features
- **Velocity-Based Movement & Bounce Physics:** Acceleration-based ground movement, double jump, and a consecutive-jump bounce mechanic for reaching higher platforms.
- **Interactive Level Elements:** One-way platforms, push-blocks, switches, barriers, pressure plates, spikes, and health pickups loaded from text-based level files (`Levels/`).
- **Graceful Asset Fallback:** Renders fallback shapes/colours if sprites or audio files are missing.
- **In-Game Debug Window (`F1` / `~`):** Live tuning of move speed, gravity, jump strength, ground acceleration, max bounce, invincibility, and level skipping.

## Controls
| Input | Action |
| :--- | :--- |
| `A` / `D` or `Left` / `Right` | Move |
| `W` / `Space` / `Up` | Jump / Double Jump |
| `S` / `Down` | Drop through one-way platforms |
| `R` | Restart current level (-1 HP) |
| `H` | Toggle help popup |
| `F1` / `~` | Toggle debug window |
| `Esc` | Main menu |

## Building & Running
Open `SFMLSetup.sln` in **Visual Studio** (C++ / MSVC) and build & run.
