#pragma once

// 00B4F710 selects shader capabilities after 00B54280 resets the flags.
extern unsigned char DAT_011f94a4; // both shader versions >= 3
extern unsigned char DAT_011f94a6; // high instruction limit on recognized hardware
extern int DAT_011f94b8;           // vendor (004DC0B0)
extern unsigned char DAT_011f91a4; // enabled image-space effects (008709F0)
extern unsigned char DAT_011ad80e; // depth path, separate from the INI setting
extern unsigned int DAT_011ad870;  // render-target format
