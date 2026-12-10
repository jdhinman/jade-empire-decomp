// Function: je_res_0065c870
// Address:  0x0065c870 (3046 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:36:01.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c870
/*
 * Notes:
 * CExoResMan::CreateResTypeTable (VA 0x0065c870, 3,046 B, Resource_Scripting.cpp) initializes the Aurora Engine resource manager's master lookup table mapping numeric 16-bit resource type identifiers (RESID) to their 3-character file extension strings.
 * 
 * Struct layout & fields (CExoResMan):
 * - +0x18 (int m_nTotalResTypes): set to 0x65 (101 entries, indices 0..100).
 * - +0x1c (unsigned short* m_pResTypes): dynamically allocated array of 101 16-bit resource type codes (0xca bytes via operator new[]).
 * - +0x20 (CExoString* m_pResTypeStrings): dynamically allocated array of 101 CExoString objects (12 bytes each, EH-protected via __ehvec_ctor / __ehvec_dtor with single SEH state 0 during construction).
 * 
 * Algorithm & behavior:
 * Populates parallel arrays using a sequential index counter i starting at 0, assigning m_pResTypes[i] and m_pResTypeStrings[i++] for all 100 registered Aurora / Jade Empire resource formats (from 0x0000 "res", 0x0001 "bmp", 0x0002 "mve", 0x0003 "tga", 0x0004 "wav" through Jade Empire-specific types like 0x0bd5 "abc", 0x0bd6 "sbm", 0x0bd7 "ttc"), followed by the terminal sentinel entry at index 100 (0xffff with empty extension "").
 * 
 * Modding notes & compiler codegen:
 * Modders adding custom resource types to Jade Empire's RIM/ERF/BIF loaders must expand m_nTotalResTypes and register new ID/extension pairs before the 0xffff sentinel. Under MSVC 7.1 /O2, using a local post-incremented index (m_pResTypeStrings[i++]) for entries 0..99 and plain m_pResTypeStrings[i] on the final sentinel reproduces both the shrink-wrapped push/pop ebx around __ehvec_ctor and the exact add ecx, offset vs push str instruction scheduling across all 649 instructions.
 */

#include <stddef.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
};

struct CExoResMan {
    unsigned char m_pad00[0x18];
    int m_nTotalResTypes;           // 0x18
    unsigned short* m_pResTypes;    // 0x1c
    CExoString* m_pResTypeStrings;  // 0x20

    void CreateResTypeTable();
};

void CExoResMan::CreateResTypeTable() {
    m_nTotalResTypes = 0x65;
    m_pResTypes = new unsigned short[0x65];
    m_pResTypeStrings = new CExoString[m_nTotalResTypes];

    int i = 0;
    m_pResTypes[i] = 0x0;
    m_pResTypeStrings[i++] = "res";
    m_pResTypes[i] = 0x1;
    m_pResTypeStrings[i++] = "bmp";
    m_pResTypes[i] = 0x2;
    m_pResTypeStrings[i++] = "mve";
    m_pResTypes[i] = 0x3;
    m_pResTypeStrings[i++] = "tga";
    m_pResTypes[i] = 0x4;
    m_pResTypeStrings[i++] = "wav";
    m_pResTypes[i] = 0x5;
    m_pResTypeStrings[i++] = "wfx";
    m_pResTypes[i] = 0x7;
    m_pResTypeStrings[i++] = "ini";
    m_pResTypes[i] = 0x8;
    m_pResTypeStrings[i++] = "mp3";
    m_pResTypes[i] = 0x9;
    m_pResTypeStrings[i++] = "mpg";
    m_pResTypes[i] = 0xa;
    m_pResTypeStrings[i++] = "txt";
    m_pResTypes[i] = 0xb;
    m_pResTypeStrings[i++] = "pvd";
    m_pResTypes[i] = 0x270f;
    m_pResTypeStrings[i++] = "key";
    m_pResTypes[i] = 0x270e;
    m_pResTypeStrings[i++] = "bif";
    m_pResTypes[i] = 0x270d;
    m_pResTypeStrings[i++] = "erf";
    m_pResTypes[i] = 0x270c;
    m_pResTypeStrings[i++] = "ids";
    m_pResTypes[i] = 0x7d0;
    m_pResTypeStrings[i++] = "plh";
    m_pResTypes[i] = 0x7d1;
    m_pResTypeStrings[i++] = "tex";
    m_pResTypes[i] = 0x7d2;
    m_pResTypeStrings[i++] = "mdl";
    m_pResTypes[i] = 0x7d3;
    m_pResTypeStrings[i++] = "thg";
    m_pResTypes[i] = 0x7d5;
    m_pResTypeStrings[i++] = "fnt";
    m_pResTypes[i] = 0x7d7;
    m_pResTypeStrings[i++] = "lua";
    m_pResTypes[i] = 0x7d8;
    m_pResTypeStrings[i++] = "slt";
    m_pResTypes[i] = 0x7d9;
    m_pResTypeStrings[i++] = "nss";
    m_pResTypes[i] = 0x7da;
    m_pResTypeStrings[i++] = "ncs";
    m_pResTypes[i] = 0x7db;
    m_pResTypeStrings[i++] = "mod";
    m_pResTypes[i] = 0x7dc;
    m_pResTypeStrings[i++] = "are";
    m_pResTypes[i] = 0x7dd;
    m_pResTypeStrings[i++] = "set";
    m_pResTypes[i] = 0x7de;
    m_pResTypeStrings[i++] = "ifo";
    m_pResTypes[i] = 0x7e0;
    m_pResTypeStrings[i++] = "wok";
    m_pResTypes[i] = 0x7e1;
    m_pResTypeStrings[i++] = "2da";
    m_pResTypes[i] = 0x7e2;
    m_pResTypeStrings[i++] = "tlk";
    m_pResTypes[i] = 0x7e6;
    m_pResTypeStrings[i++] = "txi";
    m_pResTypes[i] = 0x7e7;
    m_pResTypeStrings[i++] = "git";
    m_pResTypes[i] = 0x7e8;
    m_pResTypeStrings[i++] = "itm";
    m_pResTypes[i] = 0x7ea;
    m_pResTypeStrings[i++] = "cre";
    m_pResTypes[i] = 0x7ed;
    m_pResTypeStrings[i++] = "dlg";
    m_pResTypes[i] = 0x7ee;
    m_pResTypeStrings[i++] = "pal";
    m_pResTypes[i] = 0x7ef;
    m_pResTypeStrings[i++] = "trg";
    m_pResTypes[i] = 0x7f1;
    m_pResTypeStrings[i++] = "dds";
    m_pResTypes[i] = 0x7f2;
    m_pResTypeStrings[i++] = "snd";
    m_pResTypes[i] = 0x7f4;
    m_pResTypeStrings[i++] = "ltr";
    m_pResTypes[i] = 0x7f5;
    m_pResTypeStrings[i++] = "gff";
    m_pResTypes[i] = 0x7f6;
    m_pResTypeStrings[i++] = "fac";
    m_pResTypes[i] = 0x7f7;
    m_pResTypeStrings[i++] = "enc";
    m_pResTypes[i] = 0x7f8;
    m_pResTypeStrings[i++] = "con";
    m_pResTypes[i] = 0x7f9;
    m_pResTypeStrings[i++] = "dor";
    m_pResTypes[i] = 0x7fb;
    m_pResTypeStrings[i++] = "pla";
    m_pResTypes[i] = 0x7fd;
    m_pResTypeStrings[i++] = "dft";
    m_pResTypes[i] = 0x7fe;
    m_pResTypeStrings[i++] = "gic";
    m_pResTypes[i] = 0x7ff;
    m_pResTypeStrings[i++] = "gui";
    m_pResTypes[i] = 0x800;
    m_pResTypeStrings[i++] = "css";
    m_pResTypes[i] = 0x801;
    m_pResTypeStrings[i++] = "ccs";
    m_pResTypes[i] = 0x802;
    m_pResTypeStrings[i++] = "mer";
    m_pResTypes[i] = 0x804;
    m_pResTypeStrings[i++] = "dwk";
    m_pResTypes[i] = 0x805;
    m_pResTypeStrings[i++] = "pwk";
    m_pResTypes[i] = 0x806;
    m_pResTypeStrings[i++] = "gen";
    m_pResTypes[i] = 0x808;
    m_pResTypeStrings[i++] = "jrl";
    m_pResTypes[i] = 0x809;
    m_pResTypeStrings[i++] = "sav";
    m_pResTypes[i] = 0x80a;
    m_pResTypeStrings[i++] = "way";
    m_pResTypes[i] = 0x80b;
    m_pResTypeStrings[i++] = "4pc";
    m_pResTypes[i] = 0x80c;
    m_pResTypeStrings[i++] = "ssf";
    m_pResTypes[i] = 0x80d;
    m_pResTypeStrings[i++] = "hak";
    m_pResTypes[i] = 0x80e;
    m_pResTypeStrings[i++] = "nwm";
    m_pResTypes[i] = 0x80f;
    m_pResTypeStrings[i++] = "bik";
    m_pResTypes[i] = 0x810;
    m_pResTypeStrings[i++] = "min";
    m_pResTypes[i] = 0x811;
    m_pResTypeStrings[i++] = "ndb";
    m_pResTypes[i] = 0x812;
    m_pResTypeStrings[i++] = "xwb";
    m_pResTypes[i] = 0x813;
    m_pResTypeStrings[i++] = "xsb";
    m_pResTypes[i] = 0x814;
    m_pResTypeStrings[i++] = "bin";
    m_pResTypes[i] = 0xbb8;
    m_pResTypeStrings[i++] = "lyt";
    m_pResTypes[i] = 0xbb9;
    m_pResTypeStrings[i++] = "vis";
    m_pResTypes[i] = 0xbba;
    m_pResTypeStrings[i++] = "rim";
    m_pResTypes[i] = 0xbbc;
    m_pResTypeStrings[i++] = "lip";
    m_pResTypes[i] = 0xbbd;
    m_pResTypeStrings[i++] = "xmv";
    m_pResTypes[i] = 0xbbe;
    m_pResTypeStrings[i++] = "wma";
    m_pResTypes[i] = 0xbbf;
    m_pResTypeStrings[i++] = "cwd";
    m_pResTypes[i] = 0xbc0;
    m_pResTypeStrings[i++] = "pro";
    m_pResTypes[i] = 0xbc1;
    m_pResTypeStrings[i++] = "aoe";
    m_pResTypes[i] = 0xbc2;
    m_pResTypeStrings[i++] = "mat";
    m_pResTypes[i] = 0xbc3;
    m_pResTypeStrings[i++] = "mab";
    m_pResTypes[i] = 0xbc4;
    m_pResTypeStrings[i++] = "qst";
    m_pResTypes[i] = 0xbc5;
    m_pResTypeStrings[i++] = "sto";
    m_pResTypes[i] = 0xbc6;
    m_pResTypeStrings[i++] = "apl";
    m_pResTypes[i] = 0xbc7;
    m_pResTypeStrings[i++] = "hex";
    m_pResTypes[i] = 0xbc8;
    m_pResTypeStrings[i++] = "mdx";
    m_pResTypes[i] = 0xbc9;
    m_pResTypeStrings[i++] = "txb";
    m_pResTypes[i] = 0xbca;
    m_pResTypeStrings[i++] = "tpc";
    m_pResTypes[i] = 0xbcb;
    m_pResTypeStrings[i++] = "cam";
    m_pResTypes[i] = 0xbcc;
    m_pResTypeStrings[i++] = "spt";
    m_pResTypes[i] = 0xbcd;
    m_pResTypeStrings[i++] = "sty";
    m_pResTypes[i] = 0xbce;
    m_pResTypeStrings[i++] = "fsm";
    m_pResTypes[i] = 0xbcf;
    m_pResTypeStrings[i++] = "art";
    m_pResTypes[i] = 0xbd0;
    m_pResTypeStrings[i++] = "amp";
    m_pResTypes[i] = 0xbd1;
    m_pResTypeStrings[i++] = "cwa";
    m_pResTypes[i] = 0xbd2;
    m_pResTypeStrings[i++] = "xls";
    m_pResTypes[i] = 0xbd3;
    m_pResTypeStrings[i++] = "spf";
    m_pResTypes[i] = 0xbd4;
    m_pResTypeStrings[i++] = "bip";
    m_pResTypes[i] = 0xbd5;
    m_pResTypeStrings[i++] = "abc";
    m_pResTypes[i] = 0xbd6;
    m_pResTypeStrings[i++] = "sbm";
    m_pResTypes[i] = 0xbd7;
    m_pResTypeStrings[i++] = "ttc";
    m_pResTypes[i] = 0xffff;
    m_pResTypeStrings[i] = "";
}
