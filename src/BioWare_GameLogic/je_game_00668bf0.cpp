// Function: je_game_00668bf0
// Address:  0x00668bf0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:49:22.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668bf0
/*
 * Notes:
 * Default constructor for a BioWare game-logic record object (CGameJournalEntry::CGameJournalEntry) that initializes an embedded string member and clears four 32-bit metadata fields.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI and returned in EAX per MSVC __thiscall constructor ABI): pointer to the newly allocated object.
 * - Offset +0x14 (m_nState): 32-bit integer field cleared to 0.
 * - Offset +0x18 (m_nCategoryId): 32-bit integer field cleared to 0.
 * - Offset +0x20 (m_nPriority): 32-bit integer field cleared to 0.
 * - Offset +0x24 (m_nFlags): 32-bit integer field cleared to 0.
 * - Offset +0x28 (m_sTag): embedded sub-object (CExoString) constructed via its out-of-line default constructor before the constructor body executes.
 * 
 * Algorithm and codegen:
 * - Saves ESI, moves this into ESI, computes lea ecx, [esi+0x28] and invokes the embedded member's default constructor.
 * - Zeroes EAX with xor eax, eax and reuses it across four sequential stores to offsets +0x14, +0x18, +0x20, and +0x24.
 * - Returns this in EAX, restores ESI, and returns cleanly with no exception-handling frame since no throwing operations follow the single member construction.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString();
};

class CGameJournalEntry {
public:
    unsigned char m_pad00[0x14];
    int m_nState;
    int m_nCategoryId;
    unsigned char m_pad1C[0x4];
    int m_nPriority;
    int m_nFlags;
    CExoString m_sTag;

    CGameJournalEntry();
};

CGameJournalEntry::CGameJournalEntry()
{
    m_nState = 0;
    m_nCategoryId = 0;
    m_nPriority = 0;
    m_nFlags = 0;
}
