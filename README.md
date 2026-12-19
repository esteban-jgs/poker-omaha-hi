# Omaha Hi Poker

[![CI](https://github.com/esteban-jgs/poker-omaha-hi/actions/workflows/ci.yml/badge.svg)](https://github.com/esteban-jgs/poker-omaha-hi/actions/workflows/ci.yml)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![SFML 2.5.1](https://img.shields.io/badge/SFML-2.5.1-8CC445?logo=sfml&logoColor=white)
![Platform: Windows](https://img.shields.io/badge/Platform-Windows-0078D6)

<p align="center">
  <img src="docs/screenshot.jpg" alt="End of a hand with the cards of every player and the winner" width="720" />
</p>

Omaha Hi poker table for 2 to 6 players on the same computer, written in C++ with SFML.

Built as a course project at Universidad Nacional de Costa Rica (UNA) to practice object-oriented programming, inheritance and manual memory management. The interface is partly in Spanish.

## Features

- Asks for the value of the blinds and the number of players, and charges the small and big blind to the first two.
- Shuffles the 52-card deck and deals four cards to each player, with animation and sound.
- Plays by turns: 3 BB, half pot, full pot or all in before the flop, and half pot, three quarters or all in after it. Players can also leave the hand and rejoin it.
- Reveals the flop, the turn and the river as the rounds go by.
- Keeps every hand face down; the player in turn holds the **Show** button to see their cards.
- Updates the pot and the chips of each player after every bet.
- Finds the winner after the river, using exactly two cards from the hand and three from the table. It breaks ties with the remaining cards and splits the pot when two hands are equal.

## Current scope

The program plays one hand each time it runs. Bets are fixed amounts, so players do not need to match the previous bet and there are no side pots.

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
├── winning_play       # one class per hand (pair, flush...) and the search for the best one
└── Images/            # cards, table and sound
tests/                 # tests of the hands
```

## Academic context

- **Institution:** Universidad Nacional de Costa Rica, January and February 2024
- **Authors:** Jazmin Gamboa Chacon and Esteban Granados Sibaja
