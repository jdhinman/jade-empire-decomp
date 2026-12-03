// Function: je_game_00682ec0
// Address:  0x00682ec0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:36:28.299Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682ec0
/*
 * Notes:
 * GameLogic spawn-block helper at 0x00682ec0 manages a 0x298-byte game object with a 4-byte header prefix at base-4. flags&2 rebuilds the block through dbg_realloc with the stored header and allocation file tag, then returns the base whether or not flags&1 also releases it via pool_free. Without flags&2 the object recreates in place and flags&1 releases it via block_free, returning this. A twin with 0x1f0 elsewhere points to per-archetype block sizes for creature/placeable spawn pools. Frameless /Oy shape (callee-saved pushes only, no EBP frame, single TU definition in BioWare_GameLogic.cpp) compiled clean under canonical flags with no quality refusals.
 */

#include "je_common.h"

extern char g_allocFile682[];

extern "C" void __stdcall dbg_realloc(void* block, int size, int header, void* file);
extern "C" void pool_free(void* base);
extern "C" void block_free(void* block);

struct SpawnBlock {
  void Recreate();
  void* ReallocOrFree(unsigned char flags);
};

void* SpawnBlock::ReallocOrFree(unsigned char flags) {
  if (flags & 2) {
    int header = *(int*)((char*)this - 4);
    char* base = (char*)this - 4;
    dbg_realloc(this, 0x298, header, (void*)g_allocFile682);
    if (flags & 1) {
      pool_free(base);
    }
    return base;
  }
  Recreate();
  if (flags & 1) {
    block_free(this);
  }
  return this;
}
