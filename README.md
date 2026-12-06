# C Snake Game

A simple Snake game implemented in C.

## Features

- Doubly linked list for snake body management
- Dynamic memory allocation and deallocation
- Random food generation
- Collision detection
- Keyboard controls using WASD
- Console interface using Windows Console API

## Requirements

- Windows
- GCC compiler

## Build

Compile the source code with GCC:

    gcc snake.c -o snake.exe

## Run

    ./snake.exe

## Controls

| Key | Action |
|---|---|
| W | Move up |
| A | Move left |
| S | Move down |
| D | Move right |

## Implementation

The snake is represented by a doubly linked list. Each node stores the coordinates of one segment.

During normal movement, a new head node is inserted and the tail node is removed. When the snake eats food, only a new head node is inserted, allowing the snake to grow.

Dynamic memory is managed using `malloc()` and `free()`.

## Author

RainyLeaf01234
