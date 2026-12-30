"""Win32 FaceGen manager constructor loop, dimensions and native vector storage."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_face_dimensions import MANAGER


def run():
    manager = source(MANAGER)
    declarations = source('include/BSFaceGenManager.h')
    begin = manager.index('    for (unsigned int i = 0;', manager.index('FUN_00aade20* pctl = 0;'))
    end = manager.index('    m_pModelCache = 0;', begin)
    check('face_dimensions', r'''
#include <cassert>
#include <stdexcept>
#include "fnv_win32_tree_vectors.inl"
#include "fnv_win32_face_control.inl"
#include "FaceGenMatrix.h"
namespace fnv_0065f640 { void ThrowVectorTooLong() { throw std::length_error("vector too long"); } }
''' + declarations[declarations.index('struct FaceGenCoordinates\n'):declarations.index('struct FaceGenModels\n')] + r'''
struct BSFaceGenManager {
    FaceGenSam m_kSam;
    FaceGenCtls m_kCtls;
    static void InitializeFaceGenCoordinates(FaceGenCoordinates*);
    void initializeGrid();
};
#include "fnv_win32_face_dimensions.inl"
FaceGenSam::FaceGenSam() : coords{} {}
FaceGenSam::~FaceGenSam() {
    for (auto& row : coords) for (auto& m : row) ::operator delete(m.first);
}
FaceGenCtls::FaceGenCtls() : ctl{} {}
FaceGenCtls::~FaceGenCtls() {}
template<> FaceGenMatrix<float>::FaceGenMatrix() : vectorHeader{}, m_pFirst(nullptr),
    m_pLast(nullptr), m_pEnd(nullptr), m_uiRowCount(0), m_uiColumnCount(0) {}
template<> FaceGenMatrix<float>::~FaceGenMatrix() { ::operator delete(m_pFirst); }
void BSFaceGenManager::initializeGrid() {
    FUN_00aade20* pctl;
''' + manager[begin:end] + '}\n' + method(manager, 'void BSFaceGenManager::InitializeFaceGenCoordinates(') + r'''
int main() {
    FUN_00aade20 a[2];
    a[0].resize(3, 7);
    a[1].resize(2, 9);
    BSFaceGenManager mgr{};
    auto& v = mgr.m_kCtls.ctl[1][0];
    v.first = a;
    v.limit = v.last = a + 2;
    assert(v.size() == 2 && v.GetElementPointerChecked(1) == &a[1]);
    mgr.initializeGrid();
    auto& target = mgr.m_kSam.coords[1][0];
    assert(target.rows == 7 && target.columns == 3 && target.last == target.first + 21);
    assert(!mgr.m_kSam.coords[0][1].first && !mgr.m_kSam.coords[1][1].first);
    float* saved = target.first;
    saved[2] = 1.0f;
    v.last = v.first;
    mgr.initializeGrid();
    assert(!target.rows && !target.columns && target.first == saved && target.last == saved);
    v.last = v.limit;
    mgr.initializeGrid();
    assert(target.first == saved && target.first[2] == 0);
    FaceGenCoord coordinates[3];
    BSFaceGenManager::InitializeFaceGenCoordinates(nullptr);
    BSFaceGenManager::InitializeFaceGenCoordinates(reinterpret_cast<FaceGenCoordinates*>(coordinates));
    for (int i = 0; i < 3; ++i) {
        const auto& m = coordinates[i];
        assert(m.Rows() == (i == 1 ? 30 : 50) && m.Columns() == 1);
        assert(m.m_pLast == m.m_pFirst + m.Rows());
        for (auto f = m.m_pFirst; f != m.m_pLast; ++f) assert(*f == 0);
    }
    coordinates[0].m_pFirst[3] = 2;
    coordinates[0].SetDimensions(12, 5);
    assert(coordinates[0].Rows() == 12 && coordinates[0].Columns() == 5);
    assert(coordinates[0].m_pFirst[3] == 2 && !coordinates[0].m_pFirst[59]);
}
''', headers=['include/FaceGenMatrix.h'])


if __name__ == '__main__':
    run()
