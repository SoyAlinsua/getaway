# Getaway

A small ASCII chase game for the Windows console, written in C++.
Find the money and reach the safehouse before the police catch you.

```
####################
#@.................#
#.#####....#####...#
#.#...#....#.......#
####################
```

## Controls

- **W A S D**: move
- **Q**: quit

## Status

Early development. Currently: map, movement, walls and a wandering police car (P).

## Code structure

- `Getaway.cpp`: the game loop (draw, input, move)
- `Level.h/.cpp`: the map, wall checks and drawing
- `Player.h/.cpp`: position and movement

## Running

Download `Getaway.exe` from the [Releases](../../releases) page and double-click it. Windows only.

Windows may show a SmartScreen warning because the game isn't signed.
Click **More info → Run anyway** to start it.

## Building

Open `Getaway.sln` in Visual Studio 2026 and build the **Release** configuration.
Windows only (uses `conio.h` and `windows.h`).