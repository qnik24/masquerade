#include "engine_components/primitives/bitmap.hpp"

#include <bit>
#include <cassert>

u16 Bitmap::lsb() const {
    assert(map_ != 0);
    return static_cast<u16>(std::countr_zero(map_));
}

u16 Bitmap::count() const {
    return static_cast<u16>(std::popcount(map_));
}

std::string Bitmap::asStringMap() const {
    std::string stringMap;

    for(short rank = Rank8; rank >= Rank1; --rank) {
        for(short file = FileA; file <= FileH; ++file) {
            if(get(rank * 8 + file))
                stringMap.append("# ");
            else
                stringMap.append(". ");
        }
        stringMap.push_back('\n');
    }

    return stringMap;
}

u64 Bitmap::asU64() const {
    return map_;
}
