// PC InterfaceManager, 007151B0. The two positions are not interchangeable:
// the scene node uses centered logical coordinates, the target uses pixels.
static_assert(offsetof(InterfaceManager, uiCurrentMode) == 0x0c);
static_assert(offsetof(InterfaceManager, pCursor) == 0x28);
static_assert(offsetof(InterfaceManager, kCursorPos02C) == 0x2c);
static_assert(offsetof(InterfaceManager, kCursorPos038) == 0x38);
static_assert(offsetof(InterfaceManager, byte07D) == 0x7d);
static_assert(offsetof(InterfaceManager, bHasMouseMoved) == 0xed);

// @fnv 0x007151b0
void InterfaceManager::SetCursorPos(float x, float y)
{
    // 011D8C7C: cached before applying depth; shared across UI instances.
    static NiPoint3 last;
    constexpr double depthScale = static_cast<double>(-0.008f); // 0106F290
    auto& local = kCursorPos02C;
    auto& target = kCursorPos038;

    local = pCursor->GetModel_0056c7f0()->NiAVObject::GetTranslate_0043c490();
    local.x = static_cast<double>(GetScreenWidth()) * x - GetScreenWidth() / 2.0;
    local.z = static_cast<double>(GetScreenHeight()) * -y + GetScreenHeight() / 2.0;
    pCursor->GetModel_0056c7f0()->NiAVObject::NiAVObject_SetTranslate(local);
    NiUpdateData data(0.0f, false, false);
    pCursor->GetModel_0056c7f0()->NiAVObject::Update(data);

    NiPoint3 current;
    current.x = (local.x + 3.0) * (static_cast<double>(GetRealScreenWidth()) / GetScreenWidth())
                + GetRealScreenWidth() / 2.0;
    current.y = 0.0f;
    current.z = GetRealScreenHeight() / 2.0
                - local.z * (static_cast<double>(GetRealScreenHeight()) / GetScreenHeight());

    // 00439090 negates the component-wise equality at 004390C0.
    if (current != last)
    {
        last = current;
        current.y = pCursor->GetFloat(0xfad) * depthScale;
        target = current;
        if (!InterfaceManager_Has360Controller() || byte07D)
        {
            bHasMouseMoved = true;
            if (static_cast<unsigned char>(uiCurrentMode) == 2)
            {
                pCursor->GetModel_0056c7f0()->NiAVObject::SetAppCulled(false);
                pCursor->Set(0xfa3, 1);
            }
        }
    }

    // A different input path may have replaced the target since the last call.
    if (target.x != current.x || target.z != current.z)
    {
        bHasMouseMoved = true;
        target.x = static_cast<double>(GetRealScreenWidth()) / GetScreenWidth() * target.x
                   + GetRealScreenWidth() / 2.0;
        target.y = pCursor->GetFloat(0xfad) * depthScale;
        target.z = GetRealScreenHeight() / 2.0
                   - static_cast<double>(GetRealScreenHeight()) / GetScreenHeight() * target.z;
    }
}
