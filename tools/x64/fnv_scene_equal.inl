// PC 00A5C820 / 00A5A260 / 00A5E600. Included only by the Win32 scene provider.
static_assert(offsetof(NiObjectNET, m_spControllers) == 0x0c);
static_assert(offsetof(NiObjectNET, m_ppkExtra) == 0x10);
static_assert(offsetof(NiObjectNET, m_usExtraDataSize) == 0x14);
static_assert(offsetof(NiTimeController, m_spNext) == 0x30);
static_assert(offsetof(NiAVObject, m_spCollisionObject) == 0x1c);
static_assert(offsetof(NiAVObject, m_kPropertyList) == 0x24);
static_assert(offsetof(NiAVObject, m_uFlags) == 0x30);
static_assert(offsetof(NiAVObject, m_kLocal) == 0x34);
static_assert(offsetof(NiNode, m_kChildren) == 0x9c);

namespace {
// The two temporary arrays grow by one (00A5B790) and survive the
// controller checks. The first selected index can be zero: compare
// the used length, not the number of nonzero elements.
struct ExtraIndices {
    unsigned short* values = nullptr;
    unsigned short size = 0;

    explicit ExtraIndices(const NiObjectNET& owner)
    {
        for (unsigned short i = 0; i < owner.m_usExtraDataSize; ++i) {
            if (!owner.m_ppkExtra[i]->IsGeometryController())
                continue;
            auto* grown = static_cast<unsigned short*>(_NiMalloc_00aa1070((size + 1) * sizeof(*values)));
            if (size)
                std::copy_n(values, size, grown);
            _NiFree_00aa10f0(values);
            values = grown;
            values[size++] = i;
        }
    }
    ExtraIndices(const ExtraIndices&) = delete;
    ExtraIndices& operator=(const ExtraIndices&) = delete;
    ~ExtraIndices() { _NiFree_00aa10f0(values); }
};

unsigned ControllerCount(const NiTimeController* head)
{
    unsigned count = 0;
    for (; head; head = head->m_spNext.m_pObject)
        ++count;
    return count;
}

bool EqualLinks(NiObject* left, NiObject* right)
{
    return left ? (right && left->IsEqual(right)) : !right;
}
}

bool NiObjectNET::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    auto* object = static_cast<NiObjectNET*>(other);
    if (m_kName.m_kHandle != object->m_kName.m_kHandle)
        return false;
    ExtraIndices left(*this), right(*object);
    if (left.size != right.size)
        return false;
    for (unsigned i = 0; i < left.size; ++i)
        if (!m_ppkExtra[left.values[i]]->IsEqual(object->m_ppkExtra[right.values[i]]))
            return false;
    auto* a = m_spControllers;
    auto* b = object->m_spControllers;
    if (ControllerCount(a) != ControllerCount(b))
        return false;
    while (a) {
        if (!a->IsEqual(b))
            return false;
        a = a->m_spNext.m_pObject;
        b = b->m_spNext.m_pObject;
    }
    return true;
}

bool NiAVObject::IsEqual(NiObject* other) const
{
    if (!NiObjectNET::IsEqual(other))
        return false;
    auto* object = static_cast<NiAVObject*>(other);
    if ((m_uFlags ^ object->m_uFlags) & 1)
        return false;
    // 00A86C30: compare rotation, translation, then scale; not world space.
    const auto& rhs = object->m_kLocal;
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned col = 0; col < 3; ++col)
            if (m_kLocal.m_Rotate.m_pEntry[row][col] != rhs.m_Rotate.m_pEntry[row][col])
                return false;
    if (m_kLocal.m_Translate.x != rhs.m_Translate.x || m_kLocal.m_Translate.y != rhs.m_Translate.y ||
        m_kLocal.m_Translate.z != rhs.m_Translate.z || m_kLocal.m_fScale != rhs.m_fScale)
        return false;

    const auto count = m_kPropertyList.m_kItemCount.m_uiCount;
    if (count != object->m_kPropertyList.m_kItemCount.m_uiCount)
        return false;
    if (count) {
        auto* a = m_kPropertyList.m_pkHead;
        auto* b = object->m_kPropertyList.m_pkHead;
        while (a) {
            auto* first = a->m_element.m_pObject;
            auto* second = b->m_element.m_pObject;
            a = a->m_pkNext;
            b = b->m_pkNext;
            if (!EqualLinks(first, second))
                return false;
        }
    }
    return EqualLinks(m_spCollisionObject.m_pObject, object->m_spCollisionObject.m_pObject);
}

bool NiNode::IsEqual(NiObject* other) const
{
    if (!NiAVObject::IsEqual(other))
        return false;
    const auto& children = static_cast<NiNode*>(other)->m_kChildren;
    const unsigned size = m_kChildren.m_usSize;
    if (size != children.m_usSize)
        return false;
    for (unsigned i = 0; i < size; ++i)
        if (!EqualLinks(m_kChildren.m_pBase[i].m_pObject, children.m_pBase[i].m_pObject))
            return false;
    return true;
}
