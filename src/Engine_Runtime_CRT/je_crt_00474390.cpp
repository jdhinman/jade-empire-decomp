// Function: je_crt_00474390
// Address:  0x00474390 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:55:30.870Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474390
/*
 * Notes:
 * Small cdecl helper with two arguments: a dword and an object pointer. It calls the object's virtual slot +0x38 with the addresses of two int locals, then calls slot +0x3c with the helper's first argument and the second of the two values just read. In effect it keeps one half of the pair and replaces the other half. The first value read back is not used. Both locals share stack space economically: one takes the pushed ecx slot and the other reuses the object parameter's home slot, which is why the listing looks as if the address of the parameter is being passed. The class and method names are inferred from the get-then-set pattern; the meaning of the pair is not known from this listing.
 */

class CScriptValueStack {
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
    virtual void GetEntry(int* pType, int* pValue);
    virtual void SetEntry(int nType, int nValue);
};

void CopyEntryWithType(int nType, CScriptValueStack* pStack) {
    int nOldType;
    int nValue;
    pStack->GetEntry(&nOldType, &nValue);
    pStack->SetEntry(nType, nValue);
}
