#pragma once
class hkpWorld;
class hkpWorldCinfo;
namespace FnvWorld {
hkpWorldCinfo* createGameConfig();
void copyConfiguration(hkpWorld*, hkpWorldCinfo*);
}
