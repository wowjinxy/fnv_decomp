// 0058B680..0058B765. The array owns its storage, not the forms.
static_assert(offsetof(BGSCameraPath, pChildPaths) == 0x2C);
static_assert(offsetof(BGSCameraPath, pParentPath) == 0x30);
static_assert(offsetof(BGSCameraPath, pPrevPath) == 0x34);

BGSCameraPath* BGSCameraPath::GetParentPath()
{
    return pParentPath;
}

unsigned BGSCameraPath::GetIndexForChild(BGSCameraPath* child)
{
    return pChildPaths ? pChildPaths->GetIndexOfForm(child) : ~0u;
}

void BGSCameraPath::RemoveChildAtIndex(unsigned index)
{
    if (!pChildPaths)
        return;
    // Both probes use unsigned arithmetic, even at zero and the not-found index.
    auto* next = GetCameraPathAt(index + 1);
    auto* previous = GetCameraPathAt(index - 1);
    if (next)
        next->pPrevPath = previous;
    pChildPaths->RemoveAt(index);
    pChildPaths->Compact();
}

void BGSCameraPath::RemoveChild(BGSCameraPath* child)
{
    if (child && pChildPaths)
        RemoveChildAtIndex(GetIndexForChild(child));
}
