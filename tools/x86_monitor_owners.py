"""Keep one native body per verified Win32 monitor symbol, not per compiler variant."""
import hashlib


BASE = 'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer'
FULL = BASE + '_ehsc_noehsc_full_variant.cpp'
TEXTURE = BASE + '_ehsc_noehsc_variant.cpp'

# These are the inputs after the other native substitutions. Recheck the
# owner, instruction bytes and relocation targets if any of them change.
PINS = {
    BASE + '.cpp': 'e9083618b3711a91424fb4f56871ca4fdac7ec6d99f075b6ea3af3f76181a32b',
    FULL: '2630eb7b18f70b1f3261ea6a032456c69e66982e73e323ab6900f06709de1cbf',
    TEXTURE: 'f151300734bc947165843322a6cb04e95880942a529afb1c9b361173aa35e43a',
}

# Unit 1796 provides these, including the four external callers of local
# drawing/tree helpers. Its TGA writer uses the actual hkMemoryRouter.
COMMON = (
    'FUN_00e0f6e0::FUN_00e0f6e0(',
    'int FUN_00e0c310_s::hkMonitorStreamAnalyzer_getStreamBegin(',
    'bool __cdecl WriteTgaImage(',
    'S_00e0c750_Node* __cdecl hkMonitorStreamAnalyzer_navigateMonitors(',
    'E0CC40Node* __cdecl getNodeAtSample(',
    'int __cdecl S00e0cbe0_Call(',
    'void e0c1c0_caller(',
    'void __cdecl S00e0c210_Entry(',
    'void __cdecl hkMonitorStreamAnalyzer_applyStringMap(',
    'void CallTarget_e0cb80(',
    'void DumpState::hkMonitorStreamAnalyzer_writeRawStatistics(',
    'int FUN_00e0cc90_cls::hkMonitorStreamColorTable_findColor(',
    'void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga(int nodeList,',
)


def monitor_owners(text, relative):
    if relative not in PINS:
        return text
    if hashlib.sha256(text.encode('latin1')).hexdigest() != PINS[relative]:
        raise ValueError(f'{relative}: recheck Win32 monitor owners')
    if relative == FULL:
        copies = COMMON + (
            'void S_e0d980_Obj::hkMonitorStreamColorTable_addColor(',
            'int __cdecl hkMonitorStreamAnalyzer_reverseLookupNodeAtTgaSample(',
        )
        # 1797 owns E0DA00. Its former static declaration would make the
        # function disappear with the duplicate reverse lookup caller.
        text = text.replace('static __declspec(noinline) int getNodeSampledAtTick(',
                            '__declspec(noinline) int getNodeSampledAtTick(')
    elif relative == TEXTURE:
        # 1797 owns this overload. Keep 1798's distinct texture-array overload
        # declaration, E0DAF0 sampling and E0E0C0 texture implementation.
        copies = COMMON + ('void __cdecl hkMonitorStreamAnalyzer_getTimerLimits(const MonNodeList&',)
    else:
        return text
    for signature in copies:
        start = text.index('\n' + signature) + 1
        end = text.index('\n}', start) + 2
        body = text[start:end]
        if '\n{' not in body or body.count('{') != body.count('}'):
            raise ValueError(f'{relative}: ambiguous body for {signature}')
        # Member declarations and the later getNodeAtSample prototype remain.
        text = text[:start] + '\n' * body.count('\n') + text[end:]
    return text
