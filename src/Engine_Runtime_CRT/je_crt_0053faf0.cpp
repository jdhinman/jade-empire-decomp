// Function: je_crt_0053faf0
// Address:  0x0053faf0 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:23:38.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053faf0
/*
 * Notes:
 * Player table lookup method in Engine_Runtime_CRT.cpp (Jade Empire player/character configuration subsystem) that loads the "players" 2DA resource and queries column 18 for the row matching the object's player identifier.
 * 
 * Signature & Struct Offsets:
 * - __thiscall method on CGamePlayerInfo (this in ECX, 0 stack args, returns int in EAX).
 * - CGamePlayerInfo+0x4560: int m_nPlayerId (identifier matched against column 1 of players.2da).
 * - C2DA (size 0x84): Aurora 2D array resource; embedded row table at +0x1c exposes virtual GetNumRows() at vtable+0x8.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates a new C2DA("players", 0) via operator new(0x84) with implicit CResRef("players") construction and calls Load2DArray().
 * 2. Queries row count from m_rowTable.GetNumRows() and initializes nResult to 0.
 * 3. Iterates rows 0..nNumRows-1, reading column 1 via GetINTEntry(nRow, 1, &nId) ? nId : 0; on match with m_nPlayerId, reads column 18 via GetINTEntry(nRow, 18, &nValue) ? nValue : 0 into nResult (last matching row wins).
 * 4. Deletes the temporary C2DA via virtual scalar deleting destructor and returns nResult.
 * 
 * Codegen Details:
 * - Implicit CResRef conversion from "players" constructs the 16-byte CResRef in-place in the argument slot (sub esp, 0x10) under SEH state 0, keeping the local frame at 0xc bytes.
 * - MSVC 7.1 lowers both GetINTEntry ternaries to branchless neg/sbb/and sequences and omits the null check on delete since pPlayersTable was already dereferenced.
 */

class CResRef {
public:
    char m_resRef[16];
    CResRef(const char* szName);
};

class C2DARowTable {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual int GetNumRows();
};

class C2DA {
public:
    unsigned char m_pad04[0x18];
    C2DARowTable m_rowTable;
    unsigned char m_pad20[0x64];

    virtual ~C2DA();
    C2DA(CResRef resRef, int bSetAutoRequest);

    void Load2DArray();
    int GetINTEntry(int nRow, int nColumn, int* pValue);
};

class CGamePlayerInfo {
public:
    unsigned char m_pad00[0x4560];
    int m_nPlayerId;

    int GetPlayerTableAttribute();
};

int CGamePlayerInfo::GetPlayerTableAttribute() {
    C2DA* pPlayersTable = new C2DA("players", 0);
    pPlayersTable->Load2DArray();

    int nResult = 0;
    int nNumRows = pPlayersTable->m_rowTable.GetNumRows();

    for (int nRow = 0; nRow < nNumRows; ++nRow) {
        int nId;
        int nRowId = pPlayersTable->GetINTEntry(nRow, 1, &nId) ? nId : 0;
        if (nRowId == m_nPlayerId) {
            int nValue;
            nResult = pPlayersTable->GetINTEntry(nRow, 18, &nValue) ? nValue : 0;
        }
    }

    delete pPlayersTable;
    return nResult;
}
