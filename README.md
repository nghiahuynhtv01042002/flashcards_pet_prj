# Flashcard — Fast Coding & Design Showcase

A small, well-structured ncurses-based flashcard app designed to demonstrate fast, pragmatic C++ coding and clean modular design.

## Highlights
- Small, focused codebase showcasing separation of concerns (core, model, ui, action).
- Minimal dependencies (ncurses), easy to build and iterate.
- Clear interfaces for UI and Actions enabling quick feature extensions.

## Quick Start
Build and run the app:

```sh
cd flashcard
make
./flashCardsApp
```

See entry point: [flashcard/src/main.cpp](flashcard/src/main.cpp)

## Key Components
- App lifecycle: [`FlashcardApp::FlashcardApp`](flashcard/src/core/FlashcardApp.cpp), [`FlashcardApp::run`](flashcard/src/core/FlashcardApp.cpp) — [flashcard/src/core/FlashcardApp.hpp](flashcard/src/core/FlashcardApp.hpp)
- Data model: [`Deck::load`](flashcard/src/model/deck.cpp), [`Deck::save`](flashcard/src/model/deck.cpp) — [flashcard/src/model/deck.hpp](flashcard/src/model/deck.hpp)
- UI layer: [`NcursesUI::drawMenu`](flashcard/src/ui/NcursesUI.cpp), [`NcursesUI::getInput`](flashcard/src/ui/NcursesUI.cpp) — [flashcard/src/ui/NcursesUI.hpp](flashcard/src/ui/NcursesUI.hpp)
- Actions (extensible feature commands): [`StudyAction::run`](flashcard/src/action/StudyAction.cpp), Add/Edit/Delete actions — [flashcard/src/action/StudyAction.hpp](flashcard/src/action/StudyAction.hpp) and [flashcard/src/action](flashcard/src/action)

## Design Notes (for impress)
- Single-responsibility modules: core orchestrates, model owns data, ui handles terminal, actions implement features.
- Action pattern: easily add new commands without touching core loop ([flashcard/src/core/FlashcardApp.cpp](flashcard/src/core/FlashcardApp.cpp)).
- Lightweight I/O: `Deck` reads/writes simple pipe-separated lines for quick prototyping ([flashcard/src/model/deck.cpp](flashcard/src/model/deck.cpp)).
- Testability: UI is abstracted by `UI` interface so logic can be tested headless (see [flashcard/src/ui/UI.hpp](flashcard/src/ui/UI.hpp)).

## Extend / Experiment
- Add new Action by implementing `Action` ([flashcard/src/action/Action.hpp](flashcard/src/action/Action.hpp)) and registering it in the constructor in [flashcard/src/core/FlashcardApp.cpp](flashcard/src/core/FlashcardApp.cpp).
- Replace ncurses UI by implementing `UI` with a different backend and inject into `FlashcardApp`.

## Files to inspect
- [flashcard/src/core/FlashcardApp.hpp](flashcard/src/core/FlashcardApp.hpp)
- [flashcard/src/core/FlashcardApp.cpp](flashcard/src/core/FlashcardApp.cpp)
- [flashcard/src/model/deck.hpp](flashcard/src/model/deck.hpp)
- [flashcard/src/model/deck.cpp](flashcard/src/model/deck.cpp)
- [flashcard/src/ui/NcursesUI.hpp](flashcard/src/ui/NcursesUI.hpp)
- [flashcard/src/ui/NcursesUI.cpp](flashcard/src/ui/NcursesUI.cpp)
- [flashcard/src/action/StudyAction.cpp](flashcard/src/action/StudyAction.cpp)
- [flashcard/Makefile](flashcard/Makefile)

---

Use this repo as a quick demo of idiomatic, modular C++ design and rapid feature iteration.