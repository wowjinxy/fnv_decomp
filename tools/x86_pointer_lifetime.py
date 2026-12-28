"""Keep the mapped Gamebryo lifetime helpers as ordinary template instantiations."""
from x86_curve_owners import definition
from x86_doors import edit

MOVER = 'src/fallout/ai/movement/actormover.cpp'
SHADER = 'src/gamebryo2.2/corelibs/nimain/nishader.cpp'
GRASS = 'src/bsshader/tallgrassgroup.cpp'


def pointer_lifetime(text, path):
    if path == 'include/NiPointer.h':
        # These two units own mapped instantiations, not specializations.
        # Don't enable any of the other operators in their local type views.
        for signature, flag in (
                ('template <class T> inline NiPointer<T>::~NiPointer()', 'DTOR'),
                ('template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)', 'ASSIGN')):
            body = definition(text, signature)
            text = edit(text, body, '#endif\n#if defined(FNV64_NIPOINTER_INLINE_BODIES) || defined(FNV_X86_POINTER_' +
                        flag + ')\n' + body + '\n#endif\n#ifdef FNV64_NIPOINTER_INLINE_BODIES')
    elif path in ('src/gamebryo2.2/corelibs/nimain/niparticlemeshesdata.cpp',
                  'src/gamebryo2.2/corelibs/niparticle/nimeshpsysdata.cpp'):
        body = definition(text, 'template <> inline NiPointer<NiNode>::~NiPointer()')
        if body.split('{', 1)[1].split() != ['if', '(m_pObject', '!=', '0)', 'm_pObject->DecRefCount();', '}']:
            raise ValueError('Unexpected node destructor: ' + path)
        text = '#define FNV_X86_POINTER_DTOR\n' + edit(text, body, '')
    elif path == 'src/bscore/bssimplelist.cpp':
        text = edit(text, 'template <> NiPointer<NiNode>::~NiPointer();',
                    'extern template NiPointer<NiNode>::~NiPointer();')
    elif path == 'src/gamebryo2.2/corelibs/nimain/nigeometry.cpp':
        text = edit(text, 'template <> NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);',
                    'extern template NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);')
    elif path == MOVER:
        # 0045CEC0: null test then 00401970; no clearing store in the destructor.
        body = definition(text, 'template <> NiPointer<NiNode>::~NiPointer()')
        # The mover also borrows opaque pathing types. Keep their existing
        # external destructors; only instantiate the mapped node lifetime here.
        text = '#define FNV_X86_POINTER_DTOR\n' + edit(text, body, 'template NiPointer<NiNode>::~NiPointer();')
        text = edit(text, 'template <> class NiPointer<void>;', '''template <> class NiPointer<void>;
class BSPortalGraph;
extern template NiPointer<BSPortalGraph>::~NiPointer();
extern template NiPointer<ActorPathingMessageQueue>::~NiPointer();
extern template NiPointer<PathingRequest>::~NiPointer();''')
    elif path == SHADER:
        # 0066B0D0: identity test, release old, store, acquire new, return this.
        body = definition(text, 'template <>\nNiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject* object)')
        text = '#define FNV_X86_POINTER_ASSIGN\n' + edit(text, body,
            'template NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);')
    elif path == GRASS:
        # BD8FEA..BD9062 only clears these four fields. The partial operator
        # omitted acquisition and must never be selected for non-null inputs.
        body = definition(text, 'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pObject)')
        text = edit(text, body, '''static void ClearGrassReference(NiPointer<NiAVObject>& slot)
{
    if (slot.m_pObject)
    {
        slot.m_pObject->DecRefCount();
        slot.m_pObject = nullptr;
    }
}''')
        for name in ('m_pReferencedObject', 'm_spNode', 'm_spUnk0C', 'm_spUnk08'):
            text = edit(text, '    ' + name + ' = 0;', '    ClearGrassReference(' + name + ');')
    return text
