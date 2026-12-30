// PC A38CB0 uses three independent validity markers.
#include "NiViewerStrings.h"

void NiQuatTransform::GetViewerStrings(void* output)
{
    auto& strings = *static_cast<NiViewerStringsArray*>(output);
    AppendViewerString(strings, NiViewerStrings_NiGetViewerString_Title("NiQuatTransform"));
    if (m_kTranslate != -FLT_MAX)
    {
        NiPoint3 translation;
        translation.x = m_kTranslate;
        translation.y = y;
        translation.z = z;
        AppendViewerString(strings, translation.GetViewerString_00a59af0("m_kTranslate"));
    }
    if (qy != -FLT_MAX)
    {
        NiQuaternion rotation(m_kRotate, qy, qz, qw);
        char label[] = "m_kRotate";
        AppendViewerString(strings, rotation.GetViewerString(label));
    }
    if (m_fScale != -FLT_MAX)
        AppendViewerString(strings, NiGetViewerString_00a7d550("m_fScale", m_fScale));
}
