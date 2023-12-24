#pragma once

enum CColor {
    WHITE,
    BLACK,
    COLOR_LIMIT
};

enum CFile {
    FILE_A,
    FILE_B,
    FILE_C,
    FILE_D,
    FILE_E,
    FILE_F,
    FILE_G,
    FILE_H,
    FILE_LIMIT
};

enum CRank {
    RANK_1,
    RANK_2,
    RANK_3,
    RANK_4,
    RANK_5,
    RANK_6,
    RANK_7,
    RANK_8,
    RANK_LIMIT
};

extern const unsigned long long kFileMask[];
extern const unsigned long long kRankMask[];
extern const unsigned long long kDiagonalMask[];
extern const unsigned long long kAntiDiagonalMask[];

constexpr CRank relativeRank(bool side, unsigned rank) {
    return side ? static_cast<CRank>(RANK_8 - rank) : static_cast<CRank>(rank);
}

enum CSqrValues : unsigned {
    a1, b1, c1, d1, e1, f1, g1, h1,
    a2, b2, c2, d2, e2, f2, g2, h2,
    a3, b3, c3, d3, e3, f3, g3, h3,
    a4, b4, c4, d4, e4, f4, g4, h4,
    a5, b5, c5, d5, e5, f5, g5, h5,
    a6, b6, c6, d6, e6, f6, g6, h6,
    a7, b7, c7, d7, e7, f7, g7, h7,
    a8, b8, c8, d8, e8, f8, g8, h8, SQUARE_LIMIT, NULL_SQUARE = 64
};

extern const char* SQ2STR[65];

// looks dumb but its the best fit??
enum Pieces : unsigned {
    EMPTY_SQUARES = 0, NO_PIECE = 0,
    wPAWN = 1, wKNIGHT, wBISHOP, wROOK, wQUEEN, wKING,
    wPIECES = 7,
    bPAWN, bKNIGHT, bBISHOP, bROOK, bQUEEN, bKING,
    bPIECES,
    OCCUPIED, 
    PIECE_LIMIT
};