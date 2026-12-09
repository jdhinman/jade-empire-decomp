// Function: je_game_00450450
// Address:  0x00450450 (749 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:29:50.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00450450
/*
 * Notes:
 * CNWSCreatureAppearance::SetBodyTypeFromString (0x00450450) parses a case-insensitive body/skeleton type name string and stores the corresponding enumerated integer body type ID into `m_nBodyType` at offset +0x54.
 * 
 * Parameters & Key Offsets:
 * - `this` (CNWSCreatureAppearance*): writes the resolved `int32_t m_nBodyType` at offset +0x54.
 * - `sBodyType` (const CExoString&): input Jade Empire `CExoString` (12-byte layout: `char* m_sString` +0x00, `uint32_t m_nBufferLength` +0x04, `uint32_t m_nAllocTag` +0x08).
 * 
 * Algorithm & Side Effects:
 * - Evaluates an `if / else if` chain calling `sBodyType.LowerCase()` (0x00654320, returning a 12-byte `CExoString` temporary via hidden sret pointer) and comparing via `CExoString::operator==(const char*)` (0x006538e0), destroying each temporary via `~CExoString()` (0x005a1a50) immediately after comparison:
 *   - `"human"` -> 0
 *   - `"golem"` -> 1
 *   - `"rat"` -> 2
 *   - `"toad"` -> 3
 *   - `"elephant"` -> 4
 *   - `"bull"` -> 5
 *   - `"horse"` -> 6
 *   - `"fox"` -> 7
 *   - `"dweller"` -> 8
 *   - any unrecognized string -> -1
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Unrecognized or empty strings fall through to the final branch and assign -1.
 * - The 9 temporary `CExoString` objects establish an MSVC 7.1 C++ EH frame (`fs:[0]`) with states 0..8 and a 24-byte (`0x18`) local frame holding two reused 12-byte temporary slots (`[esp+0x10]` for states 0..7 and `[esp+0x1c]` for state 8).
 * - For the final `"dweller"` vs default (-1) branch, MSVC 7.1 emits branchless selection (`neg esi; sbb esi, esi; and esi, 9; add esi, edi` with `edi = -1`), evaluating to 8 on match and -1 otherwise.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    ~CExoString();
    CExoString LowerCase() const;
    int32_t operator==(const char* szOther) const;
};

class CNWSCreatureAppearance {
public:
    uint8_t m_pad00[0x54];
    int32_t m_nBodyType;

    void SetBodyTypeFromString(const CExoString& sBodyType);
};

void CNWSCreatureAppearance::SetBodyTypeFromString(const CExoString& sBodyType) {
    if (sBodyType.LowerCase() == "human") {
        m_nBodyType = 0;
    } else if (sBodyType.LowerCase() == "golem") {
        m_nBodyType = 1;
    } else if (sBodyType.LowerCase() == "rat") {
        m_nBodyType = 2;
    } else if (sBodyType.LowerCase() == "toad") {
        m_nBodyType = 3;
    } else if (sBodyType.LowerCase() == "elephant") {
        m_nBodyType = 4;
    } else if (sBodyType.LowerCase() == "bull") {
        m_nBodyType = 5;
    } else if (sBodyType.LowerCase() == "horse") {
        m_nBodyType = 6;
    } else if (sBodyType.LowerCase() == "fox") {
        m_nBodyType = 7;
    } else if (sBodyType.LowerCase() == "dweller") {
        m_nBodyType = 8;
    } else {
        m_nBodyType = -1;
    }
}
