#include "fnv_native_havok_base.h"
#include "hkErrStream.h"
#include "hkError.h"
#include <type_traits>

static_assert(offsetof(TrackStatistics, field0) == 0);
static_assert(offsetof(TrackStatistics, field10) == 0x28);
static_assert(offsetof(TrackStatistics, total0) == 0x2c);
static_assert(offsetof(TrackStatistics, total1) == 0x30);
static_assert(offsetof(TrackStatistics, rate) == 0x34);

// @fnv 0x00e4e660
void TrackStatistics::hkaTrackAnalysis_AnalysisStats_displayReport()
{
    DAT_01268360->beginSection(0x432434a4, "Track Analysis");
    // One fresh stream per row. ID -1 selects the innermost report section.
    auto row = [](int line, const char* label, auto value) {
        alignas(16) char text[512] = {};
        hkErrStream stream(text, sizeof(text));
        hkOstream& output = stream;
        output << label;
        if constexpr (std::is_same_v<decltype(value), float>)
            output.WriteFloat(value);
        else
            output << static_cast<unsigned>(value);
        DAT_01268360->message(hkError::MESSAGE_REPORT, -1, text,
                              ".\\Animation\\Util\\hkaTrackAnalysis.cpp", line);
    };
    row(47, "Total DOFs ", static_cast<unsigned>(total0) + total1);
    row(48, "Static position DOFs ", field0);
    row(49, "Static rotation DOFs ", field1);
    row(50, "Static scale DOFs ", field2);
    row(51, "Static float DOFs ", field3);
    row(52, "Clear position DOFs ", field4);
    row(53, "Clear rotation DOFs ", field5);
    row(54, "Clear scale DOFs ", field6);
    row(55, "Dynamic position DOFs ", field7);
    row(56, "Dynamic rotation DOFs ", field8);
    row(57, "Dynamic scale DOFs ", field9);
    row(58, "Dynamic float DOFs ", field10);
    row(59, "Redundancy ", rate);
    DAT_01268360->endSection();
}
