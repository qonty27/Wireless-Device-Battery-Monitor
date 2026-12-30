#include "../src/earbud_display.h"
#include <cstdio>

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "Failed: %s\n", #expr); return 1; } } while (0)

int main() {
    using namespace earbud_display;
    CHECK(FromSetting(0) == Mode::Single);
    CHECK(FromSetting(1) == Mode::Separate);
    CHECK(FromSetting(2) == Mode::PairAndCase);
    CHECK(FromSetting(99) == Mode::Separate);

    BatteryComponent left{L"Left", 82}, right{L"Right", 95};
    CHECK(Pair(left, right).percent == 82);
    CHECK(Pair(right, left).percent == 82);
    CHECK(Pair(left, {}).percent == 82);
    CHECK(Pair({}, right).percent == 95);
    CHECK(Pair({}, {}).percent == -1);
    right.percent = 0;
    CHECK(Pair(left, right).percent == 0);

    left.charging = true;
    CHECK(!Pair(left, right).charging);
    right.charging = true;
    CHECK(Pair(left, right).charging);
    left = {L"Left", 100, false, true};
    CHECK(Pair(left, right).charging);
    CHECK(!Pair(left, right).full);
    right.percent = 100;
    CHECK(Pair(left, right).full);
    CHECK(!Pair(left, right).charging);

    left = {L"Left", 100, false, false};
    right = {L"Right", 100, true, false};
    CHECK(!Pair(left, right).full && !Pair(left, right).charging);

    right.percent = 75;
    CHECK(Pair({}, right).percent == 75 && Pair({}, right).charging);
    CHECK(Pair(right, {}).percent == 75 && Pair(right, {}).charging);
    CHECK(!Pair({}, right).full && !Pair(right, {}).full);
    CHECK(Pair({L"Left", 0}, {}).percent == 0);
    return 0;
}
