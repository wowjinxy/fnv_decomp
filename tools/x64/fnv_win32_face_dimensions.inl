#include "fnv_win32_face_control.h"
#include <stdlib.h>

static_assert(sizeof(FaceGenCoord) == 0x20 && offsetof(FaceGenCoord, m_pFirst) == 12 &&
              offsetof(FaceGenCoord, m_pLast) == 16 && offsetof(FaceGenCoord, m_pEnd) == 20 &&
              offsetof(FaceGenCoord, m_uiRowCount) == 24 && offsetof(FaceGenCoord, m_uiColumnCount) == 28);
static_assert(sizeof(FaceGenCoordArr) == 0x20 && offsetof(FaceGenCoordArr, first) == 12 &&
              offsetof(FaceGenCoordArr, rows) == 24 && offsetof(FaceGenCoordArr, columns) == 28);
static_assert(fnv_tree_layout<FaceGenCtlVec>());
static_assert(offsetof(BSFaceGenManager, m_kSam) + offsetof(FaceGenSam, coords) == 8 &&
              offsetof(BSFaceGenManager, m_kCtls) == 0xb8);

// 0060b340 stores the dimensions before resizing the underlying float vector.
template<> void FaceGenMatrix<float>::SetDimensions(unsigned rows, unsigned columns)
{
    m_uiRowCount = rows;
    m_uiColumnCount = columns;
    FnvFace::ResizeFloats(m_pFirst, m_pLast, m_pEnd, rows * columns);
}

void FaceGenCoordArr::resize(unsigned height, unsigned width)
{
    rows = height;
    columns = width;
    FnvFace::ResizeFloats(first, last, limit, rows * columns);
}

// 00657a30 / 00657a50: FanLinCtlS is 60 bytes, not a bare matrix.
unsigned FaceGenCtlVec::size() const
{
    return first ? unsigned(last - first) : 0;
}

FUN_00aade20* FaceGenCtlVec::GetElementPointerChecked(unsigned index)
{
    if (index >= size())
        _invalid_parameter_noinfo();
    return first + index;
}
