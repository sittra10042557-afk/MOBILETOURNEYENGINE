# MobileTourneyEngine (v21 Turbo-Speed)

A high-performance, original UCI chess engine written in C++17, developed and tuned entirely on an Android smartphone (Termux).

## Key Features
- **Search Architecture:** Principal Variation Search (PVS) with Aspiration Windows, Null Move Pruning (NMP), Late Move Reductions (LMR), Razoring, Reverse Futility Pruning, ProbCut, and Singular Extensions.
- **Move Ordering:** Transposition Table (TT) move, Static Exchange Evaluation (SEE) for captures, Killer Moves, Counter-Move Heuristic, and History Heuristic.
- **Evaluation (HCE):** Tapered Evaluation (Middlegame / Endgame) featuring piece-square tables, mobility, king safety & pawn shield, outposts, bishop pair bonus, passed pawn scaling, and endgame mop-up evaluation.
- **Parallel Search:** Multi-threaded Lazy SMP (`Threads` UCI option) and configurable hash table (`Hash` UCI option).
- **Opening Book:** Built-in rapid opening book for Bullet and Blitz time controls (`OwnBook` UCI option).

## Strength
- Estimated playing strength: **~2,800 Elo** (tested against Stockfish UCI_LimitStrength at Blitz time controls).

## Credits & License
- Move generation and board representation are powered by [Disservin's chess-library](https://github.com) (MIT License).
- All search algorithms, evaluation parameters, and time management logic are original work by the author.
