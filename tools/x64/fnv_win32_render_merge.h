#pragma once
class BSBatchRenderer;
class NiCamera;

// The existing Win32 implementations model ECX with fastcall's first
// argument. EDX is unused, so the remaining arguments stay on the stack.
bool __fastcall BSBatchRenderer_RenderNextRenderPass(BSBatchRenderer*, int, unsigned&, int&, bool&, int);
namespace fnv_00b9a3c0 {
bool __fastcall BSBatchRenderer_SkipNextRenderPass(BSBatchRenderer*, int, unsigned&, int&, bool&, bool);
}
void __fastcall BSBatchRenderer_SortAlphaPasses(BSBatchRenderer*, int, const NiCamera*, bool);
