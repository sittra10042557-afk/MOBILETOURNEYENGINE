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

    
