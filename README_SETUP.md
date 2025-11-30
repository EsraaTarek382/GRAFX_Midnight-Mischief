# Midnight Mischief - Project Setup

## Directory Structure

- `src/`: Contains all source code (.cpp) files.
- `include/`: Contains all header (.h) files.
- `assets/`: Contains models and textures.
  - `assets/models/`: 3D models.
  - `assets/textures/`: Textures.

## Visual Studio Project

The Visual Studio project files (`OpenGLMeshLoader.vcxproj` and `OpenGLMeshLoader.vcxproj.filters`) have been automatically updated to reflect the new directory structure.

1.  **Open the Solution** in Visual Studio.
2.  If the project was already open, you may be prompted to reload it. Click **Reload**.
3.  Build and Run the project.

## Classes Overview

- **Game**: The main engine class. Handles initialization, rendering loop, and input.
- **Player**: Manages the player's position, rotation, and model.
- **Camera**: Handles First-Person and Third-Person camera modes.
- **Level**: Base class for game levels.
- **Level1 / Level2**: Specific level implementations (Living Room, Kid's Bedroom).

## Controls

- **W/A/S/D**: Move Player
- **1**: First Person View
- **3**: Third Person View
