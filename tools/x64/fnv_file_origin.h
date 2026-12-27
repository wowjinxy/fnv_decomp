#pragma once

// 010A2488 is the read-only seek origin checked by BSFile::Seek at
// 00B005ED, not the similarly numbered open mode.
namespace FnvFileOrigin {
constexpr int Begin = 0; // 010A2480
constexpr int Current = 1; // 010A2484
constexpr int End = 2;
}
