#pragma once

// 004DAEB6..004DAF05: format support, reflection target and filter capability.
extern bool DAT_011f941f, DAT_011f9420;
extern unsigned int DAT_011ad810, DAT_011ad814, DAT_011ad818; // samples, width, height

extern unsigned char DAT_011f9440; // clear image-space targets
extern unsigned char DAT_011f94a8; // resolvable depth
extern char DAT_011f94a9;          // full-screen motion blur
extern bool DAT_011f91a3;          // allow 2.0 hair shader
extern bool DAT_011f94b4;          // threaded rendering
extern unsigned char DAT_011f9488, DAT_011f9489; // package flag and adjacent reset byte
extern unsigned char DAT_011f9425; // LOD noise anisotropic filtering
extern float DAT_011f9428;         // LOD noise mip bias

extern unsigned char DAT_011c70ea; // post-pixel blend support
extern unsigned int DAT_0126efc4, DAT_0126efc8; // skipped and minimum mip levels
extern unsigned short DAT_011ad830; // square shadow target size, not a DWORD
extern char DAT_011ad832;           // water target blend support
extern float DAT_011ad834, DAT_011ad838, DAT_011ad83c; // shadow fade, land fade, gamma
extern unsigned int DAT_011f91b0;  // shadow mode
extern int DAT_011f9490;           // selected multisampling at renderer init
