// Function: je_crt_00472c80
// Address:  0x00472c80 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:50.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472c80
/*
 * Notes:
 * SetLocation stores a script location into the NWScript variable table. It is thiscall with nine stack dwords: variable id, a 16-bit number occupying one slot, and a 28-byte CScriptLocation passed by value, cleaned up with ret 0x24. The method calls MatchIndex with type 5 and create flag 1, then copies all seven location dwords into the buffer pointed to by the variable field at +0x08. The by-value location is destroyed on the way out under an EH frame. Modders adding location variables must keep the 28-byte payload and the pointer at +0x08, because this setter writes through that pointer rather than into the variable object itself.
 */

struct CScriptLocation {
    unsigned int m_aData[7];
    ~CScriptLocation();
};
struct CNWSScriptVar {
    unsigned int m_nId;
    unsigned int m_nType;
    CScriptLocation* m_pLocation;
};
struct CNWSScriptVarTable {
    CNWSScriptVar* MatchIndex(unsigned int nId, unsigned short nNumber, unsigned int nType, int bCreate);
    void SetLocation(unsigned int nId, unsigned short nNumber, CScriptLocation cLocation);
};
void CNWSScriptVarTable::SetLocation(unsigned int nId, unsigned short nNumber, CScriptLocation cLocation) {
    CNWSScriptVar* pVar = MatchIndex(nId, nNumber, 5, 1);
    *pVar->m_pLocation = cLocation;
}
