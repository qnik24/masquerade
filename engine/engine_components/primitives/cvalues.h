#ifndef CVALUES
#define CVALUES

#include <cstdint>

typedef uint64_t u64;
typedef uint16_t u16;

// LERF representation
enum squares : u16 {
    a1, b1, c1, d1, e1, f1, g1, h1,
    a2, b2, c2, d2, e2, f2, g2, h2,
    a3, b3, c3, d3, e3, f3, g3, h3,
    a4, b4, c4, d4, e4, f4, g4, h4,
    a5, b5, c5, d5, e5, f5, g5, h5,
    a6, b6, c6, d6, e6, f6, g6, h6,
    a7, b7, c7, d7, e7, f7, g7, h7,
    a8, b8, c8, d8, e8, f8, g8, h8, SQUARE_LIMIT, null_square = 64
};

enum files : u16 {
    file_a, file_b, file_c, file_d,
    file_e, file_f, file_g, file_h, FILE_LIMIT
};

enum ranks : u16 {
    rank_1, rank_2, rank_3, rank_4,
    rank_5, rank_6, rank_7, rank_8, RANK_LIMIT
};

enum colors : u16 {
    black, white, occupancy = 2, COLOR_LIMIT = 2
};

enum pieces : u16 {
    pawn, knight, bishop, rook, queen, king, PIECE_LIMIT
};

extern const u64 kFileMask[];
extern const u64 kRankMask[];
extern const u64 kDiagonalMask[];
extern const u64 kAntiDiagonalMask[];

#endif 
