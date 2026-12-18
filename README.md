# Omaha Hi Poker

![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![SFML 2.5.1](https://img.shields.io/badge/SFML-2.5.1-8CC445?logo=sfml&logoColor=white)
![Platform: Windows](https://img.shields.io/badge/Platform-Windows-0078D6)

<p align="center">
  <img src="poker_omaha_hi/Images/poker_table.png" alt="Poker table used in the game" width="640" />
</p>

Omaha Hi poker table for 2 to 6 players on the same computer, written in C++ with SFML.

Built as a course project at Universidad Nacional de Costa Rica (UNA) to practice object-oriented programming, inheritance and manual memory management. The interface is partly in Spanish.

## Features

- Asks for the value of the blinds and the number of players.
- Shuffles the 52-card deck and deals four cards to each player, with animation and sound.
- Plays by turns: 3 BB, half pot, full pot or all in before the flop, and half pot, three quarters or all in after it. Players can also leave the hand and rejoin it.
- Reveals the flop, the turn and the river as the rounds go by.
- Keeps every hand face down; the player in turn holds the **Show** button to see their cards.
- Updates the pot and the chips of each player after every bet.

## Current scope

The classes that evaluate each hand (pair, flush, full house and so on) are written but not connected to the game yet, so the players decide who wins at the end.

## Getting started

Requires Windows, Visual Studio 2022 with the C++ workload and [SFML 2.5.1](https://www.sfml-dev.org/download/sfml/2.5.1/) (Visual C++ 64-bit).

1. Extract SFML so that it ends up in `C:\sfml\SFML-2.5.1`.
2. Open `poker_omaha_hi/poker_omaha_hi.sln`.
3. Select the **Debug | x64** configuration, which already has the SFML paths.
4. Run it with F5.

## Project structure

```text
Classes/               # game model and interface
├── card, deck         # cards and shuffled deck
├── dealer             # dealing and community cards
├── player, player_hand
├── poker_table        # pot, blinds and bets
├── poker_display      # main window, turns and rounds
└── menu, button       # initial menu and buttons
poker_omaha_hi/
├── poker_omaha_hi.cpp # entry point
├── winning_play       # base class of the hand evaluators
├── pair, flush, ...   # one class per hand
└── Images/            # cards, table and sound
```

## Academic context

- **Institution:** Universidad Nacional de Costa Rica, January and February 2024
- **Authors:** Jazmin Gamboa Chacon and Esteban Granados Sibaja
