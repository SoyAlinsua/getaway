# Getaway

A small ASCII chase game for the Windows console, written in C++.
Find the money and reach the safehouse before the police catch you.

```
####################
#@.................#
#.#####....#####...#
#.#...#....#.......#
#.#...######...###.#
#................P.#
####################
```

## Controls

- **W A S D**: move
- **Q**: quit

`@` is you, `P` is the police. If the police reach you, you're **BUSTED**.

## Status

Early development. Currently: map, movement, walls, and a police car (`P`) that chases you, with some random moves so it isn't too predictable.

## Code structure

- `Getaway.cpp`: the game loop (draw, input, move, catch check)
- `Level.h/.cpp`: the map, wall checks and drawing
- `Player.h/.cpp`: position and movement
- `Police.h/.cpp`: the police car, its chase logic and random moves

## Running

Download `Getaway.exe` from the [Releases](../../releases) page and double-click it. Windows only.

Windows may show a SmartScreen warning because the game isn't signed.
Click **More info → Run anyway** to start it.

## Building

Open `Getaway.sln` in Visual Studio 2026 and build the **Release** configuration.
Windows only (uses `conio.h` and `windows.h`).