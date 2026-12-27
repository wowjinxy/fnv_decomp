#pragma once

class NiBinaryStream;

namespace FnvTga {
// Input storage is shared with the row decoder. The palette is RGBA.
void ReadPalette(NiBinaryStream* stream, unsigned short pixelCount, unsigned char bitsPerPixel,
                 unsigned& inputCapacity, unsigned char*& inputBuffer,
                 unsigned& outputCapacity, unsigned char*& outputBuffer);
}
