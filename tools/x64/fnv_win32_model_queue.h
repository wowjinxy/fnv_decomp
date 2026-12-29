#pragma once

// PC 00444040 on the model loader, followed by 004440D0. The second
// routine still uses 32-bit words for its path and parent parameters.
struct GlobalObject_00528cb0;
struct QueueHelper
{
    void QueueTaskByKey(int, GlobalObject_00528cb0*, int, int, int, bool, bool, bool);
    void ModelLoader_QueueModel_00444040(int, int, int, int, bool, bool, bool);
};
