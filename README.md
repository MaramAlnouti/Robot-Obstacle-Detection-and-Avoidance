# Robot-Obstacle-Detection-and-Avoidance
# Robot Obstacle Detection and Avoidance

## Project Overview
This project is a 2D graphical simulation developed for a Computer Graphics course using C++ and the WinBGIm graphics library.

The robot moves automatically through a virtual environment containing obstacles. When an obstacle is detected, the robot stops and its eyes change from green to red. The user can then choose to jump over the obstacle or dodge it using keyboard controls.

After avoiding the obstacle, the robot continues moving automatically.

## Features
- Automatic robot movement.
- Obstacle detection using coordinates.
- Eye color changes from green to red when an obstacle is detected.
- User-controlled jumping and dodging.
- 10 obstacles, including wooden boxes and rocks.
- Obstacle counter to track progress.
- Smooth animation using double buffering.

## Keyboard Controls
- **J:** Jump over an obstacle.
- **D:** Dodge an obstacle.
- **Q:** Quit the program.

Both uppercase and lowercase letters are supported.

## Tools and Technologies
- **Programming Language:** C++
- **IDE:** Code::Blocks
- **Graphics Library:** WinBGIm (graphics.h)
- **Operating System:** Windows

## How to Run
1. Install Code::Blocks with the MinGW compiler.
2. Set up the WinBGIm graphics library.
3. Open the project in Code::Blocks.
4. Configure the required linker settings.
5. Build and run the program using F9.

## Project Files
- `main.cpp`: Complete C++ source code.
- `.cbp`: Code::Blocks project file.

## Project Status
The project has been implemented and tested. The robot successfully detects and avoids all 10 obstacles using jumping and dodging.
