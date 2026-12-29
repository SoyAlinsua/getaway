# Getaway

![License](https://img.shields.io/github/license/SoyAlinsua/getaway) ![Release](https://img.shields.io/github/v/release/SoyAlinsua/getaway)

A small ASCII chase game for the Windows console, written in C++.
Find the money and reach the safehouse before the police catch you.

![Getaway Gameplay](docs/getaway.gif)

## Controls

- **W A S D**: move
- **Q**: quit
- **Y / N**: play again or exit (after a round ends)

`@` is you, `P` is the police, `$` is money and `H` is the safehouse. Collect all the money, then reach the safehouse. If the police reach you, you're **BUSTED**.

## Status

Early development. Currently: map, movement, walls, a police car (`P`) that chases you, with some random moves so it isn't too predictable, money (`$`) placed randomly each round, and a safehouse (`H`). Collect all the money, then reach the safehouse to escape; get caught and you're **BUSTED**. Press `Q` to give up. After any ending, you can play again.

**Next up:** real-time police, and smarter police that find their way around walls.

## Code structure

- `Getaway.cpp`: the game loop and the play-again loop (draw, input, move, money pickup, escape and catch checks, endings)
- `Level.h/.cpp`: the map, tile checks (walls, safehouse, money), random money placement, and drawing
- `Player.h/.cpp`: position and movement
- `Police.h/.cpp`: the police car, its chase logic and random moves
- `GameState.h`: `EGameState` (Playing, Caught, Escaped, Quit)

## Running

Download `Getaway.exe` from the [Releases](../../releases) page and double-click it. Windows only.

Windows may show a SmartScreen warning because the game isn't signed.
Click **More info → Run anyway** to start it.

## Building

Open `Getaway.slnx` in Visual Studio 2026 and build the **Release** configuration.
Windows only (uses `conio.h` and `windows.h`).

## License

Getaway is released under the [MIT License](LICENSE.txt).