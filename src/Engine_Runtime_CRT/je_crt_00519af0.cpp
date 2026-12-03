// Function: je_crt_00519af0
// Address:  0x00519af0 (1063 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:19:32.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519af0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __stdcall UDT-returning factory function (VA 0x00519AF0, 1063 bytes, ret 0x10) that populates and returns an 88-byte (0x58) EffectEntry structure by value from 2DA table 0x3B (59). Calling convention and ABI: takes three explicit parameters (int32_t sourceId at +0x0C, int32_t rowIndex at +0x10, const ExoString& name at +0x14) plus MSVC's hidden SRET pointer (__$ReturnUdt at +0x08), cleaning all 16 bytes via ret 0x10 and returning the SRET pointer in EAX. Under /EHsc, a local return-constructed flag at [esp+0x40] tracks SRET copy construction with EH states 0..0xE covering the 88-byte local EffectEntry ([esp+0x50]), the 12-byte local ExoString ([esp+0x44]), and the reused 12-byte temporary slot ([esp+0x10]) for implicit const char* -> ExoString and ExoString -> ResRefTag conversions.
 * Struct layout (EffectEntry, 0x58 bytes): +0x00 mode (configured via SetMode(int32_t)), +0x04 float scale/parameter from the conditional final 2DA column, +0x08 float primary duration/value, +0x0C float delay/offset (augmented by (rand() % 100) * 0.01f when the third 2DA integer flag is > 0), +0x14 int32_t validity flag unconditionally set to 1 before return, +0x18 int32_t sourceId from arg1, +0x1C int32_t priority/count overwritten when the fourth 2DA integer entry is > 0, +0x30 12-byte ExoString name copied from arg3, +0x3C 12-byte ResRefTag assigned via implicit conversion from the 2DA string entry, and +0x4C Vector3 offset copied from three float 2DA columns.
 * Global lookups and edge cases: acquires the 2DA table via [g_pRulesSystem]->GetTable(0x3B), and selects between two final float columns depending on whether g_pEngineContext->GetSettings()->HasHighQuality() (unsigned comparison [([g_pEngineContext+0xA0])+0x1F0] > 0) is true. Using inline accessors GetSettings() and HasHighQuality() matches MSVC 7.1's scratch register round-robin allocation across the if/else branches and epilogue. Non-positive randomize or priority entries (<= 0) leave the base delay and default +0x1C field intact.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nLength;

    ExoString();
    ExoString(const char* szText);
    ~ExoString();
    ExoString& operator=(const ExoString& rhs);
};

struct ResRefTag {
    uint32_t m_data[3];

    ResRefTag(const ExoString& str);
    ~ResRefTag();
    ResRefTag& operator=(const ResRefTag& rhs);
};

struct EffectEntry {
    int32_t m_nMode;
    float m_fScale;
    float m_fDuration;
    float m_fDelay;
    int32_t m_nPad10;
    int32_t m_bValid;
    int32_t m_nSourceId;
    int32_t m_nPriority;
    uint32_t m_nPad20[4];
    ExoString m_sName;
    ResRefTag m_resTag;
    uint32_t m_nPad48;
    Vector3 m_vOffset;

    EffectEntry();
    EffectEntry(const EffectEntry& rhs);
    ~EffectEntry();
    void SetMode(int32_t mode);
};

struct TwoDATable {
    void GetFloatEntry(int32_t row, const ExoString& col, float* outVal);
    void GetIntEntry(int32_t row, const ExoString& col, int32_t* outVal);
    void GetStringEntry(int32_t row, const ExoString& col, ExoString* outVal);
};

struct TwoDAManager {
    TwoDATable* GetTable(int32_t tableId);
};

struct RulesSystem {
    TwoDAManager* m_pTwoDAManager;
};

struct PlatformSettings {
    uint8_t m_pad00[0x1f0];
    uint32_t m_nQualityLevel;
    bool HasHighQuality() const { return m_nQualityLevel > 0; }
    uint32_t GetQualityLevel() const { return m_nQualityLevel; }
};

struct EngineContext {
    uint8_t m_pad00[0xa0];
    PlatformSettings* m_pSettings;
    PlatformSettings* GetSettings() const { return m_pSettings; }
};

extern RulesSystem* g_pRulesSystem;
extern EngineContext* g_pEngineContext;
extern "C" int32_t __cdecl rand();

EffectEntry __stdcall sub_00519af0(int32_t sourceId, int32_t rowIndex, const ExoString& name) {
    EffectEntry entry;
    entry.m_nSourceId = sourceId;
    entry.m_sName = name;

    TwoDATable* table = g_pRulesSystem->m_pTwoDAManager->GetTable(0x3b);

    float duration = 0.0f;
    table->GetFloatEntry(rowIndex, "duration", &duration);
    entry.m_fDuration = duration;

    float delay = 0.0f;
    table->GetFloatEntry(rowIndex, "delay", &delay);
    entry.m_fDelay = delay;

    int32_t randomize = 0;
    table->GetIntEntry(rowIndex, "randomize", &randomize);
    if (randomize > 0) {
        entry.m_fDelay = delay + (float)(rand() % 100) * 0.01f;
    }

    int32_t priority = 0;
    table->GetIntEntry(rowIndex, "priority", &priority);
    if (priority > 0) {
        entry.m_nPriority = priority;
    }

    Vector3 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    table->GetFloatEntry(rowIndex, "offsetx", &offset.x);
    table->GetFloatEntry(rowIndex, "offsety", &offset.y);
    table->GetFloatEntry(rowIndex, "offsetz", &offset.z);
    entry.m_vOffset = offset;

    int32_t mode = 0;
    table->GetIntEntry(rowIndex, "mode", &mode);
    entry.SetMode(mode);

    ExoString resName;
    table->GetStringEntry(rowIndex, "resref", &resName);
    entry.m_resTag = resName;

    float scale = 0.0f;
    if (g_pEngineContext->GetSettings()->HasHighQuality()) {
        table->GetFloatEntry(rowIndex, "scalehi", &scale);
    } else {
        table->GetFloatEntry(rowIndex, "scalelo", &scale);
    }
    entry.m_fScale = scale;
    entry.m_bValid = 1;

    return entry;
}
