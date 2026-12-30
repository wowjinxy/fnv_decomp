#pragma once

class TESTopic;

// 0061A2D0: the first word is the runtime topic, not the editor ID at +8.
TESTopic* __cdecl FnvDefaultTopic(int type, int index);
