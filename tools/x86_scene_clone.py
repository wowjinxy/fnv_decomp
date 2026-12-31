"""Win32: use the native scene clone slots, not disconnected local classes."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'


def scene_clone(text, path):
    if path == MAIN + 'niavobject.cpp':
        # A59EC0 and A59E70 live together in fnv_native_scene_stream.
        text = block(text, 'namespace fnv_00a59ec0 {', '}  // namespace fnv_00a59ec0', '')
        text = edit(text, '}  // namespace fnv_00a59ec0', '')
        return block(text, 'struct ItemBase\n', 'struct FUN_00a59f00_obj\n', '')
    if path == MAIN + 'ninode.cpp':
        text = block(text, 'namespace fnv_00a5dce0 {', '}  // namespace fnv_00a5dce0', '')
        text = edit(text, '}  // namespace fnv_00a5dce0', '')
        return edit(text, '    void ProcessClone(CloningProcess& process);', '')
    return text
