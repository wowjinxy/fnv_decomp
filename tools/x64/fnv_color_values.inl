// 011A9B7C: initialized .data. 011F4998: zero-filled .data, copied by
// 00F415D0. Both must be available before any CRT initialization code.
static_assert(sizeof(NiColor) == 12);
static_assert(offsetof(NiColor, g) == 4 && offsetof(NiColor, b) == 8);
NiColor DAT_011a9b7c(1.0f, 1.0f, 1.0f);
NiColor DAT_011f4998(0.0f, 0.0f, 0.0f);
