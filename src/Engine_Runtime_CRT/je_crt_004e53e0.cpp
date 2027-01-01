// Function: je_crt_004e53e0
// Address:  0x004e53e0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:48:58.146Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e53e0
/*
 * Notes:
 * Engine_Runtime_CRT helper that looks up a 2DA column by name and forwards the resulting index into a backup/grid writer. ABI is thiscall with three stack arguments and ret 0xC: arg1 is the C2DA table, arg2 is an integer key/row, arg3 is a C string column name. The function constructs a 12-byte CExoString local from arg3 via je_crt_006534b0, calls C2DA::GetColumnIndex (je_res_00658040) with that string, saves the returned column index, and destroys the string with je_render_005a1a50 before calling je_game_004e5120. That callee reads grid cells and push_backs a 16-byte backup record. EH state 0 covers the live string; the scoped block is required so the destructor runs before Apply. The local frame is 0xC bytes. Callers include je_crt_004e5830. Modders renaming 2DA columns must keep the case-insensitive lookup; a missing column returns the table's usual not-found index and is still forwarded. The string must be destroyed before Apply because Apply may reuse stack or allocator state. Passing a null column name constructs an empty CExoString and typically yields a failed lookup.
 */

class CStr4e53e0 {
public:
    char* m_s;
    unsigned int m_n;
    int m_t;
    CStr4e53e0(const char* sz);
    ~CStr4e53e0();
};
class CTable4e53e0 {
public:
    int Find(CStr4e53e0* pStr);
};
class CLookup4e53e0 {
public:
    void Apply(CTable4e53e0* pTable, int nKey, int nVal);
    void Lookup(CTable4e53e0* pTable, int nKey, const char* sz);
};
void CLookup4e53e0::Lookup(CTable4e53e0* pTable, int nKey, const char* sz) {
    int nVal;
    {
        CStr4e53e0 s(sz);
        nVal = pTable->Find(&s);
    }
    Apply(pTable, nKey, nVal);
}
