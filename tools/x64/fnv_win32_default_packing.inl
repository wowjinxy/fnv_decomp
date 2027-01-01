#include <cstring>

// 00E78560. Each original local view is read-only with respect to the
// parameter record. Copy the representation, not the pointed-to buffers.
namespace FnvPacking {
template<class R, class View>
static unsigned Invoke(Parameters& p, R (__cdecl *function)(View*))
{
    static_assert(sizeof(View) == sizeof(Parameters) && sizeof(R) == 4);
    View view;
    std::memcpy(&view, &p, sizeof(view));
    return static_cast<unsigned>(function(&view));
}
template<class Fn, Fn Function> static unsigned __cdecl Pack(Parameters& p)
{
    return Invoke(p, Function);
}

// E7CD40: xor eax,eax; ret. A registered zero-byte result, not a null slot.
static unsigned __cdecl NoData(Parameters&) { return 0; }

#define FNV_PACK(fn) Pack<decltype(&fn), &fn>
static Converter Select(unsigned type, unsigned input)
{
    if (!input)
        return NoData;
    if (input > 32)
        return nullptr;
    const unsigned group = (input - 1) / 4;
    if (type < 4) {
        if (group == 0) {
            if (input - 1 == type)
                return FNV_PACK(NiD3DShaderDeclaration_Pack_FloatToFloat);
            return input - 1 < type ? FNV_PACK(NiD3DShaderDeclaration_Pack_Float_ExtraOutsToZero) : FNV_PACK(NiD3DShaderDeclaration_Pack_Float_DropIns);
        }
        constexpr Converter floats[] = {
            FNV_PACK(DecodeVertexData), FNV_PACK(NiD3DShaderDeclaration_Pack_UnsignedLongToFloat), FNV_PACK(ConvertNormalizedShortsToFloats), FNV_PACK(NiD3DShaderDeclaration_Pack_UnsignedShortToFloat),
            FNV_PACK(ConvertByteFloatStream), FNV_PACK(NormalizeVertexStream), FNV_PACK(NiD3DShaderDeclaration_Pack_Float_ExtraOutsToZero)
        };
        return floats[group - 1];
    }
    if (type == 4) {
        switch (input) {
        case 3: case 4: case 29: case 30: case 31: case 32:
            return FNV_PACK(NiD3DShaderDeclaration_Pack_FloatToUByteColor);
        case 5: case 9:
            return FNV_PACK(NiD3DShaderDeclaration_Pack_UnsignedLongToUByteColor);
        case 16:
            return FNV_PACK(PackVertexColors);
        case 20:
            return FNV_PACK(NiD3DShaderDeclaration_Pack_UnsignedShortToUByteColor);
        case 21: case 22: case 23: case 24:
            return FNV_PACK(NiD3DShaderDeclaration_Pack_ByteToUByteColor);
        case 25: case 26: case 27: case 28:
            return FNV_PACK(ConvertColorStream);
        default:
            return NoData;
        }
    }
    if (type == 5) {
        constexpr Converter bytes[] = {
            FNV_PACK(NiD3DShaderDeclaration_Pack_FloatToUnsignedByte), FNV_PACK(NiD3DShaderDeclaration_Pack_LongToUnsignedByte), FNV_PACK(PackByteElements), FNV_PACK(NiD3DShaderDeclaration_Pack_ShortToUnsignedByte),
            FNV_PACK(CopyStreamElements), FNV_PACK(CopyIndexedRows), FNV_PACK(NiD3DShaderDeclaration_Pack_UnsignedByteToUnsignedByte), NoData
        };
        return bytes[group];
    }
    if (type == 6 || type == 7) {
        constexpr Converter shorts[] = {
            FNV_PACK(NiD3DShaderDeclaration_Pack_FloatToShort), FNV_PACK(ConvertVertexComponents), FNV_PACK(CopyVertexStream), FNV_PACK(CopyPackedVerts),
            FNV_PACK(PackShortVertexData), FNV_PACK(NiD3DShaderDeclaration_Pack_ByteToShort), FNV_PACK(ConvertVertexFormat), NoData
        };
        return shorts[group];
    }
    return nullptr;
}
#undef FNV_PACK
}

void __cdecl NiD3DShaderDeclaration_SetDefaultPackingFunction(unsigned type, unsigned input)
{
    if (auto pack = FnvPacking::Select(type, input))
        FnvPacking::Store(type, input, pack);
}
