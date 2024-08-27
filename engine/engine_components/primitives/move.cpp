#include "move.hpp"

Move::Move(u16 from, u16 to, u16 flags) {
	data = 0;
	setFrom(from);
	setTo(to);
	setFlags(flags);
}

inline void Move::setFrom(u16 from) {
	data = from;
}

inline void Move::setTo(u16 to) {
	data |= to << 6;
}

inline void Move::setFlags(u16 flags) {
	data |= flags << 12;
}

u16 Move::getFrom() {
	return static_cast<u16>(data & squareMask);
}

u16 Move::getTo() {
	return static_cast<u16>((data >> 6) & squareMask);
}

u16 Move::getFlags() {
	return static_cast<u16>((data >> 12) & squareMask);
}