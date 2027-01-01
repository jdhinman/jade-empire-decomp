// Function: je_render_005bed70
// Address:  0x005bed70 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:32.741Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bed70
/*
 * Notes:
 * sub_005BED70 inserts a named renderer item into a global sorted pointer list. Arguments are the item pointer, low index, and high index. If high is already below low it inserts at low without searching. Otherwise it binary-searches using case-insensitive compare of the query name at item+8 against each table entry's inline name at +8. A compare less than zero walks left; otherwise it walks right, so equal names insert after existing equals. After the loop it calls the array Insert helper with the item reference and the insertion index. Caller 0x005BEDD0 uses this while registering model nodes. Cdecl, caller cleans the stack. Modders changing the name offset must keep the +8 add on both the query and table entries.
 */

#include "je_common.h"

extern "C" int __cdecl stricmp_jb(const char* a, const char* b);

struct NamedItem {
    int field_0;
    int field_4;
    char name[1];
};

struct PtrArray {
    NamedItem** data;
    int count;
    int capacity;
    void Insert(NamedItem* const& item, int index);
};

extern NamedItem** g_namedItems;
extern PtrArray g_namedList;

void __cdecl sub_005bed70(NamedItem* item, int low, int high) {
    if (high >= low) {
        const char* key = item->name;
        do {
            int mid = (low + high) / 2;
            int cmp = stricmp_jb(key, g_namedItems[mid]->name);
            if (cmp < 0) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } while (high >= low);
    }
    g_namedList.Insert(item, low);
}
