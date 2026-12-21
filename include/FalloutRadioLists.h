#pragma once

#include "BSSimpleList.h"
#include "FalloutRadio.h"

// PC F9E4C0/F9E4E0/F9E500 construct separate inline heads. Shutdown owns
// the pointed-to objects; the three list destructors only clear the links.
extern BSSimpleList<FalloutRadio::RadioStationState*> DAT_011dd554;
extern BSSimpleList<FalloutRadio::RadioReceiver*> DAT_011dd58c;
extern BSSimpleList<unsigned int> DAT_011dd59c;
