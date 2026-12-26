// The PC calls four distinct aligned copy routines. Input widths are
// measured in floats, not bytes; neither copy path owns the source.
static_assert(sizeof(FUN_00c6cd00_cls) == 48 && sizeof(S48) == 48);
static_assert(sizeof(DC3710Transform) == 64 && sizeof(hkMatrix4) == 64);

static void copyMatrix3(void* dst, const void* src)
{
    static_cast<FUN_00c6cd00_cls*>(dst)->CopyThreeVectors(static_cast<const FUN_00c6cd00_cls*>(src));
}

static void copyRotationColumns(void* dst, const void* src)
{
    static_cast<S48*>(dst)->CopyFromFloatArray(static_cast<const float*>(src));
}

static void copyMatrix4(void* dst, const void* src)
{
    static_cast<DC3710Transform*>(dst)->InitializeFields_00dc3710(*static_cast<const DC3710Transform*>(src));
}

static void copyTransform(void* dst, const void* src)
{
    AssignMatrix(static_cast<hkMatrix4*>(dst), nullptr, *static_cast<const hkMatrix4*>(src));
}
