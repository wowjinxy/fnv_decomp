#pragma once

// 004A4040: present start menu with flag 1. Not 007D6E60 (011A0294).
bool __cdecl IsStartMenuFlag1Set();

// 0070EDF0: a menu must exist, and flag 1 must be clear.
bool __cdecl StartMenu_MainMenuIsActive();
