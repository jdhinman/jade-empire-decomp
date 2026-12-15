// Function: je_game_004c5330
// Address:  0x004c5330 (374 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:32:08.113Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c5330
/*
 * Notes:
 * Role & Subsystem:
 * CCreature::ClearCombatAnimChannels() is a creature animation management method in BioWare_GameLogic.cpp (originating from .\ccreature.cpp, assertion at line 0x3b28 / 15144). It checks the creature's animation controller channels 0xfe and 0xff for active combat animations matching the "S_Combat_" prefix and stops them.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CCreature* (0 stack arguments, plain ret).
 * - CCreature vtable +0xcc: virtual CAnimBase* GetAnimBase().
 * - CAnimBase vtable +0x0c: virtual CAnimChannel* GetChannel(int nChannelId).
 * - CAnimChannel vtable +0x28: virtual void StopByPrefix(const char* sPrefix, int bImmediate).
 * - CCreature::IsChannelPlayingPrefix(const CExoStringEx& sPrefix, CAnimChannel* pChannel, int bFlag): __thiscall helper checking whether the given channel is currently playing an animation whose name starts with sPrefix.
 * 
 * Algorithm & Side Effects:
 * 1. Calls GetAnimBase(); if NULL, fires CExoDebug::Assert(0x3b28, ".\\ccreature.cpp", "Animbase doesn't exist. We're in trouble.").
 * 2. For channel 0xfe: if GetAnimBase()->GetChannel(0xfe) is non-NULL, implicitly converts "S_Combat_" to a temporary CExoStringEx (EH state 0) and calls IsChannelPlayingPrefix. If true, calls StopByPrefix("S_Combat_", 0) on channel 0xfe.
 * 3. Repeats the identical check and stop sequence for channel 0xff (EH state 1).
 * 
 * Compiler Notes:
 * Nested if statements (rather than &&) avoid conditional destructor bitmask tracking, and implicit const char* -> CExoStringEx conversion causes MSVC 7.1 /O2 /EHsc to construct each 12-byte temporary in the 24-byte local frame before invoking GetAnimBase()->GetChannel, matching all 113 instructions identically.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx(const char* sText);
    ~CExoStringEx();
};

class CAnimChannel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void StopByPrefix(const char* sPrefix, int bImmediate);
};

class CAnimBase {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAnimChannel* GetChannel(int nChannelId);
};

class CCreature {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CAnimBase* GetAnimBase();

    int IsChannelPlayingPrefix(const CExoStringEx& sPrefix, CAnimChannel* pChannel, int bFlag);
    void ClearCombatAnimChannels();
};

void CCreature::ClearCombatAnimChannels() {
    if (!GetAnimBase()) {
        g_pExoBase->m_pExoDebug->Assert(0x3b28, ".\\ccreature.cpp", "Animbase doesn't exist. We're in trouble.");
    }

    if (GetAnimBase()->GetChannel(0xfe)) {
        if (IsChannelPlayingPrefix("S_Combat_", GetAnimBase()->GetChannel(0xfe), 0)) {
            GetAnimBase()->GetChannel(0xfe)->StopByPrefix("S_Combat_", 0);
        }
    }

    if (GetAnimBase()->GetChannel(0xff)) {
        if (IsChannelPlayingPrefix("S_Combat_", GetAnimBase()->GetChannel(0xff), 0)) {
            GetAnimBase()->GetChannel(0xff)->StopByPrefix("S_Combat_", 0);
        }
    }
}
