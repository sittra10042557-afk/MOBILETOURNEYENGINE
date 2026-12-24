#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <sstream>
#include <cstring>
#include <random>
#include <thread>
#include <atomic>
#include "chess.hpp"

using namespace chess;

// --- 1. สมุดเปิดเกม (ปิดได้ผ่านคำสั่ง UCI OwnBook) ---
bool useOwnBook = true;
const std::vector<std::vector<std::string>> OPENING_BOOK = {
    {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5", "a7a6", "b5a4", "g8f6"},
    {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "f8c5", "c2c3", "g8f6"},
    {"e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4", "g8f6"},
    {"e2e4", "c7c5", "g1f3", "b8c6", "d2d4", "c5d4", "f3d4", "g7g6"},
    {"e2e4", "e7e6", "d2d4", "d7d5", "b1c3", "g8f6", "e4e5", "f6d7"},
    {"e2e4", "c7c6", "d2d4", "d7d5", "b1c3", "d5e4", "c3e4", "c8f5"},
    {"d2d4", "d7d5", "c2c4", "e7e6", "b1c3", "g8f6", "c1g5", "f8e7"},
    {"d2d4", "d7d5", "c2c4", "c7c6", "g1f3", "g8f6", "b1c3", "e7e6"},
    {"d2d4", "g8f6", "c2c4", "g7g6", "b1c3", "f8g7", "e2e4", "d7d6"},
    {"d2d4", "g8f6", "c2c4", "e7e6", "b1c3", "f8b4", "e2e3", "e8g8"},
    {"c2c4", "e7e5", "b1c3", "g8f6", "g1f3", "b8c6", "g2g3", "d7d5"},
    {"g1f3", "d7d5", "g2g3", "g8f6", "f1g2", "c7c6", "e1g1", "c8g4"}
};

std::vector<std::string> gameHistory;
std::mt19937 rng(std::random_device{}());

Move getBookMove(const Board& board) {
    if (!useOwnBook || gameHistory.size() >= 8) return Move::NO_MOVE;
    std::vector<std::string> candidates;
    for (const auto& line : OPENING_BOOK) {
        if (line.size() > gameHistory.size()) {
            bool match = true;
            for (size_t i = 0; i < gameHistory.size(); i++) {
                if (line.at(i) != gameHistory.at(i)) { match = false; break; }
            }
            if (match) candidates.push_back(line.at(gameHistory.size()));
        }
    }
    if (candidates.empty()) return Move::NO_MOVE;
    std::uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
    Move m = uci::uciToMove(board, candidates.at(dist(rng)));
    Movelist legal;
    movegen::legalmoves(legal, board);
    for (const auto& lm : legal) { if (lm == m) return m; }
    return Move::NO_MOVE;
}

// --- 2. Custom Original Evaluation Tables (ลิขสิทธิ์ของ MobileTourneyEngine) ---
const int mg_pawn[64] = {
      0,   0,   0,   0,   0,   0,   0,   0,
    -20,   5, -10, -15, -15,  15,  25, -15,
    -15,  -5,  -5,   0,   5,   5,  20, -10,
    -15,   0,   5,  20,  25,  10,   5, -15,
     -5,  10,  15,  30,  35,  15,  10,  -5,
      5,  15,  30,  45,  60,  50,  25,   0,
     70,  90,  80,  95,  95,  90,  60,  30,
      0,   0,   0,   0,   0,   0,   0,   0
};
const int eg_pawn[64] = {
      0,   0,   0,   0,   0,   0,   0,   0,
     10,   8,   8,  10,  10,   5,   5,   0,
      8,   8,   5,   8,   8,   5,   5,   0,
     15,  12,  10,  12,  12,  10,  10,   5,
     30,  25,  20,  22,  22,  20,  22,  20,
     75,  80,  75,  70,  70,  70,  75,  75,
    150, 155, 150, 145, 145, 150, 155, 150,
      0,   0,   0,   0,   0,   0,   0,   0
};
const int mg_knight[64] = {
    -65, -45, -35, -30, -30, -35, -45, -65,
    -40, -15,   0,   5,   5,   0, -15, -40,
    -30,   5,  18,  22,  22,  18,   5, -30,
    -25,  10,  25,  32,  32,  25,  10, -25,
    -25,  15,  30,  40,  40,  30,  15, -25,
    -30,  20,  35,  45,  45,  35,  20, -30,
    -45, -10,  20,  25,  25,  20, -10, -45,
    -75, -50, -35, -30, -30, -35, -50, -75
};
const int eg_knight[64] = {
    -45, -35, -25, -20, -20, -25, -35, -45,
    -35, -15,  -5,   0,   0,  -5, -15, -35,
    -25,  -5,  12,  18,  18,  12,  -5, -25,
    -20,   5,  20,  28,  28,  20,   5, -20,
    -20,   5,  22,  28,  28,  22,   5, -20,
    -25,  -5,  12,  15,  15,  12,  -5, -25,
    -35, -15, -10,  -5,  -5, -10, -15, -35,
    -50, -35, -25, -20, -20, -25, -35, -50
};
const int mg_bishop[64] = {
    -25, -12, -12, -12, -12, -12, -12, -25,
    -10,  12,   5,   8,   8,   5,  12, -10,
    -10,  10,  16,  18,  18,  16,  10, -10,
    -10,  12,  18,  26,  26,  18,  12, -10,
    -10,  10,  20,  32,  32,  20,  10, -10,
    -12,  20,  25,  28,  28,  25,  20, -12,
    -15,  12,   5,   5,   5,   5,  12, -15,
    -25, -10, -25, -15, -15, -25, -10, -25
};
const int eg_bishop[64] = {
    -20, -12, -12, -10, -10, -12, -12, -20,
    -12,  -5,   2,   5,   5,   2,  -5, -12,
    -10,   2,  12,  15,  15,  12,   2, -10,
     -8,   5,  16,  22,  22,  16,   5,  -8,
     -8,   5,  16,  22,  22,  16,   5,  -8,
    -10,   2,  12,  15,  15,  12,   2, -10,
    -12,  -5,   0,   2,   2,   0,  -5, -12,
    -20, -15, -12, -10, -10, -12, -15, -20
};
const int mg_rook[64] = {
     -5,   0,   5,  15,  15,   5,   0,  -5,
    -10,   0,   0,   5,   5,   0,   0, -10,
    -10,   0,   0,   5,   5,   0,   0, -10,
    -10,   0,   2,   8,   8,   2,   0, -10,
     -5,   2,   5,  12,  12,   5,   2,  -5,
      0,   8,  12,  18,  18,  12,   8,   0,
     20,  28,  32,  35,  35,  32,  28,  20,
     10,  15,  15,  20,  20,  15,  15,  10
};
const int eg_rook[64] = {
      0,   2,   4,   5,   5,   4,   2,   0,
      0,   2,   4,   5,   5,   4,   2,   0,
      2,   4,   6,   8,   8,   6,   4,   2,
      4,   6,   8,  10,  10,   8,   6,   4,
      6,   8,  10,  12,  12,  10,   8,   6,
      8,  10,  12,  14,  14,  12,  10,   8,
     14,  16,  18,  20,  20,  18,  16,  14,
     12,  14,  16,  16,  16,  16,  14,  12
};
const int mg_queen[64] = {
    -20, -10, -10,  -5,  -5, -10, -10, -20,
    -10,   2,   6,   4,   4,   6,   2, -10,
    -10,   6,   8,   8,   8,   8,   6, -10,
     -5,   4,   8,  10,  10,   8,   4,  -5,
     -5,   4,   8,  10,  10,   8,   4,  -5,
    -10,   6,   8,   8,   8,   8,   6, -10,
    -10,   2,   6,   6,   6,   6,   2, -10,
    -20, -10, -10,  -5,  -5, -10, -10, -20
};
const int eg_queen[64] = {
    -25, -15, -12, -10, -10, -12, -15, -25,
    -15,   0,   5,   8,   8,   5,   0, -15,
    -12,   5,  15,  20,  20,  15,   5, -12,
    -10,   8,  20,  28,  28,  20,   8, -10,
    -10,   8,  20,  28,  28,  20,   8, -10,
    -12,   5,  15,  20,  20,  15,   5, -12,
    -15,   0,   5,   8,   8,   5,   0, -15,
    -25, -15, -12, -10, -10, -12, -15, -25
};
const int mg_king[64] = {
     20,  35,  15, -10, -10,  10,  35,  20,
     20,  25,   0, -15, -15,   0,  25,  20,
    -15, -20, -25, -30, -30, -25, -20, -15,
    -25, -35, -35, -45, -45, -35, -35, -25,
    -35, -45, -45, -55, -55, -45, -45, -35,
    -35, -45, -45, -55, -55, -45, -45, -35,
    -35, -45, -45, -55, -55, -45, -45, -35,
    -35, -45, -45, -55, -55, -45, -45, -35
};
const int eg_king[64] = {
    -55, -35, -25, -20, -20, -25, -35, -55,
    -30, -15,   0,   5,   5,   0, -15, -30,
    -20,   0,  18,  25,  25,  18,   0, -20,
    -15,   5,  25,  35,  35,  25,   5, -15,
    -15,   5,  25,  35,  35,  25,   5, -15,
    -20,   0,  18,  25,  25,  18,   0, -20,
    -30, -15,   0,   5,   5,   0, -15, -30,
    -55, -35, -25, -20, -20, -25, -35, -55
};
const int mg_val[5] = { 85, 330, 355, 485, 980 };
const int eg_val[5] = { 98, 290, 310, 520, 950 };
const int passedPawnBonus[8] = { 0, 12, 22, 38, 68, 115, 185, 0 };

enum TTFlag { TT_EXACT, TT_ALPHA, TT_BETA };
struct TTEntry {
    uint64_t hash = 0;
    int depth = -1;
    int score = 0;
    TTFlag flag = TT_EXACT;
    Move bestMove = Move::NO_MOVE;
};

std::vector<TTEntry> tt;
int hashSizeMB = 64;
int numThreads = 1;

void resizeTT(int mb) {
    hashSizeMB = std::max(1, std::min(4096, mb));
    size_t entries = (static_cast<size_t>(hashSizeMB) * 1024 * 1024) / sizeof(TTEntry);
    tt.assign(entries, TTEntry());
}

auto startTime = std::chrono::steady_clock::now();
int allocatedTimeMs = 1000;
std::atomic<bool> stopSearch(false);
std::atomic<uint64_t> totalNodes(0);

bool isTimeUp(uint64_t& localNodes) {
    if ((localNodes & 2047) == 0) {
        auto now = std::chrono::steady_clock::now();
        int elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count();
        if (elapsed >= allocatedTimeMs) stopSearch.store(true, std::memory_order_relaxed);
    }
    return stopSearch.load(std::memory_order_relaxed);
}

int evaluate(const Board& board) {
    int mgWhite = 0, egWhite = 0, mgBlack = 0, egBlack = 0;
    int gamePhase = 0;
    int whiteBishops = 0, blackBishops = 0;
    int whitePawnsFile[8] = {0}, blackPawnsFile[8] = {0};

    for (int sq = 0; sq < 64; sq++) {
        Piece p = board.at(Square(sq));
        if (p == Piece::NONE) continue;
        int file = sq % 8;
        int rank = sq / 8;
        int idx = (p.color() == Color::WHITE) ? sq : (sq ^ 56);
        PieceType pt = p.type();

        if (pt == PieceType::PAWN) {
            if (p.color() == Color::WHITE) {
                mgWhite += mg_val[0] + mg_pawn[idx];
                egWhite += eg_val[0] + eg_pawn[idx];
                whitePawnsFile[file]++;
                bool passed = true;
                for (int r = rank + 1; r < 7; r++) {
                    for (int f = std::max(0, file - 1); f <= std::min(7, file + 1); f++) {
                        if (board.at(Square(r * 8 + f)) == Piece::BLACKPAWN) passed = false;
                    }
                }
                if (passed) { mgWhite += passedPawnBonus[rank] / 2; egWhite += passedPawnBonus[rank]; }
            } else {
                mgBlack += mg_val[0] + mg_pawn[idx];
                egBlack += eg_val[0] + eg_pawn[idx];
                blackPawnsFile[file]++;
                bool passed = true;
                for (int r = rank - 1; r > 0; r--) {
                    for (int f = std::max(0, file - 1); f <= std::min(7, file + 1); f++) {
                        if (board.at(Square(r * 8 + f)) == Piece::WHITEPAWN) passed = false;
                    }
                }
                if (passed) { mgBlack += passedPawnBonus[7 - rank] / 2; egBlack += passedPawnBonus[7 - rank]; }
            }
        } else if (pt == PieceType::KNIGHT) {
            gamePhase += 1;
            if (p.color() == Color::WHITE) { mgWhite += mg_val[1] + mg_knight[idx]; egWhite += eg_val[1] + eg_knight[idx]; }
            else { mgBlack += mg_val[1] + mg_knight[idx]; egBlack += eg_val[1] + eg_knight[idx]; }
        } else if (pt == PieceType::BISHOP) {
            gamePhase += 1;
            if (p.color() == Color::WHITE) { mgWhite += mg_val[2] + mg_bishop[idx]; egWhite += eg_val[2] + eg_bishop[idx]; whiteBishops++; }
            else { mgBlack += mg_val[2] + mg_bishop[idx]; egBlack += eg_val[2] + eg_bishop[idx]; blackBishops++; }
        } else if (pt == PieceType::ROOK) {
            gamePhase += 2;
            if (p.color() == Color::WHITE) { mgWhite += mg_val[3] + mg_rook[idx]; egWhite += eg_val[3] + eg_rook[idx]; }
            else { mgBlack += mg_val[3] + mg_rook[idx]; egBlack += eg_val[3] + eg_rook[idx]; }
        } else if (pt == PieceType::QUEEN) {
            gamePhase += 4;
            if (p.color() == Color::WHITE) { mgWhite += mg_val[4] + mg_queen[idx]; egWhite += eg_val[4] + eg_queen[idx]; }
            else { mgBlack += mg_val[4] + mg_queen[idx]; egBlack += eg_val[4] + eg_queen[idx]; }
        } else if (pt == PieceType::KING) {
            if (p.color() == Color::WHITE) { mgWhite += mg_king[idx]; egWhite += eg_king[idx]; }
            else { mgBlack += mg_king[idx]; egBlack += eg_king[idx]; }
        }
    }

    if (whiteBishops >= 2) { mgWhite += 45; egWhite += 65; }
    if (blackBishops >= 2) { mgBlack += 45; egBlack += 65; }
    for (int f = 0; f < 8; f++) {
        if (whitePawnsFile[f] > 1) { mgWhite -= 12; egWhite -= 20; }
        if (blackPawnsFile[f] > 1) { mgBlack -= 12; egBlack -= 20; }
        if (whitePawnsFile[f] == 0) { mgWhite += (blackPawnsFile[f] == 0) ? 10 : 5; }
        if (blackPawnsFile[f] == 0) { mgBlack += (whitePawnsFile[f] == 0) ? 10 : 5; }
    }

    int mgScore = mgWhite - mgBlack;
    int egScore = egWhite - egBlack;
    int mgPhase = std::min(24, gamePhase);
    int egPhase = 24 - mgPhase;
    int finalScore = (mgScore * mgPhase + egScore * egPhase) / 24;

    return (board.sideToMove() == Color::WHITE) ? finalScore : -finalScore;
}
struct SearchWorker {
    Move killer1[64];
    Move killer2[64];
    int historyMoves[2][64][64];
    uint64_t nodes = 0;

    SearchWorker() {
        std::memset(killer1, 0, sizeof(killer1));
        std::memset(killer2, 0, sizeof(killer2));
        std::memset(historyMoves, 0, sizeof(historyMoves));
    }

    int getPieceValSimple(PieceType pt) {
        if (pt == PieceType::PAWN) return 100;
        if (pt == PieceType::KNIGHT) return 320;
        if (pt == PieceType::BISHOP) return 330;
        if (pt == PieceType::ROOK) return 500;
        if (pt == PieceType::QUEEN) return 900;
        return 0;
    }

    int scoreMove(const Board& board, const Move& move, const Move& ttMove, int ply) {
        if (move == ttMove) return 100000;
        int score = 0;
        if (board.isCapture(move)) {
            Piece victim = board.at(move.to());
            Piece attacker = board.at(move.from());
            score += 10 * getPieceValSimple(victim.type()) - getPieceValSimple(attacker.type()) + 50000;
        } else {
            if (move.typeOf() == Move::PROMOTION) {
                score += getPieceValSimple(move.promotionType()) + 45000;
            } else if (ply < 64 && move == killer1[ply]) {
                score += 40000;
            } else if (ply < 64 && move == killer2[ply]) {
                score += 35000;
            } else {
                int side = (board.sideToMove() == Color::WHITE) ? 0 : 1;
                score += historyMoves[side][move.from().index()][move.to().index()];
            }
        }
        return score;
    }

    int quiescence(Board& board, int alpha, int beta) {
        nodes++;
        if (isTimeUp(nodes)) return 0;

        int standPat = evaluate(board);
        if (standPat >= beta) return beta;
        if (standPat > alpha) alpha = standPat;

        Movelist moves;
        movegen::legalmoves<movegen::MoveGenType::CAPTURE>(moves, board);

        std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
            return scoreMove(board, a, Move::NO_MOVE, 64) > scoreMove(board, b, Move::NO_MOVE, 64);
        });

        for (const auto& move : moves) {
            Piece victim = board.at(move.to());
            if (standPat + getPieceValSimple(victim.type()) + 200 < alpha && move.typeOf() != Move::PROMOTION) {
                continue;
            }
            board.makeMove(move);
            int score = -quiescence(board, -beta, -alpha);
            board.unmakeMove(move);

            if (stopSearch.load(std::memory_order_relaxed)) return 0;
            if (score >= beta) return beta;
            if (score > alpha) alpha = score;
        }
        return alpha;
    }

    int alphaBeta(Board& board, int depth, int alpha, int beta, int ply, bool allowNull) {
        nodes++;
        if (isTimeUp(nodes)) return 0;

        if (ply > 0 && board.isRepetition(1)) return 0;

        bool inCheck = board.inCheck();
        if (inCheck) depth++;

        uint64_t hash = board.hash();
        size_t ttIdx = hash % tt.size();
        TTEntry entry = tt[ttIdx];
        Move ttMove = Move::NO_MOVE;

        if (entry.hash == hash) {
            ttMove = entry.bestMove;
            if (entry.depth >= depth && ply > 0) {
                if (entry.flag == TT_EXACT) return entry.score;
                if (entry.flag == TT_ALPHA && entry.score <= alpha) return alpha;
                if (entry.flag == TT_BETA && entry.score >= beta) return beta;
            }
        }

        if (depth <= 0) return quiescence(board, alpha, beta);

        int staticEval = evaluate(board);

        if (!inCheck && ply > 0 && depth <= 3 && staticEval - 160 * depth >= beta) {
            return staticEval;
        }

        if (allowNull && !inCheck && depth >= 3 && ply > 0) {
            board.makeNullMove();
            int score = -alphaBeta(board, depth - 3, -beta, -beta + 1, ply + 1, false);
            board.unmakeNullMove();
            if (stopSearch.load(std::memory_order_relaxed)) return 0;
            if (score >= beta) return beta;
        }

        Movelist moves;
        movegen::legalmoves(moves, board);

        if (moves.empty()) {
            if (inCheck) return -100000 + ply;
            return 0;
        }

        std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
            return scoreMove(board, a, ttMove, ply) > scoreMove(board, b, ttMove, ply);
        });

        int origAlpha = alpha;
        Move bestMove = moves.at(0);
        int bestScore = -999999;
        int movesSearched = 0;

        for (const auto& move : moves) {
            bool isCapture = board.isCapture(move);
            bool isPromo = (move.typeOf() == Move::PROMOTION);

            if (movesSearched > 2 && !inCheck && !isCapture && !isPromo && depth <= 2 && staticEval + 220 * depth <= alpha) {
                movesSearched++;
                continue;
            }

            board.makeMove(move);

            int score;
            if (movesSearched == 0) {
                score = -alphaBeta(board, depth - 1, -beta, -alpha, ply + 1, true);
            } else {
                int reduction = 0;
                if (movesSearched >= 5 && depth >= 3 && !inCheck && !isCapture && !isPromo) {
                    reduction = 1;
                }
                score = -alphaBeta(board, depth - 1 - reduction, -alpha - 1, -alpha, ply + 1, true);
                if (score > alpha && reduction > 0) {
                    score = -alphaBeta(board, depth - 1, -alpha - 1, -alpha, ply + 1, true);
                }
                if (score > alpha && score < beta) {
                    score = -alphaBeta(board, depth - 1, -beta, -alpha, ply + 1, true);
                }
            }

            board.unmakeMove(move);
            movesSearched++;

            if (stopSearch.load(std::memory_order_relaxed)) return 0;

            if (score > bestScore) {
                bestScore = score;
                bestMove = move;
            }
            if (score > alpha) {
                alpha = score;
                if (!isCapture) {
                    int side = (board.sideToMove() == Color::WHITE) ? 0 : 1;
                    historyMoves[side][move.from().index()][move.to().index()] += depth * depth;
                }
            }
            if (alpha >= beta) {
                if (!isCapture && ply < 64) {
                    killer2[ply] = killer1[ply];
                    killer1[ply] = move;
                }
                break;
            }
        }

        TTEntry newEntry;
        newEntry.hash = hash;
        newEntry.depth = depth;
        newEntry.score = bestScore;
        newEntry.bestMove = bestMove;
        if (bestScore <= origAlpha) newEntry.flag = TT_ALPHA;
        else if (bestScore >= beta) newEntry.flag = TT_BETA;
        else newEntry.flag = TT_EXACT;
        tt[ttIdx] = newEntry;

        return bestScore;
    }

    Move run(Board board, int threadId) {
        Movelist moves;
        movegen::legalmoves(moves, board);
        Move bestMove = moves.at(0);
        int prevScore = 0;

        for (int depth = 1 + (threadId % 2); depth <= 50; depth++) {
            int alpha = -999999, beta = 999999;
            if (depth >= 5) {
                alpha = prevScore - 40;
                beta = prevScore + 40;
            }

            int score = alphaBeta(board, depth, alpha, beta, 0, true);
            if (score <= alpha || score >= beta) {
                score = alphaBeta(board, depth, -999999, 999999, 0, true);
            }
            if (stopSearch.load(std::memory_order_relaxed) && depth > 1) break;

            prevScore = score;
            TTEntry rootEntry = tt[board.hash() % tt.size()];
            if (rootEntry.hash == board.hash() && rootEntry.bestMove != Move::NO_MOVE) {
                bestMove = rootEntry.bestMove;
            }
            if (threadId == 0) {
                std::cout << "info depth " << depth << " score cp " << score << " nodes " << nodes << "\n" << std::flush;
            }
            if (score > 90000 || score < -90000) break;
        }
        return bestMove;
    }
};

Move searchBestMove(Board& board, int timeMs) {
    Move bookMove = getBookMove(board);
    if (bookMove != Move::NO_MOVE) {
        std::cout << "info string book move\n" << std::flush;
        return bookMove;
    }

    startTime = std::chrono::steady_clock::now();
    allocatedTimeMs = timeMs;
    stopSearch.store(false, std::memory_order_relaxed);

    std::vector<std::thread> workers;
    Move mainBestMove = Move::NO_MOVE;

    for (int t = 1; t < numThreads; t++) {
        workers.emplace_back([board, t]() {
            SearchWorker helper;
            helper.run(board, t);
        });
    }

    SearchWorker mainWorker;
    mainBestMove = mainWorker.run(board, 0);
    stopSearch.store(true, std::memory_order_relaxed);

    for (auto& w : workers) {
        if (w.joinable()) w.join();
    }
    return mainBestMove;
}

int main() {
    resizeTT(64);
    Board board;
    std::string line;

    while (std::getline(std::cin, line)) {
        if (line == "uci") {
            std::cout << "id name MobileTourneyEngine v9\n";
            std::cout << "id author You\n";
            std::cout << "option name Hash type spin default 64 min 1 max 4096\n";
            std::cout << "option name Threads type spin default 1 min 1 max 64\n";
            std::cout << "option name OwnBook type check default true\n";
            std::cout << "uciok\n" << std::flush;
        } else if (line == "isready") {
            std::cout << "readyok\n" << std::flush;
        } else if (line.rfind("setoption", 0) == 0) {
            if (line.find("name Hash value ") != std::string::npos) {
                int val = std::stoi(line.substr(line.find("value ") + 6));
                resizeTT(val);
            } else if (line.find("name Threads value ") != std::string::npos) {
                int val = std::stoi(line.substr(line.find("value ") + 19));
                numThreads = std::max(1, std::min(64, val));
            } else if (line.find("name OwnBook value ") != std::string::npos) {
                std::string val = line.substr(line.find("value ") + 19);
                useOwnBook = (val.find("true") != std::string::npos);
            }
        } else if (line == "ucinewgame") {
            board = Board();
            gameHistory.clear();
            resizeTT(hashSizeMB);
        } else if (line.rfind("position", 0) == 0) {
            gameHistory.clear();
            if (line.find("startpos") != std::string::npos) {
                board = Board();
            } else if (line.find("fen ") != std::string::npos) {
                size_t fenPos = line.find("fen ") + 4;
                size_t movesPos = line.find(" moves ");
                std::string fenStr = (movesPos == std::string::npos) ? line.substr(fenPos) : line.substr(fenPos, movesPos - fenPos);
                board.setFen(fenStr);
            }
            size_t movesPos = line.find("moves ");
            if (movesPos != std::string::npos) {
                std::string movesStr = line.substr(movesPos + 6);
                std::stringstream ss(movesStr);
                std::string moveToken;
                while (ss >> moveToken) {
                    board.makeMove(uci::uciToMove(board, moveToken));
                    gameHistory.push_back(moveToken);
                }
            }
        } else if (line.rfind("go", 0) == 0) {
            int thinkTime = 1000;
            std::stringstream ss(line);
            std::string token;
            int wtime = -1, btime = -1, winc = 0, binc = 0, movetime = -1;
            while (ss >> token) {
                if (token == "wtime") ss >> wtime;
                else if (token == "btime") ss >> btime;
                else if (token == "winc") ss >> winc;
                else if (token == "binc") ss >> binc;
                else if (token == "movetime") ss >> movetime;
            }
            if (movetime != -1) {
                thinkTime = movetime - 30;
            } else if (board.sideToMove() == Color::WHITE && wtime != -1) {
                thinkTime = (wtime / 25) + (winc / 2);
            } else if (board.sideToMove() == Color::BLACK && btime != -1) {
                thinkTime = (btime / 25) + (binc / 2);
            }
            if (thinkTime < 30) thinkTime = 30;
            else if (thinkTime > 15000) thinkTime = 15000;

            Move best = searchBestMove(board, thinkTime);
            std::cout << "bestmove " << uci::moveToUci(best) << "\n" << std::flush;
        } else if (line == "stop") {
            stopSearch.store(true, std::memory_order_relaxed);
        } else if (line == "quit") {
            break;
        }
    }
    return 0;
}
