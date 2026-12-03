// Function: je_audio_004e2be0
// Address:  0x004e2be0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:24:58.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_004e2be0
/*
 * Notes:
 * Vorbis sound slot table helper in Audio_Vorbis_Sound.cpp: validates a slot index against slotCount at +0x38, returns early on out-of-range high index after logging diagnostic 0x104 through the engine logger, returns silently on negative index, performs a redundant second upper-bound check that logs 0x72b but still falls through to the store, then zeroes slotValues[index] where the int array pointer lives at +0x40. __thiscall with one int stack arg (this in ECX/EDI, index in ESI). Logger is reached as globalEngineStruct->logger where the struct pointer is a global and logger sits at +8, called as thiscall Logger::ReportFailure(code, filename, 0). The volatile qualifier on slotCount reproduces the original double memory compare idiom of MSVC 2003 which did not forward the first load across the branch. Modders replacing slot allocation or expanding tables must keep the +0x38 count and +0x40 pointer pairing, preserve the early-return on index>=count, and keep the zero-store width at 4 bytes per slot.
 */

#include "je_common.h"
struct AudioLogger {
  void ReportFailure(int lineCode, const char* fileName, int zero);
};
struct EngineGlobals {
  char pad[8];
  AudioLogger* logger;
};
extern EngineGlobals* g_engineGlobals;
extern const char audioFileName[];
struct VorbisSound {
  char pad0[0x38];
  volatile int slotCount;
  char pad1[4];
  int* slotValues;
  void ClearSlot(int slotIndex);
};
void VorbisSound::ClearSlot(int slotIndex) {
  if (slotCount <= slotIndex) {
    g_engineGlobals->logger->ReportFailure(0x104, audioFileName, 0);
    return;
  }
  if (slotIndex < 0) {
    return;
  }
  if (slotIndex >= slotCount) {
    g_engineGlobals->logger->ReportFailure(0x72b, audioFileName, 0);
  }
  slotValues[slotIndex] = 0;
}
