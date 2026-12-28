#pragma once
class hkpCollidable;

// D083E0: stdcall, one collidable argument. Callers consume AX.
unsigned short __stdcall hkpAabbTreeWorldManager_getNodeIdx(const hkpCollidable* collidable);
