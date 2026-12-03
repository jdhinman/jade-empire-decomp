// Function: je_game_00592060
// Address:  0x00592060 (267 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T15:43:50.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592060
/*
 * Notes:
 * GameLogic::Func(a1,a2) is a 3-slot selector in BioWare_GameLogic.cpp (267B, __thiscall, 2 stack args). Validates m_ptr (offset 0x2C) against three 0x514-byte slots starting at this+0x1B78; match flag in edx via sete dl. On miss calls Refresh() and returns. On hit calls vtable[0x48] GetResult, derives index as (result-base)/0x514 via magic divide (imul 0x64d319ff, sar 9). Mode a2==-2 scans forward for next used flag (m_flags at 0x2AB4, 3 ints) with wrap at ==3; mode a2==2 scans backward reusing idx so init emits sub eax,1, wrap at <0 to 2. Computes row=this+idx*0x514, SubHelper at row+0x1E04 (slot+0x28C) gate via Check(&g_slot_marker); if true Apply(slot,1)+Refresh else Apply(0,0). Slot layout: vtable+0x288 mid +1B SubHelper +0x287 tail =0x514. Vtable offsets 0x48 (GetResult) and 0x8 (Apply). No frame pointer, no CRT code, pure game logic.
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
