#pragma once

// 011C5FA0: user name read at startup, also used in the progress export.
// Despite the diagnostic label, this is neither the host nor the player name.
namespace FnvStartup {
extern char UserName[260];
}
