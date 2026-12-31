// PC 0048CEE0: +4 is a BSString, not TESActorBaseData.
static_assert(sizeof(TESModel) == 0x18 && offsetof(TESModel, m_kModelFilePath) == 4);
static_assert(sizeof(TESModelTextureSwap) == 0x20);
static_assert(offsetof(TESBipedModelForm, groundModel) == 0x4c);
static_assert(offsetof(TESObjectWEAP, data) == 0xf4);
static_assert(offsetof(TESObjectWEAP, WorldModel) == 0x200);
static_assert(offsetof(TESObjectWEAP, WorldModelMod1) == 0x270);
static_assert(offsetof(TESObjectWEAP, WorldModelMod2) == 0x290);
static_assert(offsetof(TESObjectWEAP, WorldModelMod3) == 0x2b0);
static_assert(offsetof(TESObjectWEAP, WorldModelMod12) == 0x2d0);
static_assert(offsetof(TESObjectWEAP, WorldModelMod13) == 0x2f0);
static_assert(offsetof(TESObjectWEAP, WorldModelMod23) == 0x310);
static_assert(offsetof(TESObjectWEAP, WorldModelMod123) == 0x330);

// @fnv 0x0048cee0
unsigned TESModel::GetModelLength() const { return m_kModelFilePath.Length(); }
unsigned TESModel::GetModelLength() { return static_cast<const TESModel*>(this)->GetModelLength(); }

// @fnv 0x00481110
TESModelTextureSwap* TESBipedModelForm::GetWorldModel(int sex)
{
    if (!groundModel[sex].GetModelLength() && sex == 1)
        sex = 0;
    return &groundModel[sex];
}

TESModel* TESBipedModelForm::GetWeaponModel(SEX sex)
{
    return GetWorldModel(static_cast<int>(sex));
}

// @fnv 0x00522d80
TESModel* TESObjectWEAP::GetWeaponModel()
{
    return *static_cast<TESModel*>(&WorldModel)->GetModelFilePath() ? &WorldModel : static_cast<TESModel*>(this);
}

// @fnv 0x00522df0
TESModel* TESObjectWEAP::GetModTESModel(unsigned char flags, bool noWorld)
{
    if (!static_cast<const TESObjectWEAP*>(this)->GetWeaponType() && !noWorld)
        return GetWeaponModel();

    TESModel* selected = nullptr;
    switch (flags & 7) {
    case 1: selected = &WorldModelMod1; break;
    case 2: selected = &WorldModelMod2; break;
    case 3: selected = &WorldModelMod12; break;
    case 4: selected = &WorldModelMod3; break;
    case 5: selected = &WorldModelMod13; break;
    case 6: selected = &WorldModelMod23; break;
    case 7: selected = &WorldModelMod123; break;
    }
    if (selected && *selected->GetModelFilePath() && GetFormID() != 0x1735d4)
        return selected;
    return static_cast<TESModel*>(this);
}
