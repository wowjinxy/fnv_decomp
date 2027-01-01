#pragma once

// B4F9A0: 35 non-owning visits, one per populated shader cache slot.
// The interior transition (453F6A) and shadow switch (564A71) share it.
class B4F9A0ShaderManager
{
  public:
    static void ClearAllCachedStates();
};

void BSShaderManager_Reinitialize();
