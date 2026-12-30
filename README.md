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

Early development. Currently: map, movement, walls, money (`$`) placed randomly each round, a safehouse (`H`), and a police car (`P`) that chases you on its own, even when you stand still. The police get faster with each coin you collect and make some random moves so they aren't too predictable. Collect all the money, then reach the safehouse to escape; get caught and you're **BUSTED**. Press `Q` to give up. After any ending, you can play again.

**Next up:** smarter police that find their way around walls (see [#5](../../issues/5)).

## Code structure

- `Getaway.cpp`: the real-time game loop (input, police timer, redraw) and the play-again loop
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

## Known issues

- The police can get stuck behind walls ([#5](../../issues/5)).

## License

Getaway is released under the [MIT License](LICENSE.txt).