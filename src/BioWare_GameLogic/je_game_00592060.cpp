// Function: je_game_00592060
// Address:  0x00592060 (267 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:43:50.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592060
/*
 * Notes:
 * GameLogic::Func cycles a 3-entry slot table at this+0x1B78 (each entry 0x514 bytes, ending exactly at the flag array at 0x2AB4). It first confirms the cached pointer at +0x2C points at one of the three slots, asks that slot for its current target through virtual slot 18 (+0x48), and converts the returned pointer back into a 0..2 index by signed division by entry stride. Mode -2 steps forward and mode 2 steps backward through the flag array with wraparound to pick the next active entry; any other mode keeps the computed index. The chosen row addresses both the slot itself (row+0x1B78) and a helper at row+0x1E04 (slot offset +0x28C). If the helper rejects the global marker the object applies an empty update, otherwise it applies the slot with flag 1 and refreshes. Useful for modders: m_flags at 0x2AB4 gates which of the 3 slots are active, and forcing a mode outside {-2,2} pins the computed index. Verified MSVC 2003 codegen notes: while-form loop keeps the counter in eax with cursor in ecx; operating the wrap decrement directly on the live index (rather than a temp) emits sub instead of add; wrap checks as ==3 emit jne; the flag scan needs if plus do-while shape for the dual-check layout.
 */

#include "je_common.h"

extern int g_slot_marker;

struct Target {
  virtual void t00(); virtual void t01(); virtual void t02();
  virtual void t03(); virtual void t04(); virtual void t05();
  virtual void t06(); virtual void t07(); virtual void t08();
  virtual void t09(); virtual void t10(); virtual void t11();
  virtual void t12(); virtual void t13(); virtual void t14();
  virtual void t15(); virtual void t16(); virtual void t17();
  virtual void* GetResult();
};

struct SubHelper {
  int Check(int* g);
};

struct Slot : public Target {
  char _mid[0x28C - 4];
  SubHelper sub;
  char _end[0x514 - 0x28C - 1];
};

class GameLogic {
public:
  virtual void v0();
  virtual void v1();
  virtual void Apply(void* p, int f);
  void Refresh();
  void Func(int a1, int a2);
protected:
  char _p04[0x28];
  Target* m_ptr;
  char _p30[0x1B78 - 0x30];
  Slot m_slots[3];
  int m_flags[3];
};

void GameLogic::Func(int a1, int a2)
{
  (void)a1;
  int match = 0;
  int i = 0;
  char* cur = (char*)this + 0x1B78;
  while (i < 3) {
    if (match != 0)
      break;
    match = (m_ptr == (Target*)cur);
    ++i;
    cur += 0x514;
  }
  if (match) {
    Target* ptr = m_ptr;
    void* r = ptr->GetResult();
    int idx = (int)((char*)r - ((char*)this + 0x1B78)) / 0x514;
    if (a2 == -2) {
      int j = idx + 1;
      if (j == 3)
        j = 0;
      while (m_flags[j] == 0) {
        j = j + 1;
        if (j == 3)
          j = 0;
      }
      idx = j;
    }
    else if (a2 == 2) {
      idx = idx - 1;
      if (idx < 0)
        idx = 2;
      while (m_flags[idx] == 0) {
        idx = idx - 1;
        if (idx < 0)
          idx = 2;
      }
    }
    char* row = (char*)this + idx * 0x514;
    SubHelper* sub = (SubHelper*)(row + 0x1E04);
    Slot* slot = (Slot*)(row + 0x1B78);
    if (sub->Check(&g_slot_marker)) {
      Apply(slot, 1);
      Refresh();
    }
    else {
      Apply(0, 0);
    }
  }
  else {
    Refresh();
  }
}
