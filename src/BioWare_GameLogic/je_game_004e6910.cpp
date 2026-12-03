// Function: je_game_004e6910
// Address:  0x004e6910 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:56.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6910
/*
 * Notes:
 * Purpose: Retrieves a localized/formatted 12-byte BioText object by ID through the engine's global subsystem registry. It queries subsystem ID 0x54 (84) from the singleton registry pointed to by *g_appServices (offset +0x0), then dispatches virtual slot 3 (vtable offset +0x0c) on the service's secondary interface subobject located at offset +0x1c, passing (textId, 1, &result) and returning the populated BioText by value. Struct layout & offsets: AppServices+0x0 holds SubsystemRegistry*; TextService inherits from a polymorphic 0x1c-byte base (vfptr + 0x18 bytes) followed by ITextLookup at +0x1c whose vtable slot +0x0c is the lookup method; BioText is 12 bytes (3 dwords) with non-trivial default constructor, copy constructor, and destructor. ABI & codegen rationale: Compiled with MSVC 7.1 (/O2 /EHsc), which lacks NRVO, the __stdcall function receives the hidden return-object pointer (sret) at [esp+0x4] and textId at [esp+0x8], cleaning 8 bytes via ret 0x8 and returning sret in eax. The 0x10-byte local frame holds a 4-byte return-constructed bitmask flag at [esp+0x4] and the 12-byte local result at [esp+0x8], with SEH state 1 guarding local result across the registry/virtual/copy-ctor calls and transitioning to state 0 (guarded by the flag set to 1) before invoking ~BioText(). Edge cases: Dereferences g_appServices, its +0x0 registry pointer, and the returned subsystem 0x54 pointer without null checks, so callers must only invoke it after subsystem 0x54 is initialized; exceptions thrown during lookup or copy-construction safely unwind only the local result without destroying the unconstructed caller return slot.
 */

#include "je_common.h"

struct BioText {
    uint32_t m_data0;
    uint32_t m_data1;
    uint32_t m_data2;
    BioText();
    BioText(const BioText& other);
    ~BioText();
};

struct BaseServiceData {
    virtual void BaseSlot0();
    uint8_t m_pad[0x18];
};

struct ITextLookup {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void LookupText(int32_t textId, int32_t flags, BioText* outText);
};

struct TextService : public BaseServiceData, public ITextLookup {
};

struct SubsystemRegistry {
    TextService* GetSubsystem(int32_t subsystemId);
};

struct AppServices {
    SubsystemRegistry* m_registry;
};

extern AppServices* g_appServices;

BioText __stdcall sub_004e6910(int32_t textId) {
    BioText result;
    TextService* service = g_appServices->m_registry->GetSubsystem(0x54);
    service->LookupText(textId, 1, &result);
    return result;
}
