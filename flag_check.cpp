#include "src/krispy_menu.cpp"
#include "src/flags.h"
#include <cstdio>

int wmain() {
    using namespace kmenu;
    const wchar_t* codes[] = { L"en", L"ar", L"cs", L"de", L"es", L"fa", L"fr", L"he", L"hu", L"id", L"it-it", L"ja", L"ko", L"nl", L"pl", L"pt-br", L"ro", L"ru", L"sv", L"th", L"tr", L"uk", L"vi", L"zh-cn", L"zh-tw" };
    unsigned total = 0, rejected = 0;
    for (int round = 0; round < 4; ++round) {
        Menu menu;
        menu.menu = CreatePopupMenu();
        if (!menu.menu) return 1;
        g_menu = &menu;
        UINT id = 0;
        for (auto code : codes) {
            HBITMAP flag = LanguageFlag(code);
            if (!flag || !AppendMenuW(menu.menu, MF_STRING, ++id, code)) return 2;
            MENUITEMINFOW mi{sizeof(mi)};
            mi.fMask = MIIM_BITMAP;
            mi.hbmpItem = flag;
            if (!SetMenuItemInfoW(menu.menu, id, FALSE, &mi)) return 3;
        }
        AppendMenuW(menu.menu, MF_STRING, ++id, L"no flag");
        Level level;
        level.menu = menu.menu;
        Read(level);
        if (level.rows.size() != id || level.rows.back().bmp) return 4;
        for (UINT i = 0; i + 1 < id; ++i) {
            auto bmp = level.rows[i].bmp;
            if (!bmp || GetObjectType(bmp) != OBJ_BITMAP) return 5;
            if ((INT_PTR)bmp <= 11) ++rejected;
            kui::Canvas cv(64,64,1 + round * 0.25f);
            cv.Clear(0);
            Picture(cv, bmp, 1, 1, 16);
            unsigned painted = 0;
            for (int j = 0; j < cv.w * cv.h; ++j) if (cv.px[j]) ++painted;
            if (painted < 50) { printf("Missing flag at index %u\n",i); return 6; }
            ++total;
        }
        DestroyMenu(menu.menu);
        g_menu = nullptr;
    }
    printf("Rendered %u flags; old signed filter would reject %u\n", total, rejected);
    return 0;
}
