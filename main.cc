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
#include <cmath>
#include "chess.hpp"

using namespace chess;

bool useOwnBook = true;
const std::vector<std::vector<std::string>> OPENING_BOOK = {
    {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5", "a7a6", "b5a4", "g8f6", "e1g1", "f8e7"},
    {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "f8c5", "c2c3", "g8f6", "d2d3", "d7d6"},
    {"e2e4", "e7e5", "g1f3", "b8c6", "d2d4", "e5d4", "f3d4", "g8f6", "b1c3", "f8b4"},
    {"e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4", "g8f6", "b1c3", "a7a6"},
    {"e2e4", "c7c5", "g1f3", "b8c6", "d2d4", "c5d4", "f3d4", "g7g6", "b1c3", "f8g7"},
    {"e2e4", "c7c5", "c2c3", "g8f6", "e4e5", "f6d5", "d2d4", "c5d4", "g1f3", "b8c6"},
    {"e2e4", "e7e6", "d2d4", "d7d5", "b1c3", "g8f6", "e4e5", "f6d7", "f2f4", "c7c5"},
    {"e2e4", "c7c6", "d2d4", "d7d5", "b1c3", "d5e4", "c3e4", "c8f5", "e4g3", "f5g6"},
    {"d2d4", "d7d5", "c2c4", "e7e6", "b1c3", "g8f6", "c1g5", "f8e7", "e2e3", "e8g8"},
    {"d2d4", "d7d5", "c2c4", "c7c6", "g1f3", "g8f6", "b1c3", "e7e6", "e2e3", "b8d7"},
    {"d2d4", "g8f6", "c2c4", "g7g6", "b1c3", "f8g7", "e2e4", "d7d6", "g1f3", "e8g8"},
    {"d2d4", "g8f6", "c2c4", "e7e6", "b1c3", "f8b4", "e2e3", "e8g8", "f1d3", "d7d5"},
    {"c2c4", "e7e5", "b1c3", "g8f6", "g1f3", "b8c6", "g2g3", "d7d5", "c4d5", "f6d5"},
    {"g1f3", "d7d5", "g2g3", "g8f6", "f1g2", "c7c6", "e1g1", "c8g4", "d2d3", "b8d7"}
};

std::vector<std::string> gameHistory;
std::mt19937 rng(std::random_device{}());

Move getBookMove(const Board& board) {
    if (!useOwnBook || gameHistory.size() >= 10) return Move::NO_MOVE;
    std::vector<std::string> cand;
    for (const auto& line : OPENING_BOOK) {
        if (line.size() > gameHistory.size() && std::equal(gameHistory.begin(), gameHistory.end(), line.begin()))
            cand.push_back(line.at(gameHistory.size()));
    }
    if (cand.empty()) return Move::NO_MOVE;
    Move m = uci::uciToMove(board, cand.at(rng() % cand.size()));
    Movelist legal; movegen::legalmoves(legal, board);
    for (const auto& lm : legal) if (lm == m) return m;
    return Move::NO_MOVE;
}

const int mg_p[64] = {0,0,0,0,0,0,0,0,-22,6,-12,-18,-18,16,28,-18,-16,-6,-6,0,6,6,22,-12,-14,0,6,26,32,12,6,-14,-4,12,20,36,44,20,12,-4,6,18,36,54,70,58,28,0,85,105,95,115,115,105,75,45,0,0,0,0,0,0,0,0};
const int eg_p[64] = {0,0,0,0,0,0,0,0,12,10,10,12,12,6,6,0,10,10,6,10,10,6,6,0,18,15,14,16,16,14,14,8,38,32,28,30,30,28,30,28,90,95,90,85,85,85,90,90,180,185,180,175,175,180,185,180,0,0,0,0,0,0,0,0};
const int mg_n[64] = {-70,-48,-36,-32,-32,-36,-48,-70,-42,-16,0,6,6,0,-16,-42,-32,6,20,26,26,20,6,-32,-26,12,28,38,38,28,12,-26,-26,16,36,46,46,36,16,-26,-32,24,40,54,54,40,24,-32,-48,-10,22,28,28,22,-10,-48,-80,-52,-36,-32,-32,-36,-52,-80};
const int eg_n[64] = {-48,-36,-26,-22,-22,-26,-36,-48,-36,-16,-6,0,0,-6,-16,-36,-26,-6,14,20,20,14,-6,-26,-22,6,22,30,30,22,6,-22,-22,6,24,30,30,24,6,-22,-26,-6,14,16,16,14,-6,-26,-36,-16,-10,-6,-6,-10,-16,-36,-52,-36,-26,-22,-22,-26,-36,-52};
const int mg_b[64] = {-28,-14,-14,-14,-14,-14,-14,-28,-12,16,6,10,10,6,16,-12,-12,12,20,22,22,20,12,-12,-12,14,22,30,30,22,14,-12,-12,12,24,36,36,24,12,-12,-14,22,28,32,32,28,22,-14,-16,14,6,6,6,6,14,-16,-28,-12,-28,-16,-16,-28,-12,-28};
const int eg_b[64] = {-22,-14,-14,-12,-12,-14,-14,-22,-14,-6,2,6,6,2,-6,-14,-12,2,14,18,18,14,2,-12,-10,6,18,26,26,18,6,-10,-10,6,18,26,26,18,6,-10,-12,2,14,18,18,14,2,-12,-14,-6,0,2,2,0,-6,-14,-22,-16,-14,-12,-12,-14,-16,-22};
const int mg_r[64] = {-6,0,6,18,18,6,0,-6,-12,0,0,6,6,0,0,-12,-12,0,0,6,6,0,0,-12,-12,0,4,10,10,4,0,-12,-6,4,6,14,14,6,4,-6,0,10,14,20,20,14,10,0,28,36,40,46,46,40,36,28,12,16,16,22,22,16,16,12};
const int eg_r[64] = {0,2,4,6,6,4,2,0,0,2,4,6,6,4,2,0,2,4,6,10,10,6,4,2,4,6,10,12,12,10,6,4,6,10,12,14,14,12,10,6,10,12,14,16,16,14,12,10,18,20,22,24,24,22,20,18,14,16,18,18,18,18,16,14};
const int mg_q[64] = {-22,-12,-12,-6,-6,-12,-12,-22,-12,2,8,6,6,8,2,-12,-12,8,10,10,10,10,8,-12,-6,6,10,12,12,10,6,-6,-6,6,10,12,12,10,6,-6,-12,8,10,10,10,10,8,-12,-12,2,8,8,8,8,2,-12,-22,-12,-12,-6,-6,-12,-12,-22};
const int eg_q[64] = {-28,-16,-14,-12,-12,-14,-16,-28,-16,0,6,10,10,6,0,-16,-14,6,18,24,24,18,6,-14,-12,10,24,32,32,24,10,-12,-12,10,24,32,32,24,10,-12,-14,6,18,24,24,18,6,-14,-16,0,6,10,10,6,0,-16,-28,-16,-14,-12,-12,-14,-16,-28};
const int mg_k[64] = {24,44,18,-12,-12,12,44,24,22,28,0,-16,-16,0,28,22,-16,-22,-28,-34,-34,-28,-22,-16,-28,-38,-38,-48,-48,-38,-38,-28,-38,-48,-48,-58,-58,-48,-48,-38,-38,-48,-48,-58,-58,-48,-48,-38,-38,-48,-48,-58,-58,-48,-48,-38,-38,-48,-48,-58,-58,-48,-48,-38};
const int eg_k[64] = {-60,-38,-28,-22,-22,-28,-38,-60,-34,-18,0,6,6,0,-18,-34,-22,0,20,28,28,20,0,-22,-18,6,28,38,38,28,6,-18,-18,6,28,38,38,28,6,-18,-22,0,20,28,28,20,0,-22,-34,-18,0,6,6,0,-18,-34,-60,-38,-28,-22,-22,-28,-38,-60};

const int mg_val[5] = { 82, 338, 362, 498, 1015 }, eg_val[5] = { 104, 298, 318, 538, 980 };
const int passedBonus[8] = { 0, 18, 30, 52, 88, 145, 235, 0 };
const int kingDanger[32] = { 0,4,10,18,28,42,58,78,100,125,155,185,220,255,295,335,380,425,470,515,560,605,650,695,740,785,830,875,920,965,1000,1050 };
int lmrTable[64][64];

enum TTFlag { TT_EXACT, TT_ALPHA, TT_BETA };
struct TTEntry { uint64_t hash = 0; int depth = -1, score = 0; TTFlag flag = TT_EXACT; Move bestMove = Move::NO_MOVE; };
std::vector<TTEntry> tt;
int hashSizeMB = 128, numThreads = 2, allocatedTimeMs = 1000;
auto startTime = std::chrono::steady_clock::now();
std::atomic<bool> stopSearch(false);

void resizeTT(int mb) {
    hashSizeMB = std::max(1, std::min(4096, mb));
    tt.assign((static_cast<size_t>(hashSizeMB) * 1024 * 1024) / sizeof(TTEntry), TTEntry());
}

bool isTimeUp(uint64_t& n) {
    if ((n & 127) == 0 && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count() >= allocatedTimeMs)
        stopSearch.store(true, std::memory_order_relaxed);
    return stopSearch.load(std::memory_order_relaxed);
}

int pieceVal(PieceType pt) {
    if (pt == PieceType::PAWN) return 100; if (pt == PieceType::KNIGHT) return 325;
    if (pt == PieceType::BISHOP) return 335; if (pt == PieceType::ROOK) return 500;
    if (pt == PieceType::QUEEN) return 960; return 0;
}

bool pawnDefended(const Board& b, int sq, Color c) {
    int f = sq % 8, r = sq / 8;
    if (c == Color::WHITE && r > 0)
        return (f > 0 && b.at(Square((r - 1) * 8 + f - 1)) == Piece::WHITEPAWN) || (f < 7 && b.at(Square((r - 1) * 8 + f + 1)) == Piece::WHITEPAWN);
    if (c == Color::BLACK && r < 7)
        return (f > 0 && b.at(Square((r + 1) * 8 + f - 1)) == Piece::BLACKPAWN) || (f < 7 && b.at(Square((r + 1) * 8 + f + 1)) == Piece::BLACKPAWN);
    return false;
}

int quickSEE(const Board& b, const Move& m) {
    int gain = pieceVal(b.at(m.to()).type()) + (m.typeOf() == Move::PROMOTION ? pieceVal(m.promotionType()) - 100 : 0);
    Color them = (b.sideToMove() == Color::WHITE) ? Color::BLACK : Color::WHITE;
    return pawnDefended(b, m.to().index(), them) ? (gain - pieceVal(b.at(m.from()).type())) : gain;
}

int evaluate(const Board& b) {
    int mgW = 0, egW = 0, mgB = 0, egB = 0, phase = 0, wAtt = 0, bAtt = 0;
    Bitboard occ = b.occ();
    int wK = b.kingSq(Color::WHITE).index(), bK = b.kingSq(Color::BLACK).index();
    int wB = b.pieces(PieceType::BISHOP, Color::WHITE).count(), bB = b.pieces(PieceType::BISHOP, Color::BLACK).count();
    int wPF[8] = {0}, bPF[8] = {0};

    Bitboard wp = b.pieces(PieceType::PAWN, Color::WHITE), bp = b.pieces(PieceType::PAWN, Color::BLACK);
    Bitboard wpCopy = wp, bpCopy = bp;
    while (wpCopy) wPF[wpCopy.pop() % 8]++;
    while (bpCopy) bPF[bpCopy.pop() % 8]++;

    auto evalWhite = [&]() {
        Bitboard p = wp;
        while (p) {
            int sq = p.pop(), f = sq % 8, r = sq / 8;
            mgW += mg_val[0] + mg_p[sq]; egW += eg_val[0] + eg_p[sq];
            if (pawnDefended(b, sq, Color::WHITE)) { mgW += 8; egW += 12; }
            if ((f == 0 || wPF[f - 1] == 0) && (f == 7 || wPF[f + 1] == 0)) { mgW -= 14; egW -= 20; }
            bool passed = true;
            for (int rr = r + 1; rr < 7; rr++) for (int ff = std::max(0, f - 1); ff <= std::min(7, f + 1); ff++) if (bp.check(rr * 8 + ff)) passed = false;
            if (passed) {
                int bon = passedBonus[r] + ((r < 7 && !occ.check((r + 1) * 8 + f)) ? 22 : 0);
                int myD = std::max(std::abs((wK % 8) - f), std::abs((wK / 8) - (r + 1)));
                int opD = std::max(std::abs((bK % 8) - f), std::abs((bK / 8) - (r + 1)));
                mgW += bon / 2; egW += bon + (opD - myD) * 8;
            }
        }
        Bitboard n = b.pieces(PieceType::KNIGHT, Color::WHITE);
        while (n) {
            int sq = n.pop(), f = sq % 8, r = sq / 8; phase += 1;
            int mob = attacks::knight(Square(sq)).count() * 4;
            int out = (r >= 3 && r <= 5 && pawnDefended(b, sq, Color::WHITE)) ? 26 : 0;
            if (pawnDefended(b, sq, Color::BLACK)) out -= 40;
            mgW += mg_val[1] + mg_n[sq] + mob + out; egW += eg_val[1] + eg_n[sq] + mob + out;
            if (std::abs(f - (bK % 8)) <= 2 && std::abs(r - (bK / 8)) <= 2) wAtt += 2;
        }
        Bitboard bi = b.pieces(PieceType::BISHOP, Color::WHITE);
        while (bi) {
            int sq = bi.pop(), f = sq % 8, r = sq / 8; phase += 1;
            int mob = attacks::bishop(Square(sq), occ).count() * 3 - (pawnDefended(b, sq, Color::BLACK) ? 40 : 0);
            mgW += mg_val[2] + mg_b[sq] + mob; egW += eg_val[2] + eg_b[sq] + mob + 8;
            if (std::abs(f - (bK % 8)) <= 3 && std::abs(r - (bK / 8)) <= 3) wAtt += 2;
        }
        Bitboard rk = b.pieces(PieceType::ROOK, Color::WHITE);
        while (rk) {
            int sq = rk.pop(), f = sq % 8, r = sq / 8; phase += 2;
            int fileBon = (wPF[f] == 0) ? ((bPF[f] == 0) ? 26 : 13) : 0;
            int mob = attacks::rook(Square(sq), occ).count() * 2 + (r == 6 ? 30 : 0) + fileBon;
            mgW += mg_val[3] + mg_r[sq] + mob; egW += eg_val[3] + eg_r[sq] + mob * 2;
            if (std::abs(f - (bK % 8)) <= 1) wAtt += 3;
        }
        Bitboard q = b.pieces(PieceType::QUEEN, Color::WHITE);
        while (q) {
            int sq = q.pop(), f = sq % 8, r = sq / 8; phase += 4;
            int mob = attacks::queen(Square(sq), occ).count();
            mgW += mg_val[4] + mg_q[sq] + mob; egW += eg_val[4] + eg_q[sq] + mob * 3;
            if (std::abs(f - (bK % 8)) <= 3 && std::abs(r - (bK / 8)) <= 3) wAtt += 5;
        }
        int kf = wK % 8, kr = wK / 8, shield = 0;
        if (kr <= 1) for (int ff = std::max(0, kf - 1); ff <= std::min(7, kf + 1); ff++) if (wp.check((kr + 1) * 8 + ff)) shield += 15;
        mgW += mg_k[wK] + shield; egW += eg_k[wK];
    };

    auto evalBlack = [&]() {
        Bitboard p = bp;
        while (p) {
            int sq = p.pop(), f = sq % 8, r = sq / 8, idx = sq ^ 56;
            mgB += mg_val[0] + mg_p[idx]; egB += eg_val[0] + eg_p[idx];
            if (pawnDefended(b, sq, Color::BLACK)) { mgB += 8; egB += 12; }
            if ((f == 0 || bPF[f - 1] == 0) && (f == 7 || bPF[f + 1] == 0)) { mgB -= 14; egB -= 20; }
            bool passed = true;
            for (int rr = r - 1; rr > 0; rr--) for (int ff = std::max(0, f - 1); ff <= std::min(7, f + 1); ff++) if (wp.check(rr * 8 + ff)) passed = false;
            if (passed) {
                int bon = passedBonus[7 - r] + ((r > 0 && !occ.check((r - 1) * 8 + f)) ? 22 : 0);
                int myD = std::max(std::abs((bK % 8) - f), std::abs((bK / 8) - (r - 1)));
                int opD = std::max(std::abs((wK % 8) - f), std::abs((wK / 8) - (r - 1)));
                mgB += bon / 2; egB += bon + (opD - myD) * 8;
            }
        }
        Bitboard n = b.pieces(PieceType::KNIGHT, Color::BLACK);
        while (n) {
            int sq = n.pop(), f = sq % 8, r = sq / 8, idx = sq ^ 56; phase += 1;
            int mob = attacks::knight(Square(sq)).count() * 4;
            int out = (r >= 2 && r <= 4 && pawnDefended(b, sq, Color::BLACK)) ? 26 : 0;
            if (pawnDefended(b, sq, Color::WHITE)) out -= 40;
            mgB += mg_val[1] + mg_n[idx] + mob + out; egB += eg_val[1] + eg_n[idx] + mob + out;
            if (std::abs(f - (wK % 8)) <= 2 && std::abs(r - (wK / 8)) <= 2) bAtt += 2;
        }
        Bitboard bi = b.pieces(PieceType::BISHOP, Color::BLACK);
        while (bi) {
            int sq = bi.pop(), f = sq % 8, r = sq / 8, idx = sq ^ 56; phase += 1;
            int mob = attacks::bishop(Square(sq), occ).count() * 3 - (pawnDefended(b, sq, Color::WHITE) ? 40 : 0);
            mgB += mg_val[2] + mg_b[idx] + mob; egB += eg_val[2] + eg_b[idx] + mob + 8;
            if (std::abs(f - (wK % 8)) <= 3 && std::abs(r - (wK / 8)) <= 3) bAtt += 2;
        }
        Bitboard rk = b.pieces(PieceType::ROOK, Color::BLACK);
        while (rk) {
            int sq = rk.pop(), f = sq % 8, r = sq / 8, idx = sq ^ 56; phase += 2;
            int fileBon = (bPF[f] == 0) ? ((wPF[f] == 0) ? 26 : 13) : 0;
            int mob = attacks::rook(Square(sq), occ).count() * 2 + (r == 1 ? 30 : 0) + fileBon;
            mgB += mg_val[3] + mg_r[idx] + mob; egB += eg_val[3] + eg_r[idx] + mob * 2;
            if (std::abs(f - (wK % 8)) <= 1) bAtt += 3;
        }
        Bitboard q = b.pieces(PieceType::QUEEN, Color::BLACK);
        while (q) {
            int sq = q.pop(), f = sq % 8, r = sq / 8, idx = sq ^ 56; phase += 4;
            int mob = attacks::queen(Square(sq), occ).count();
            mgB += mg_val[4] + mg_q[idx] + mob; egB += eg_val[4] + eg_q[idx] + mob * 3;
            if (std::abs(f - (wK % 8)) <= 3 && std::abs(r - (wK / 8)) <= 3) bAtt += 5;
        }
        int kf = bK % 8, kr = bK / 8, shield = 0, idx = bK ^ 56;
        if (kr >= 6) for (int ff = std::max(0, kf - 1); ff <= std::min(7, kf + 1); ff++) if (bp.check((kr - 1) * 8 + ff)) shield += 15;
        mgB += mg_k[idx] + shield; egB += eg_k[idx];
    };

    evalWhite(); evalBlack();
    for (int f = 0; f < 8; f++) {
        if (wPF[f] > 1) { mgW -= 15; egW -= 24; }
        if (bPF[f] > 1) { mgB -= 15; egB -= 24; }
    }
    mgW += kingDanger[std::min(31, wAtt)] + (wB >= 2 ? 55 : 0);
    mgB += kingDanger[std::min(31, bAtt)] + (bB >= 2 ? 55 : 0);
    egW += (wB >= 2 ? 85 : 0); egB += (bB >= 2 ? 85 : 0);

    int p = std::min(24, phase);
    if (p <= 4) {
        int matDiff = (mgW - mgB);
        if (matDiff > 250) {
            int bCorner = std::abs(3 - (bK % 8)) + std::abs(3 - (bK / 8));
            int kDist = std::abs((wK % 8) - (bK % 8)) + std::abs((wK / 8) - (bK / 8));
            egW += bCorner * 12 + (14 - kDist) * 6;
        } else if (matDiff < -250) {
            int wCorner = std::abs(3 - (wK % 8)) + std::abs(3 - (wK / 8));
            int kDist = std::abs((wK % 8) - (bK % 8)) + std::abs((wK / 8) - (bK / 8));
            egB += wCorner * 12 + (14 - kDist) * 6;
        }
    }

    int score = ((mgW - mgB) * p + (egW - egB) * (24 - p)) / 24;
    return ((b.sideToMove() == Color::WHITE) ? score : -score) + 25;
}

struct SearchWorker {
    Move k1[64], k2[64], cm[64][64];
    int hist[2][64][64], evalStack[64];
    uint64_t nodes = 0;
    SearchWorker() { std::memset(k1, 0, sizeof(k1)); std::memset(k2, 0, sizeof(k2)); std::memset(cm, 0, sizeof(cm)); std::memset(hist, 0, sizeof(hist)); }

    int scoreMove(const Board& b, const Move& m, const Move& ttM, Move prev, int ply) {
        if (m == ttM) return 200000;
        if (b.isCapture(m)) {
            int see = quickSEE(b, m), mvv = 10 * pieceVal(b.at(m.to()).type()) - pieceVal(b.at(m.from()).type());
            return (see >= 0) ? (100000 + mvv) : (20000 + mvv);
        }
        if (m.typeOf() == Move::PROMOTION) return pieceVal(m.promotionType()) + 90000;
        if (ply < 64 && m == k1[ply]) return 80000;
        if (ply < 64 && m == k2[ply]) return 75000;
        if (prev != Move::NO_MOVE && m == cm[prev.from().index()][prev.to().index()]) return 70000;
        return hist[(b.sideToMove() == Color::WHITE) ? 0 : 1][m.from().index()][m.to().index()];
    }

    int qSearch(Board& b, int alpha, int beta) {
        nodes++; if (isTimeUp(nodes)) return 0;
        int pat = evaluate(b); if (pat >= beta) return beta; if (pat > alpha) alpha = pat;
        Movelist moves; movegen::legalmoves<movegen::MoveGenType::CAPTURE>(moves, b);
        std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& c) { return scoreMove(b, a, Move::NO_MOVE, Move::NO_MOVE, 64) > scoreMove(b, c, Move::NO_MOVE, Move::NO_MOVE, 64); });
        for (const auto& m : moves) {
            if (m.typeOf() != Move::PROMOTION && quickSEE(b, m) < -40) continue;
            if (pat + pieceVal(b.at(m.to()).type()) + 130 < alpha && m.typeOf() != Move::PROMOTION) continue;
            b.makeMove(m); int s = -qSearch(b, -beta, -alpha); b.unmakeMove(m);
            if (stopSearch.load(std::memory_order_relaxed)) return 0;
            if (s >= beta) return beta; if (s > alpha) alpha = s;
        }
        return alpha;
    }

    int ab(Board& b, int depth, int alpha, int beta, int ply, bool allowNull, Move prev, Move excluded) {
        nodes++; if (isTimeUp(nodes)) return 0;
        if (ply > 0 && b.isRepetition(1)) return -25;
        bool inCheck = b.inCheck(); if (inCheck && ply < 32) depth++;
        uint64_t h = b.hash(); size_t idx = h % tt.size(); TTEntry e = tt[idx]; Move ttM = Move::NO_MOVE;
        bool isPV = (beta - alpha > 1);
        if (excluded == Move::NO_MOVE && e.hash == h) {
            ttM = e.bestMove;
            if (e.depth >= depth && ply > 0 && !isPV) {
                if (e.flag == TT_EXACT) return e.score;
                if (e.flag == TT_ALPHA && e.score <= alpha) return alpha;
                if (e.flag == TT_BETA && e.score >= beta) return beta;
            }
        }
        if (depth <= 0) return qSearch(b, alpha, beta);
        if (depth >= 4 && ttM == Move::NO_MOVE && excluded == Move::NO_MOVE) depth--;

        int eval = evaluate(b); if (ply < 64) evalStack[ply] = eval;
        bool imp = (!inCheck && ply >= 2 && ply < 64 && eval > evalStack[ply - 2]);

        if (!inCheck && !isPV && excluded == Move::NO_MOVE && depth <= 2 && eval + 280 * depth <= alpha) {
            int qs = qSearch(b, alpha, beta);
            if (qs <= alpha) return qs;
        }
        if (!inCheck && !isPV && excluded == Move::NO_MOVE && ply > 0 && depth <= 5 && eval - (imp ? 80 : 115) * depth >= beta) return eval;
        if (allowNull && !inCheck && !isPV && excluded == Move::NO_MOVE && depth >= 3 && ply > 0 && eval >= beta) {
            int R = 3 + (depth >= 6 ? 1 : 0) + std::min(2, (eval - beta) / 200);
            b.makeNullMove(); int s = -ab(b, depth - R, -beta, -beta + 1, ply + 1, false, Move::NO_MOVE, Move::NO_MOVE); b.unmakeNullMove();
            if (stopSearch.load(std::memory_order_relaxed)) return 0; if (s >= beta) return beta;
        }

        if (!inCheck && !isPV && excluded == Move::NO_MOVE && depth >= 5 && std::abs(beta) < 90000) {
            int rBeta = beta + 180;
            Movelist caps; movegen::legalmoves<movegen::MoveGenType::CAPTURE>(caps, b);
            for (const auto& cmv : caps) {
                if (quickSEE(b, cmv) < rBeta - eval) continue;
                b.makeMove(cmv);
                int s = -ab(b, depth - 4, -rBeta, -rBeta + 1, ply + 1, false, cmv, Move::NO_MOVE);
                b.unmakeMove(cmv);
                if (stopSearch.load(std::memory_order_relaxed)) return 0;
                if (s >= rBeta) return s;
            }
        }

        Movelist moves; movegen::legalmoves(moves, b);
        if (moves.empty()) return inCheck ? (-100000 + ply) : 0;
        std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& c) { return scoreMove(b, a, ttM, prev, ply) > scoreMove(b, c, ttM, prev, ply); });

        int origA = alpha, bestS = -999999, searched = 0; Move bestM = moves.at(0);
        for (const auto& m : moves) {
            if (m == excluded) continue;
            bool cap = b.isCapture(m), promo = (m.typeOf() == Move::PROMOTION);
            if (!inCheck && !isPV && !cap && !promo && ply > 0 && depth <= 4) {
                if (searched >= (2 + depth * depth) / (imp ? 1 : 2) || eval + 110 * depth <= alpha) { searched++; continue; }
            }
            if (!inCheck && !isPV && cap && !promo && depth <= 3 && searched > 0 && quickSEE(b, m) < -75 * depth) { searched++; continue; }

            int ext = 0;
            if (ply > 0 && ply < 32 && depth >= 7 && m == ttM && excluded == Move::NO_MOVE && e.hash == h && e.depth >= depth - 3 && e.flag != TT_ALPHA) {
                int sBeta = e.score - 2 * depth;
                int sVal = ab(b, depth / 2, sBeta - 1, sBeta, ply, false, prev, m);
                if (sVal < sBeta) ext = 1;
            }

            b.makeMove(m); int s;
            if (searched == 0) s = -ab(b, depth - 1 + ext, -beta, -alpha, ply + 1, true, m, Move::NO_MOVE);
            else {
                int r = 0;
                if (searched >= 2 && depth >= 2 && !inCheck && !cap && !promo) {
                    int hScore = hist[(b.sideToMove() == Color::WHITE) ? 0 : 1][m.from().index()][m.to().index()];
                    r = lmrTable[std::min(63, depth)][std::min(63, searched)] + (!imp ? 1 : 0) - (isPV ? 1 : 0) - (hScore / 8000);
                    r = std::min(depth - 2, std::max(0, r));
                }
                s = -ab(b, depth - 1 - r, -alpha - 1, -alpha, ply + 1, true, m, Move::NO_MOVE);
                if (s > alpha && r > 0) s = -ab(b, depth - 1, -alpha - 1, -alpha, ply + 1, true, m, Move::NO_MOVE);
                if (s > alpha && s < beta) s = -ab(b, depth - 1, -beta, -alpha, ply + 1, true, m, Move::NO_MOVE);
            }
            b.unmakeMove(m); searched++;
            if (stopSearch.load(std::memory_order_relaxed)) return 0;
            if (s > bestS) { bestS = s; bestM = m; }
            if (s > alpha) {
                alpha = s;
                if (!cap) { int& hh = hist[(b.sideToMove() == Color::WHITE) ? 0 : 1][m.from().index()][m.to().index()]; hh = std::min(30000, hh + depth * depth); }
            }
            if (alpha >= beta) {
                if (!cap && ply < 64) { k2[ply] = k1[ply]; k1[ply] = m; if (prev != Move::NO_MOVE) cm[prev.from().index()][prev.to().index()] = m; }
                break;
            }
        }
        if (excluded == Move::NO_MOVE) tt[idx] = TTEntry{h, depth, bestS, (bestS <= origA) ? TT_ALPHA : ((bestS >= beta) ? TT_BETA : TT_EXACT), bestM};
        return bestS;
    }

    Move run(Board b, int tid) {
        Movelist moves; movegen::legalmoves(moves, b); Move bestM = moves.at(0); int prevS = 0;
        for (int d = 1 + (tid % 2); d <= 60; d++) {
            int delta = 28, alpha = (d >= 5) ? prevS - delta : -999999, beta = (d >= 5) ? prevS + delta : 999999;
            int s = ab(b, d, alpha, beta, 0, true, Move::NO_MOVE, Move::NO_MOVE);
            while (!stopSearch.load(std::memory_order_relaxed) && (s <= alpha || s >= beta)) {
                delta *= 2; alpha = (delta > 1000) ? -999999 : std::max(-999999, s - delta); beta = (delta > 1000) ? 999999 : std::min(999999, s + delta);
                s = ab(b, d, alpha, beta, 0, true, Move::NO_MOVE, Move::NO_MOVE);
            }
            if (stopSearch.load(std::memory_order_relaxed) && d > 1) break;
            prevS = s; TTEntry re = tt[b.hash() % tt.size()];
            if (re.hash == b.hash() && re.bestMove != Move::NO_MOVE) bestM = re.bestMove;
            if (tid == 0) std::cout << "info depth " << d << " score cp " << s << " nodes " << nodes << "\n" << std::flush;
            if (s > 90000 || s < -90000) break;
        }
        return bestM;
    }
};

Move searchBestMove(Board& b, int timeMs) {
    Move bm = getBookMove(b);
    if (bm != Move::NO_MOVE) { std::cout << "info string book move\n" << std::flush; return bm; }
    startTime = std::chrono::steady_clock::now(); allocatedTimeMs = timeMs; stopSearch.store(false, std::memory_order_relaxed);
    std::vector<std::thread> workers;
    for (int t = 1; t < numThreads; t++) workers.emplace_back([b, t]() { SearchWorker h; h.run(b, t); });
    SearchWorker mw; Move best = mw.run(b, 0);
    stopSearch.store(true, std::memory_order_relaxed);
    for (auto& w : workers) if (w.joinable()) w.join();
    return best;
}

int main() {
    for (int d = 1; d < 64; d++) for (int m = 1; m < 64; m++) lmrTable[d][m] = static_cast<int>(0.75 + std::log(d) * std::log(m) / 2.25);
    resizeTT(128); Board b; std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "uci") {
            std::cout << "id name MobileTourneyEngine v21 Turbo-Speed\nid author You\noption name Hash type spin default 128 min 1 max 4096\noption name Threads type spin default 2 min 1 max 64\noption name OwnBook type check default true\nuciok\n" << std::flush;
        } else if (line == "isready") { std::cout << "readyok\n" << std::flush; }
        else if (line.rfind("setoption", 0) == 0) {
            size_t vp = line.find("value ");
            if (vp != std::string::npos) {
                std::string vs = line.substr(vp + 6);
                if (line.find("name Hash") != std::string::npos) resizeTT(std::stoi(vs));
                else if (line.find("name Threads") != std::string::npos) numThreads = std::max(1, std::min(64, std::stoi(vs)));
                else if (line.find("name OwnBook") != std::string::npos) useOwnBook = (vs.find("true") != std::string::npos);
            }
        } else if (line == "ucinewgame") { b = Board(); gameHistory.clear(); resizeTT(hashSizeMB); }
        else if (line.rfind("position", 0) == 0) {
            gameHistory.clear();
            if (line.find("startpos") != std::string::npos) b = Board();
            else if (line.find("fen ") != std::string::npos) {
                size_t fp = line.find("fen ") + 4, mp = line.find(" moves ");
                b.setFen((mp == std::string::npos) ? line.substr(fp) : line.substr(fp, mp - fp));
            }
            size_t mp = line.find("moves ");
            if (mp != std::string::npos) {
                std::stringstream ss(line.substr(mp + 6)); std::string tok;
                while (ss >> tok) { b.makeMove(uci::uciToMove(b, tok)); gameHistory.push_back(tok); }
            }
        } else if (line.rfind("go", 0) == 0) {
            int ttMs = 1000, wt = -1, bt = -1, wi = 0, bi = 0, mt = -1;
            std::stringstream ss(line); std::string tok;
            while (ss >> tok) {
                if (tok == "wtime") ss >> wt; else if (tok == "btime") ss >> bt;
                else if (tok == "winc") ss >> wi; else if (tok == "binc") ss >> bi; else if (tok == "movetime") ss >> mt;
            }
            if (mt != -1) ttMs = std::max(15, mt - 120);
            else if (b.sideToMove() == Color::WHITE && wt != -1) ttMs = (wt < 10000) ? ((wt / 35) + (wi / 2)) : ((wt / 22) + (wi * 3 / 4));
            else if (b.sideToMove() == Color::BLACK && bt != -1) ttMs = (bt < 10000) ? ((bt / 35) + (bi / 2)) : ((bt / 22) + (bi * 3 / 4));
            ttMs = std::max(25, std::min(30000, ttMs));
            Move res = searchBestMove(b, ttMs);
            std::cout << "bestmove " << uci::moveToUci(res) << "\n" << std::flush;
        } else if (line == "stop") stopSearch.store(true, std::memory_order_relaxed);
        else if (line == "quit") break;
    }
    return 0;
}
