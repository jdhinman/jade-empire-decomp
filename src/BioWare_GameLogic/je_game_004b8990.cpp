// Function: je_game_004b8990
// Address:  0x004b8990 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T19:10:49.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8990
/*
 * Notes:
 * CCreatureObject::GetActiveEffectID (BioWare_GameLogic.cpp, VA 0x004b8990, 60 B). thiscall: this in ECX, 0 stack args, plain ret. Identity from the Android unstripped build: _ZTV9CCreature places CGameObject::AsCTrigger() at vtable slot 10 (this+0x28; slots 0..9 are D2, D0, Clean, Init, Update, AIUpdate, AsCContainer, AsCCreature, AsCProjectile, AsCDoor), and CCreature::Init/CCreature::Clean store 0x7f into this+0x4e8 — the neutral center of the Good/Evil alignment int that CPlayerCreature::CanEquipGem/DoGUIEffect also read. Windows caller elimination: CCreatureObject::ResetActionMode (je_crt_004be8a0, matched) invokes GetActiveEffectID() as its only 0-arg thiscall (StopActiveEffect is cdecl, SetProperty/HasFlag take args). Codegen: the AsCTrigger() result is tested once (test/je to the shared epilogue — non-triggers, i.e. every creature in practice, get effect id 16 = none/default); the alignment value is loaded, compared against 127, and the floor division (v-127)/16 is done with lea/cdq/and 0xf/add/sar (MSVC 7.1's signed-division-by-power-of-two idiom with the negative-correction subtract), then +8 recenters the 0..16 bucket range on 8 (neutral). cmp 0x10 / ja sends out-of-range buckets to the same epilogue; the 17-entry jump table at 0x4b89cc has every entry targeting the shared 'mov eax,0x10; pop esi; ret' block — in the SE build every alignment bucket maps to effect id 16, so the table is vestigial dispatch kept by the compiler. Push esi/mov esi,ecx preserves this across the virtual call. Register mapping: ecx=this, eax=vtable->result->bucket, edx=cdq sign extension.
 */

#include "je_common.h"

// je_game_004b8990 = CCreatureObject::GetActiveEffectID()
//
// Evidence (Android libJadeEmpireCore.so, unstripped):
// - _ZTV9CCreature vtable: slot 10 (this+0x28) = CGameObject::AsCTrigger().
//   Slots 0..9: D2, D0, Clean, Init, Update, AIUpdate, AsCContainer,
//   AsCCreature, AsCProjectile, AsCDoor.
// - CCreature::Init / CCreature::Clean set this+0x4e8 = 0x7f (127), the
//   neutral center of the Good/Evil alignment int; CPlayerCreature methods
//   (CanEquipGem, DoGUIEffect) read the same field as alignment.
// - Windows caller CCreatureObject::ResetActionMode (je_crt_004be8a0,
//   matched) calls GetActiveEffectID() as its only 0-arg thiscall.
// - Target: all 17 jump-table entries and both guard exits share the
//   mov eax,0x10; pop esi; ret epilogue (every path returns 16).

struct CTrigger;

static int Tier00() { return 16; }
static int Tier01() { return 16; }
static int Tier02() { return 16; }
static int Tier03() { return 16; }
static int Tier04() { return 16; }
static int Tier05() { return 16; }
static int Tier06() { return 16; }
static int Tier07() { return 16; }
static int Tier08() { return 16; }
static int Tier09() { return 16; }
static int Tier10() { return 16; }
static int Tier11() { return 16; }
static int Tier12() { return 16; }
static int Tier13() { return 16; }
static int Tier14() { return 16; }
static int Tier15() { return 16; }
static int Tier16() { return 16; }

class CCreatureObject {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual CTrigger* AsCTrigger(); // vtable slot 10, this+0x28
    uint8_t m_pad04[0x4e4];
    int m_nAlignment;               // this+0x4e8, neutral 127

    int GetActiveEffectID();
};

int CCreatureObject::GetActiveEffectID() {
    CTrigger* pTrigger = AsCTrigger();
    if (!pTrigger) {
        return 16;
    }
    int nAlignment = m_nAlignment;
    int nOffset = nAlignment - 127;
    if (nAlignment < 127) {
        nOffset -= 1;
    }
    int nBucket = nOffset / 16 + 8;
    switch (nBucket) {
    case 0: return Tier00();
    case 1: return Tier01();
    case 2: return Tier02();
    case 3: return Tier03();
    case 4: return Tier04();
    case 5: return Tier05();
    case 6: return Tier06();
    case 7: return Tier07();
    case 8: return Tier08();
    case 9: return Tier09();
    case 10: return Tier10();
    case 11: return Tier11();
    case 12: return Tier12();
    case 13: return Tier13();
    case 14: return Tier14();
    case 15: return Tier15();
    case 16: return Tier16();
    default: return 16;
    }
}
