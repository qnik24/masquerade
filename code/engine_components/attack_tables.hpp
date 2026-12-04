#pragma once

#include "engine_components/primitives/bitmap.hpp"

namespace attacks {

Bitmap pawn(u16 square, Color side);
Bitmap knight(u16 square);
Bitmap king(u16 square);
Bitmap rook(u16 square, Bitmap occupancy);
Bitmap bishop(u16 square, Bitmap occupancy);
Bitmap queen(u16 square, Bitmap occupancy);

}
