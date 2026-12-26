"""Give the typed Havok callers a shared AMD64 allocator and TLS router."""

import re

from x64_startup_objects import drop_functions


ROUTER = 'src/havok/common/base/memory/router/hkmemoryrouter.cpp'
BASE_SYSTEM = 'src/havok/common/base/system/hkbasesystem.cpp'
MONITOR = 'src/havok/common/base/monitor/hkmonitorstream.cpp'
REF_OBJECT = 'src/havok/common/base/object/hkreferencedobject.cpp'
REF_VARIANT = 'src/havok/common/base/object/hkreferencedobject_gs_nogs_variant.cpp'
STOPWATCH = 'src/havok/common/base/system/stopwatch/hkstopwatch.cpp'
VISUAL_DEBUGGER = 'src/havok/common/visualize/hkvisualdebugger.cpp'
HAVOK_STREAM = 'src/havok/unplaced/havokstream.cpp'
PHANTOM_VIEWER = 'src/havok/physics/utilities/visualdebugger/viewer/dynamics/hkpphantomdisplayviewer.cpp'
WORLD_OBJECT = 'src/havok/physics/dynamics/world/hkpworldobject.cpp'
ENTITY = 'src/havok/physics/dynamics/entity/hkpentity.cpp'
BUILTIN_TYPES = 'src/havok/common/serialize/util/hkbuiltintyperegistry.cpp'
PROCESS_FACTORY = 'src/havok/common/visualize/hkprocessfactory.cpp'
PROCESS_REGISTRATION = {
    'src/havok/common/visualize/process/hkinspectprocess.cpp': 'Inspect',
    'src/havok/physics/utilities/visualdebugger/viewer/vehicle/hkpvehicleviewer.cpp': 'Vehicle',
    'src/havok/physics/utilities/visualdebugger/viewer/dynamics/hkpconstraintviewer.cpp': 'Constraints',
    'src/havok/physics/utilities/visualdebugger/viewer/utilities/hkpmousepickingviewer.cpp': 'MousePicking',
    'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer.cpp': 'Shapes',
    PHANTOM_VIEWER: 'Phantoms',
}
VEHICLE_VARIANT = 'src/havok/physics/utilities/visualdebugger/viewer/vehicle/hkpvehicleviewer_ehsc_noehsc_variant_rtm_variant.cpp'
SHAPE_VARIANT = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer_gs_ehsc_nogs_noehsc_variant.cpp'
SHAPE_BUILDER = 'src/havok/physics/utilities/visualdebugger/viewer/hkpshapedisplaybuilder_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
RADIUS_BUILDER = ('src/havok/physics/utilities/visualdebugger/viewer/collide/'
                  'hkpconvexradiusbuilder_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp')
SERIALIZE_UTIL = 'src/havok/common/serialize/util/hkserializeutil.cpp'
SERIALIZE_VARIANT = 'src/havok/common/serialize/util/hkserializeutil_ehsc_noehsc_variant.cpp'
SERIALIZE_STAGING = 'src/staging/blk_00d40000_o2.cpp'
INIT_SYSTEM = 'src/gamebryo2.2/corelibs/nimain/nistream.cpp'
QUIT_SYSTEM = 'src/staging/blk_00c60000_o2.cpp'
AI_THREAD = 'src/fallout/ai/ailineartaskthread.cpp'
AI_THREAD_CONSUMERS = {
    'src/fallout/ai/ailineartaskthread_h_unit.cpp',
    'src/fallout/ai/ailineartaskthreadmanager.cpp',
    'src/bsshader/mtrenderingsystem.cpp',
    'src/bsshader/mtrenderingsystem_o2_variant.cpp',
}
CPU_WORKER = 'src/havok/common/base/thread/job/threadpool/cpu/hkcpujobthreadpool.cpp'
GLOBAL_INITS = 'src/generated/global_object_initializers_o2.cpp'
UNITS = {ROUTER, BASE_SYSTEM, INIT_SYSTEM, QUIT_SYSTEM, MONITOR, AI_THREAD, CPU_WORKER, GLOBAL_INITS,
         REF_OBJECT, REF_VARIANT, STOPWATCH, VISUAL_DEBUGGER, HAVOK_STREAM, PHANTOM_VIEWER,
         WORLD_OBJECT, ENTITY, BUILTIN_TYPES, PROCESS_FACTORY, VEHICLE_VARIANT,
         SHAPE_BUILDER, RADIUS_BUILDER, SERIALIZE_UTIL, SERIALIZE_VARIANT, SERIALIZE_STAGING
         } | AI_THREAD_CONSUMERS | set(PROCESS_REGISTRATION)
SHARED_MEMBER = re.compile(
    r'(?m)^[ \t]*(?:__forceinline|inline)[ \t]+'
    r'(?:hkMemoryRouter&[ \t]+(?:__cdecl[ \t]+)?hkMemoryRouter::getInstance\(\)|'
    r'bool[ \t]+hkMemoryAllocator::canAllocTotal\(int \w+\)|'
    r'hkMonitorStream[*&][ \t]*(?:__cdecl[ \t]+)?hkMonitorStream::getInstance(?:Ptr)?\(\))\s*\{'
)
REF_ALLOC = re.compile(
    r'(?m)^[ \t]*(?:__declspec\(nothrow\)[ \t]+)?(?:__forceinline|inline)[ \t]+void[ \t]*\*?[ \t]+(?:__cdecl[ \t]+)?'
    r'hkReferencedObject::operator (?:new|delete)\([^\n;{}]+\)(?:[ \t]+(?:noexcept|throw\(\)))?\s*\{')
LOCAL_PLACEMENT = re.compile(
    r'(?m)^(?:inline|__forceinline) void\* (?:__cdecl )?operator new'
    r'\((?:size_t|unsigned int), void\* \w+\)(?: throw\(\))?\s*\{')
STRING_BODY = re.compile(
    r'(?m)^[ \t]*(?:__declspec\(nothrow\)[ \t]+)?(?:(?:inline|__forceinline)[ \t]+)?'
    r'(?:(?:const char\*|void)[ \t]+)?hkStringPtr::'
    r'(?:hkStringPtr|~hkStringPtr|cString|operator=|printf_00cb0c70)\([^;\n]*\)'
    r'(?:[ \t]+(?:const|throw\(\)))?\s*\{')

_SOLVER_DIR = 'src/havok/physics/constraintsolver/solve/'
_SOLVER_SCALAR_COPY_PARAMETERS = {
    _SOLVER_DIR + 'hkpsolver_gs_nogs_ctx_variant.cpp': ('pResult', 'pLeft', 'pRight'),
    _SOLVER_DIR + 'hkpsolver_gs_nogs_variant.cpp': ('pResult', 'pLeft', 'pRight'),
    _SOLVER_DIR + 'hkpsolver_od_noo2_variant.cpp': ('out', 'a', 'b'),
    _SOLVER_DIR + 'hkpsolver_rtm_variant.cpp': ('pResult', 'pLeft', 'pRight'),
}


def _port_solver_scalar_copies(source, names):
    out, left, right = names
    edits = []
    for address, function, intrinsic in (
        ('0x00c6cce0', 'AddScalarFloat', '_mm_add_ss'),
        ('0x00c6ccc0', 'SubtractScalarFloat', '_mm_sub_ss'),
    ):
        sig = f'extern "C" void __cdecl {function}(LocalM128* {out}, const LocalM128* {left}, const LocalM128* {right})'
        tag = f'\n// @fnv {address}\n'
        original = tag + sig + f'\n{{\n    *{out} = {intrinsic}(*{left}, *{right});\n}}\n'
        if (source.count(original) != 1 or source.count(tag) != 1
                or source.count('\n' + sig + '\n{') != 1):
            raise ValueError(f'Unexpected native duplicate solver scalar leaf: {address} {function}')
        edits.append((source.index(original), original, tag + sig + ';\n'))
    if edits[0][0] >= edits[1][0]:
        raise ValueError('Unexpected order of native duplicate solver scalar leaves')
    for start, before, after in reversed(edits):
        source = source[:start] + after + source[start+len(before):]
    return source



def uses_native_havok(root, path):
    if path in UNITS:
        return True
    if not path.endswith('.cpp'):
        return False
    source = (root / path).read_text(encoding='latin1')
    return bool(SHARED_MEMBER.search(source) or REF_ALLOC.search(source) or STRING_BODY.search(source) or
                re.search(r'#include[^\n]*\b(?:hkStreamWriter|hkFileSystem|hkArrayStreamWriter|hkError|HavokError|hkVtableClassRegistry|hkProcessFactory)\.h"', source))


_MONITOR_ANALYZER_DIR = 'src/havok/common/base/monitor/monitorstreamanalyzer/'
_MONITOR_ANALYZER_VARIANTS = {
    _MONITOR_ANALYZER_DIR + 'hkmonitorstreamanalyzer_ehsc_noehsc_full_variant.cpp',
    _MONITOR_ANALYZER_DIR + 'hkmonitorstreamanalyzer_ehsc_noehsc_variant.cpp',
}
_MONITOR_ANALYZER_LEAVES = (
    ('0x00e0c260', '// src: GAMEBRYO_LIB 0x00e0c260\n',
     'float __cdecl NiMin_00e0c260(float a, float b)', '    return (a < b) ? a : b;\n'),
    ('0x00e0c290', '', 'float MaxFloat(float a, float b)', '    return a > b ? a : b;\n'),
    ('0x00e0c2e0', '', 'unsigned int __fastcall RoundUpToNextPowerOfTwo(unsigned int uiValue)',
     '    uiValue--;\n'
     '    uiValue |= uiValue >> 1;\n'
     '    uiValue |= uiValue >> 2;\n'
     '    uiValue |= uiValue >> 4;\n'
     '    uiValue |= uiValue >> 8;\n'
     '    uiValue |= uiValue >> 16;\n'
     '    return ++uiValue;\n'),
)


def _port_monitor_analyzer_leaves(source):
    """Keep the three proven equivalent native scalar leaves in recipe unit 1796."""
    edits = []
    for address, provenance, signature, body in _MONITOR_ANALYZER_LEAVES:
        anchor = f'\n// @fnv {address}\n{provenance}{signature}'
        original = anchor + '\n{\n' + body + '}\n'
        if (source.count(original) != 1 or source.count('\n' + signature + '\n{') != 1
                or source.count(f'\n// @fnv {address}\n') != 1):
            raise ValueError('Unexpected monitor analyzer leaf definition at ' + address)
        edits.append((source.index(original), original, anchor + ';\n'))
    if not edits[0][0] < edits[1][0] < edits[2][0]:
        raise ValueError('Unexpected order of monitor analyzer leaf definitions')
    for start, original, declaration in reversed(edits):
        source = source[:start] + declaration + source[start+len(original):]
    return source


def port_havok_memory(source, path):
    if path == 'src/havok/common/base/math/vector/hkvector4.cpp':
        start = source.index('namespace fnv_00c7f700 {')
        end = source.index('struct FUN_00c7f750_shell', start)
        source = source[:start] + '#include "fnv_native_havok_rotate.inl"\n' + source[end:]
    if path in _MONITOR_ANALYZER_VARIANTS:
        source = _port_monitor_analyzer_leaves(source)
    source = drop_functions(source, SHARED_MEMBER)
    source = drop_functions(source, REF_ALLOC)
    if 'hkStringPtr::' in source:
        source = drop_functions(source, STRING_BODY)
    if path in _SOLVER_SCALAR_COPY_PARAMETERS:
        # These C-linkage SIMD leaves are byte-for-byte identical in the
        # native variant units; their original owners remain in hkpsolver.cpp.
        source = _port_solver_scalar_copies(source, _SOLVER_SCALAR_COPY_PARAMETERS[path])
    if path in (SERIALIZE_UTIL, SERIALIZE_VARIANT, SERIALIZE_STAGING):
        source = port_compat_serializer(source, path)
    if path in PROCESS_REGISTRATION:
        source = port_process_registration(source, PROCESS_REGISTRATION[path])
    if path in PROCESS_REGISTRATION or path == SHAPE_VARIANT:
        # The native process header pulls in <new>, so use the standard
        # placement overload instead of the matching units' local copy.
        source = drop_functions(source, LOCAL_PLACEMENT)
    if path == PROCESS_FACTORY:
        return '#include "hkProcessFactory.h"\n'
    if path in (SHAPE_BUILDER, RADIUS_BUILDER):
        return port_builder_callbacks(source, path == SHAPE_BUILDER)
    if path == VEHICLE_VARIANT:
        source = source.replace('extern void* DAT_01268fcc;', 'extern int DAT_01268fcc;')
    if path == ROUTER:
        # Remove both owners of the x86 TLS index; the native slot and all
        # verified accessors now live together in fnv_native_havok_memory.
        return drop_functions(source, r'(?m)^void __cdecl SetThreadLocalValue\(void\* apValue\)\s*\{').replace(
            '    return TlsGetValue(g_dwTlsIndex);', '    return hkMemoryRouter::getInstancePtr();').replace(
            '#include <windows.h>', '#include "hkMemoryRouter.h"').replace(
            'extern DWORD g_01268108;\n\n// @fnv 0x00c85730\n', '').replace(
            '// Global TLS slot index used by the thread-local accessor.\nextern DWORD g_dwTlsIndex;\n\n', '')
    if path == BASE_SYSTEM:
        start = source.index('extern "C" unsigned char DAT_01268414;')
        end = source.index('extern "C" void* DAT_011b3dbc;', start)
        source = source[:start] + source[end:]
        start = source.index('extern int hkSingletonInitList;')
        end = source.index('#include <windows.h>', start)
        source = source[:start] + source[end:]
        # Keep the unrelated base-system functions above this point; the
        # native boot, singleton, and file objects replace this tail.
        return source[:source.index('namespace fnv_00cbb9c0 {')]
    if path in (REF_OBJECT, REF_VARIANT):
        source = drop_functions(source, r'(?m)^void __cdecl hkReferencedObject_(?:lockInit|setLockMode|lockAll|unlockAll)\([^;\n]*\)\s*\{')
        if path == REF_OBJECT:
            source = drop_functions(source, r'(?m)^int __cdecl hkReferencedObject_getLockMode\(\)\s*\{')
            source = drop_functions(source, r'(?m)^void hkReferencedObject::(?:add|remove)Reference\(\) const\s*\{')
            source = drop_functions(source, r'(?m)^__declspec\(noinline\) void __fastcall (?:Add|Release)UnserializedReference\(hkReferencedObject\* object\)\s*\{')
            return ('void AddUnserializedReference(class hkReferencedObject*);\n'
                    'void ReleaseUnserializedReference(class hkReferencedObject*);\n' + source)
        return source
    if path == MONITOR:
        # All four functions in this unit are obsolete x86 views of the
        # monitor buffer. Native symbols and storage live in the support TU.
        return '#include "hkMonitorStream.h"\n'
    if path == HAVOK_STREAM:
        return drop_functions(source, r'(?m)^int hkFileSystem::return_1_0\([^\n;]+\)\s*\{')
    if path == STOPWATCH:
        start = source.index('struct FUN_00d60570_t')
        end = source.index('// @fnv 0x00d60550', start)
        return source[:start] + source[end:]
    if path == PHANTOM_VIEWER:
        return port_phantom_registry(source)
    if path == WORLD_OBJECT:
        return port_world_statistics(source)
    if path == ENTITY:
        return port_entity_statistics(source)
    if path == BUILTIN_TYPES:
        # The AMD64 vtable registry ports only the typed callers. Leave
        # integer slots in the old registration system unresolved.
        return drop_functions(source, r'(?m)^unsigned long hkVtableClassRegistry::LookupClassByVtable\([^;\n]*\)\s*\{')
    if path == INIT_SYSTEM:
        start = source.index('class bhkMemoryAllocator : public hkMemoryAllocator')
        end = source.index('void __cdecl HavokErrorReportC68(', start)
        end = source.index('\n', end) + 1
        source = ('#include "fnv_native_havok_base.h"\n#include "fnv_native_havok_memory.h"\n'
                  '#include "fnv_native_havok_system.h"\n#include <stdexcept>\n' + source[:start] + source[end:])
        source = source.replace('extern hkMemorySystem* g_pkMemorySystemC68;\n', '')
        start = source.index('extern char g_acMemorySystemBufferC68[];')
        end = source.index('// Initializes the Havok physics system', start)
        source = source[:start] + source[end:]
        start = source.index('        static bhkMemoryAllocator s_kMallocAllocator;')
        end = source.index('        InitializeSelectionMasks();', start)
        source = source[:start] + '''        auto* pkRouter = FnvHavok::StartMemorySystem();
        if (hkBaseSystemC68::init(pkRouter, HavokErrorReportC68, nullptr) != 0)
        {
            FnvHavok::StopMemorySystem();
            throw std::runtime_error("Could not initialize the Havok base system");
        }

''' + source[end:]
        # 0x00C681B0 is the callback in the PC tasklet vtable at 0x010C3B6C.
        # Its x86 global router table is replaced by native TLS ownership.
        start = source.index('struct Flag\n')
        end = source.index('// @fnv 0x00c681b0', start)
        source = source[:start] + source[end:]
        source = source.replace('!hkBaseSystemC68::isInitialized()', '!FnvHavok::BaseSystemRunning()').replace(
            'hkBaseSystemC68::init(pkRouter, HavokErrorReportC68, nullptr)', 'FnvHavok::StartRetailBaseSystem(pkRouter)')
        return replace_body(source, 'void NiStream_RegisterThread_Thunk()', '''
    FnvHavok::AttachTaskletThread();
''')
    if path == QUIT_SYSTEM:
        return '#include "fnv_native_havok_system.h"\n' + source.replace('''    DAT_012677d4->v02(3);
    DAT_012677d4->v00(0);
    DAT_012677d4 = 0;
    hkMemorySystem_replaceInstance(0);''', '''    FnvHavok::StopMemorySystem();''').replace(
            '    ShutdownIfInitialized();\n    FnvHavok::StopMemorySystem();',
            '    if (ShutdownIfInitialized() == 0)\n        FnvHavok::StopMemorySystem();')
    if path == VISUAL_DEBUGGER:
        source = drop_functions(source, r'(?m)^inline hkBool\* isDebuggerWriterValid\([^;\n]+\) throw\(\)\s*\{')
        return source.replace('extern hkFileSystem* g_pkFileSystemCD1;', 'extern hkFileSystem* DAT_01268364;').replace(
            'g_pkFileSystemCD1->OpenWriter', 'DAT_01268364->OpenWriter').replace(
            '    hkBool writerValid;\n    if (pkWriter && *isDebuggerWriterValid(pkWriter, &writerValid))',
            '    if (pkWriter && pkWriter->isOk())')
    if path == AI_THREAD:
        return port_ai_thread(source)
    if path == 'src/fallout/ai/ailineartaskthread_h_unit.cpp':
        return source.replace('    m_pTaskFunction = apfnTaskFunc;',
                              '    m_pTaskFunction = apfnTaskFunc;\n    m_pTaskMemory = nullptr;')
    if path == CPU_WORKER:
        return port_cpu_worker(source)
    if path == GLOBAL_INITS:
        return source.replace('GlobalObjectO2_00c67fe0 g_01267830;\n',
                              '// AMD64 tasklet routers are created by the owning worker.\n')
    return source


def replace_body(source, signature, body):
    start = source.index(signature + '\n{') + len(signature)
    end = source.index('\n}', start) + len('\n}')
    return source[:start] + '\n{' + body + '}' + source[end:]


def port_phantom_registry(source):
    source = '#include "fnv_native_havok_ref.h"\n' + source
    source = replace_body(source, 'void __thiscall FUN_00d663f0_Class::AppendInt(int value)', '''
    FnvHavok::RegisterShapePhantomType(value);
''')
    source = drop_functions(source, r'(?m)^hkReferencedObject\* __cdecl hkpUserShapePhantomTypeIdentifiercreate\(\)\s*\{')
    return source.replace('DAT_01268fec->m_types.indexOf(type) != -1', 'FnvHavok::HasShapePhantomType(type)')


def port_builder_callbacks(source, shape_display):
    source = '#include "fnv_native_havok_builders.h"\n' + drop_functions(source, LOCAL_PLACEMENT)
    if shape_display:
        start = source.index('struct UserBuilders\n')
        end = source.index('// @fnv 0x00ddfd10', start)
        source = source[:start] + source[end:]
        return source.replace('''        for (int i = 0; i < UserBuilders::GetMonitorStream().m_kBuilderEntries.GetLogicalSize(); ++i)
            if (UserBuilders::GetMonitorStream().m_kBuilderEntries[i].type == shape->getType())
                UserBuilders::GetMonitorStream().m_kBuilderEntries[i].f(shape, transform, displayGeometries, this);''',
                              '''        FnvHavok::DispatchUserBuilders(FnvHavok::UserBuilderKind::ShapeDisplay,
                                         shape->getType(), {shape, &transform, &displayGeometries, this});''')
    start = source.index('struct CallbackEntry\n')
    end = source.index('extern bool* FUN_00ceb8d0(', start)
    source = source[:start] + source[end:]
    return source.replace('''        for (int i = 0; i < DAT_01269ce4->m_iElementCount; ++i)
        {
            CallbackEntry* entry = &DAT_01269ce4->m_data[i];
            if (entry->kind == shape->kind)
                entry->callback(shape, transform, displayGeometries, this);
        }''', '''        FnvHavok::DispatchUserBuilders(FnvHavok::UserBuilderKind::ConvexRadius,
                                         shape->kind, {shape, transform, displayGeometries, this});''')


def port_compat_serializer(source, path):
    source = '#include "fnv_native_havok_compat.h"\n#include <cstdint>\n' + source
    source = source.replace('extern GlobalDispatch* DAT_01269b74;\n', '')
    if path == SERIALIZE_UTIL:
        source = source.replace('''struct LoadError
{
    int status;
    hkStringPtr message;
};''', 'using LoadError = FnvHavok::PackfileLoadError;')
        return source.replace('return ((DeprecatedLoader*)DAT_01269b74)->load(input, format, error);',
                              'return static_cast<Resource*>(FnvHavok::DeprecatedSerialization().LoadOldPackfile(\n'
                              '        reinterpret_cast<hkStreamReader*>(&input), &format, error));').replace(
            '        return DAT_01269b74->Dispatch(object, klass, writer, options, userListener);',
            '''        return FnvHavok::DeprecatedSerialization().SaveOldPackfile(
            reinterpret_cast<const void*>(static_cast<uintptr_t>(object)),
            reinterpret_cast<const hkClass*>(static_cast<uintptr_t>(klass)),
            reinterpret_cast<hkStreamWriter*>(static_cast<uintptr_t>(writer)),
            reinterpret_cast<const void*>(static_cast<uintptr_t>(options)),
            reinterpret_cast<void*>(static_cast<uintptr_t>(userListener)));''')
    if path == SERIALIZE_VARIANT:
        # keep the mode-specific set() helper; pass the common error by base
        start = source.index('struct LoadError\n')
        end = source.index('struct BufferAllocator\n', start)
        source = source[:start] + '''struct LoadError : FnvHavok::PackfileLoadError
{
    void set(int code, const char* text) { status = code; message = text; }
};
''' + source[end:]
        start = source.index('struct OldLoader\n')
        end = source.index('// src: XBOX_RETAIL_PDB 0x00d48680', start)
        return (source[:start] + source[end:]).replace(
            'return OldLoader::instance().load(streamIn, details, errorOut);',
            'return FnvHavok::DeprecatedSerialization().LoadOldPackfile(\n'
            '        reinterpret_cast<hkStreamReader*>(&streamIn), &details, errorOut);')
    # The exported loadOnHeap signature is shared by the matching callers.
    # Normalize its error receiver at entry; both the local failures and the
    # compatibility object write the same { status, owned hkStringPtr }.
    start = source.index('struct Hk48fc0_Error\n')
    end = source.index('struct Hk48fc0_Stream\n', start)
    source = source[:start] + source[end:]
    start = source.index('struct Hk48fc0_Loader\n')
    end = source.index('struct Hk48fc0_Contents\n', start)
    source = source[:start] + source[end:]
    start = source.index('// @fnv 0x00d48fc0')
    body = source[start:].replace(
        '    Hk48fc0_Contents kContents;',
        '    auto* failure = static_cast<FnvHavok::PackfileLoadError*>(errorOut);\n'
        '    Hk48fc0_Contents kContents;', 1)
    body = body.replace('reinterpret_cast<Hk48fc0_Error*>(errorOut)->m_nCode', 'failure->status')
    body = body.replace('reinterpret_cast<Hk48fc0_Error*>(errorOut)->m_strMsg.UpdateState_00cb0c10',
                        'failure->message.Assign')
    body = body.replace('        void* pResult = DAT_01269b74->load(streamIn, &kFormat, errorOut);',
                        '''        void* pResult = FnvHavok::DeprecatedSerialization().LoadOldPackfileOnHeap(
            static_cast<hkStreamReader*>(streamIn), &kFormat, failure);''', 1)
    return source[:start] + body


# Entries below name real native factory dependencies, not wrappers over the
# x86 stand-ins. The old constructors took a narrowed pointer or stamped
# retail vftables into an allocation sized for a 32-bit object.
def port_process_registration(source, viewer):
    source = '#include "hkProcessFactory.h"\n' + source
    if viewer == 'Inspect':
        source = source.replace('extern hkProcess* DAT_01269cd0;\n', '')
        source = source.replace('extern hkInspectProcess* hkInspectProcess_m_tag;', 'extern int hkInspectProcess_m_tag;')
        source = source.replace('extern hkInspectProcess* hkStatisticsProcess_m_tag;', 'extern int hkStatisticsProcess_m_tag;')
        source = source.replace('void __cdecl hkInspectProcess_create(hkProcess*);',
                                'hkProcess* CreateNativeInspectionProcess(const hkProcessFactory::Contexts&);')
        source = source.replace('void __cdecl CreateImpl(hkProcess*);',
                                'hkProcess* CreateNativeStatisticsProcess(const hkProcessFactory::Contexts&);')
        source = source.replace('hkProcessFactory_registerProcess->RegisterProcess("ObjectInspection", hkInspectProcess_create)',
                                'FnvHavok::ProcessFactory().RegisterProcess("ObjectInspection", CreateNativeInspectionProcess)')
        source = source.replace('hkInspectProcess* __cdecl hkStatisticsProcess_registerProcess()',
                                'void __cdecl hkStatisticsProcess_registerProcess()')
        source = source.replace('return hkStatisticsProcess_m_tag = ((hkProcessFactory*)DAT_01269cd0)->RegisterProcess("Statistics", CreateImpl);',
                                'hkStatisticsProcess_m_tag = FnvHavok::ProcessFactory().RegisterProcess("Statistics", CreateNativeStatisticsProcess);')
        return source.replace('hkInspectProcess* hkInspectProcess_GetDAT01269cd4()', 'int hkInspectProcess_GetDAT01269cd4()')

    spec = {
        'Vehicle': ('hkpVehicleViewer', 'Vehicles', 'DAT_01268fcc', 'void __cdecl'),
        'Constraints': ('hkpConstraintViewer', 'Constraints', 'DAT_0126901c', 'void'),
        'MousePicking': ('hkpMousePickingViewer', 'Mouse Picking', 'hkpMousePickingViewer_m_tag', 'void* __cdecl'),
        'Shapes': ('hkpShapeDisplayViewer', 'Shapes', 'DAT_01268fe0', 'void'),
        'Phantoms': ('hkpPhantomDisplayViewer', 'Phantoms', 'DAT_01268ff0', 'void* __cdecl'),
    }
    name, label, tag, prefix = spec[viewer]
    creator = f'CreateNative{name}'
    source = source.replace('extern int DAT_01269cd0;\n', '')
    source = source.replace(f'extern void* {tag};', f'extern int {tag};')
    if viewer == 'Constraints':
        # The diagnostic render observers still use void* as their tag arg.
        # Widen a tag by value for those calls, never by dereferencing it.
        source = source.replace(', DAT_0126901c);', ', reinterpret_cast<void*>(static_cast<uintptr_t>(DAT_0126901c)));')
    sig = f'{prefix} {name}_registerViewer()'
    start = source.index(sig + '\n{')
    source = (source[:start] + f'extern int {tag};\n'
              + f'hkProcess* {creator}(const hkProcessFactory::Contexts&);\n' + source[start:])
    result = replace_body(source, sig, f'''
    {tag} = FnvHavok::ProcessFactory().RegisterProcess("{label}", {creator});
''')
    if prefix == 'void* __cdecl':
        result = result.replace(f'{prefix} {name}_registerViewer()\n{{', f'void __cdecl {name}_registerViewer()\n{{')
    return result


def port_world_statistics(source):
    source = '#include "hkStatisticsCollector.h"\n' + source
    source = source.replace('    void WriteToStream(hkStreamWriter* collector, int cls);\n', '')
    start = source.index('extern char DAT_0105c390;')
    end = source.index('// These small constructor bodies remain', start)
    return source[:start] + '''// PC 0x00CD2B00 calls hkStatisticsCollector slots 3 and 5. The
// matching source misidentified the receiver as an I/O writer.
void hkpWorldObject::calcContentStatistics(hkStatisticsCollector* collector, const hkClass*) const
{
    collector->addChildObject("Shape", m_kCollidable.m_pCollisionShape, nullptr);
    const auto report = [&](const char* name, const auto& array, int stride) {
        if (array.m_iCapacityState >= 0 || collector->m_includeUnmanagedArrayMemory)
            collector->AddMemoryChunk(3, name, array.m_data, array.m_iElementCount * stride,
                                      (array.m_iCapacityState & 0x3fffffff) * stride);
    };
    report("CollAgtPtr", m_kCollidable.m_collisionEntries, sizeof(hkpLinkedCollidable::CollisionKeyEntry));
    report("Properties", m_properties, sizeof(WorldObjectProperty));
    const auto& bounds = m_kCollidable.m_boundingVolumeData;
    if (bounds.m_pChildShapeAabbs) {
        const int count = bounds.m_uiCapacityChildShapeAabbs;
        collector->AddMemoryChunk(1, "ChildShapeAabbs", bounds.m_pChildShapeAabbs, count * 32, count * 32);
        collector->AddMemoryChunk(1, "ChildShapeAabbs", bounds.m_pChildShapeKeys, count * 4, count * 4);
    }
}

''' + source[end:]


def port_entity_statistics(source):
    source = '#include "hkStatisticsCollector.h"\n#include "hkClass.h"\n' + source
    start = source.index('class GlobalObjectO2_00d472a0;\nextern GlobalObjectO2_00d472a0 g_012688c8;')
    end = source.index('void __cdecl hkSmallArrayUtil__reserveMore(', start)
    return source[:start] + '''extern hkClass g_012688c8;
void hkStatisticsCollectorUtil_addClassContentsAll(void*, const hkClass*, void*);

// PC 0x00C9C400 reports reference arrays to the statistics collector and
// then calls the base world-object statistics method.
void hkpEntity::calcContentStatistics(hkStatisticsCollector* collector, const hkClass* cls) const
{
    const auto report = [&](const char* name, const void* data, int size, int capacity) {
        const auto stride = static_cast<int>(sizeof(void*));
        collector->AddMemoryChunk(3, name, data, size * stride, capacity * stride);
    };
    report("constraintsSlave", m_constraintsSlave.m_data, m_constraintsSlave.m_iElementCount,
           m_constraintsSlave.m_iCapacityState & 0x3fffffff);
    hkStatisticsCollectorUtil_addClassContentsAll(const_cast<hkpEntity*>(this), &g_012688c8, collector);
    const bool includeUnmanaged = collector->m_includeUnmanagedArrayMemory != 0;
    if (!(m_contactListeners.m_iCapacityState & 0x8000) || includeUnmanaged)
        report("CollisionListnr", m_contactListeners.m_data, m_contactListeners.m_iElementCount,
               m_contactListeners.m_iCapacityState & 0x3fff);
    if (m_extendedListeners) {
        const auto& entity = m_extendedListeners->m_entityListeners;
        if (!(entity.m_capacityAndFlags & 0x8000) || includeUnmanaged)
            report("EntityListeners", entity.m_data, entity.m_size, entity.m_capacityAndFlags & 0x3fff);
        const auto& activation = m_extendedListeners->m_activationListeners;
        if (!(activation.m_capacityAndFlags & 0x8000) || includeUnmanaged)
            report("ActivatonListners", activation.m_data, activation.m_size, activation.m_capacityAndFlags & 0x3fff);
    }
    collector->addChildObject("SavedMotion", m_motion.m_savedMotion, nullptr);
    hkpWorldObject::calcContentStatistics(collector, cls);
}

''' + source[end:]


def port_ai_thread(source):
    source = '#include "fnv_native_ai.h"\n' + source
    start = source.index('struct Flag\n')
    end = source.index('extern TESDataHandler* g_dataHandler;', start)
    source = source[:start] + source[end:]
    source = replace_body(source, 'void AILinearTaskThread::StartTaskThread()', '''
    FnvAI::AttachWorker(ThreadMemory, m_pTaskMemory, "AILinearTaskThread", 0x32000);
''')
    # The x86 shutdown view hard-coded the offset of the inherited members.
    # Use a member of the same object whose typed fields startup initialized.
    start = source.index('struct Alloc\n')
    end = source.index('// @fnv 0x008c7110', start)
    source = source[:start] + source[end:]
    source = source.replace('void Thr::InitMemory()', 'void AILinearTaskThread::StopTaskThread()')
    return replace_body(source, 'void AILinearTaskThread::StopTaskThread()', '''
    FnvAI::DetachWorker(ThreadMemory, m_pTaskMemory, 0x32000);
''') + '''
void AILinearTaskThread::vfn_08() { StartTaskThread(); }
void AILinearTaskThread::vfn_0c() { StopTaskThread(); }
void AILinearTaskThread::vfn_10() { ExecuteTask(); }
'''


def port_cpu_worker(source):
    source = ('#include "fnv_native_havok_base.h"\n#include "fnv_native_havok_memory.h"\n#include "fnv_native_havok_system.h"\n'
              '#include "hkMonitorStream.h"\n#include <stdexcept>\n' + source)
    source = source.replace('void hkReferencedObject_setLockMode(int);\n', '')
    start = source.index('struct hkMonitorStreamD2\n')
    end = source.index('struct hkSemaphoreD2\n', start)
    source = source[:start] + source[end:]
    start = source.index('    hkMemoryRouterD2 memoryRouter;')
    end = source.index('    hkSemaphore_acquire(', start)
    source = source[:start] + '''    hkMemoryRouter memoryRouter;
    auto* system = hkMemorySystem::GetMonitorStream();
    if (!system)
        throw std::logic_error("Havok memory system is not running");
    system->InitializeThreadRouter(&memoryRouter, "hkCpuJobThreadPool", hkMemorySystem::Flags(3));
    if (hkBaseSystem_initThread(&memoryRouter) != 0) {
        system->ThreadQuit(&memoryRouter, hkMemorySystem::Flags(3));
        throw std::runtime_error("Could not attach the Havok CPU worker router");
    }
    auto& monitor = hkMonitorStream::getInstance();
    if (threadPool->m_iThreadPriority > 0)
        monitor.resize(threadPool->m_iThreadPriority);
    threadData.m_pOffset28 = monitor.m_start.val();
    threadData.m_pOffset2C = monitor.m_end.val();

''' + source[end:]
    return source.replace('hkMonitorStream_reset(DAT_0126835c.getData());', 'monitor.reset();').replace(
        'DAT_0126835c.getData()->GetStreamEnd()', 'monitor.m_end.val()').replace(
        '''    hkBaseSystem_quitThread();
    hkMemorySystem_getInstance()->ThreadQuit(memoryRouter, hkMemorySystemFlagsD2(3));''', '''    if (hkBaseSystem_quitThread() != 0)
        throw std::runtime_error("Could not detach the Havok CPU worker router");
    system->ThreadQuit(&memoryRouter, hkMemorySystem::Flags(3));''')
