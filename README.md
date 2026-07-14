# Olympic Sports 3D OpenGL Game

A 3D interactive Olympic sports game developed using **C++ and OpenGL**.  
The project demonstrates 3D modeling, camera systems, object animations, collision detection, and player interaction inside a fully modeled sports environment.

## Game Overview

The game is set in an Olympic sports arena where the player controls a 3D character and must reach the goal object before the timer runs out.

The scene includes:
- A fully modeled 3D sports environment
- A playable human character
- Olympic-themed objects
- Animated objects
- Dynamic camera views
- Collision detection
- Win/Lose game states

The project was implemented as part of the **Computer Graphics course**.

---

## Features

### 3D Environment
- Complete Olympic sports arena
- Ground and boundary walls
- Realistic 3D objects created using OpenGL primitives
- Colored and textured-like models

### Player Character
- Custom modeled human character
- Head, body, arms, and legs
- Player movement in multiple directions
- Character rotation based on movement direction

### Camera System
Multiple camera views:
- Front View
- Side View
- Top View

Additional camera movement:
- Move along X, Y, and Z axes
- Rotate camera freely through the scene

### Gameplay
- Player must collect the goal object before time expires
- Collision detection between player, walls, and goal
- Goal disappears after collection
- Game Win and Game Lose screens

### Animations
Implemented animations including:
- Translation
- Rotation
- Scaling
- Color changing

Animated objects include:
- Olympic rings
- Speaker
- Clock
- Bench
- Trophy
- Other environment objects

### Timer System
- Countdown timer during gameplay
- Win condition when the goal is collected
- Lose condition when time reaches zero

---

## Technologies Used

- **C++**
- **OpenGL**
- **GLUT**
- **GLU**
- 3D Modeling using OpenGL primitives

---

## Controls

| Key | Action |
|-----|--------|
| W / A / S / D | Move Player |
| Arrow Keys | Camera Movement |
| 1 | Front View |
| 2 | Side View |
| 3 | Top View |
| Mouse / Keyboard | Camera Rotation |
| Animation Keys | Start/Stop Object Animations |

---

## Implementation Details

The project uses OpenGL primitives to construct 3D models:

- Cubes
- Spheres
- Cylinders
- Cones
- Torus objects

The scene contains:
- Player model
- Olympic rings
- Tennis equipment
- Trophy
- Scoreboard
- Sports environment objects
- Audience models

---

## Screenshots

### Camera mode
![Camera mode](screenshots/camera.png)

### Player mode
![Player mode](screenshots/player.png)
