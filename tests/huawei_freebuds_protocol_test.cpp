// Portable regression tests for the FreeBuds 6 read-only SPP parser.
#include "../src/drivers/huawei_freebuds_protocol.h"
#include "../src/drivers/bt_session_gate.h"
#include <cassert>
#include <cstdint>
#include <vector>
using namespace huawei_freebuds;

static std::vector<std::uint8_t> Frame(std::uint8_t command, int left, int right, int box) {
    std::vector<std::uint8_t> p{0x5a,0,13,0,1,command,2,3,
        static_cast<std::uint8_t>(left),static_cast<std::uint8_t>(right),
        static_cast<std::uint8_t>(box),3,3,0,1,1,0,0};
    auto crc = Crc(p.data(), p.size()-2);
    p[p.size()-2] = static_cast<std::uint8_t>(crc >> 8);
    p.back() = static_cast<std::uint8_t>(crc);
    return p;
}
int main() {
    const std::uint8_t known[] = {'1','2','3','4','5','6','7','8','9'};
    assert(Crc(known,sizeof(known)) == 0x31c3);
    const auto query = Query();
    assert(query.size() == 14 && query[2] == 9 && query[5] == 8);
    assert(Crc(query.data(),12) == ((query[12] << 8) | query[13]));
    assert(Matches(L"HUAWEI FreeBuds 6") && Matches(L"FreeBuds 6"));
    assert(!Matches(L"HUAWEI FreeBuds 6i") && !Matches(L"FreeBuds Pro 6"));
    Battery b;
    auto frame = Frame(8,90,80,65);
    assert(FindBattery(frame.data(),frame.size(),b));
    assert(b.level[0] == 90 && b.level[1] == 80 && b.level[2] == 65);
    assert(!b.charging[0] && b.charging[1] && b.charging[2]);
    assert(!FindBattery(frame.data(),frame.size()-1,b));
    frame.back() ^= 1;
    assert(!FindBattery(frame.data(),frame.size(),b));
    frame = Frame(0x27,0,255,100);
    std::vector<std::uint8_t> stream{0x99,0x5a,0xff,0xff};
    stream.insert(stream.end(),frame.begin(),frame.end());
    assert(FindBattery(stream.data(),stream.size(),b));
    assert(b.level[0] == -1 && b.level[1] == -1 && b.level[2] == 100);
    frame = Frame(8,90,80,0);
    assert(FindBattery(frame.data(),frame.size(),b));
    assert(b.level[2] == -1 && b.level[0] == 90);
    frame = Frame(8,0,0,0);
    assert(!FindBattery(frame.data(),frame.size(),b));
    frame = Frame(8,90,80,101);
    assert(FindBattery(frame.data(),frame.size(),b) && b.level[2] == -1);
    frame = Frame(9,90,80,65);
    assert(!FindBattery(frame.data(),frame.size(),b));
    frame = Frame(8,90,80,65);
    frame[7] = 4; // malformed TLV length with a valid CRC
    { auto crc = Crc(frame.data(), frame.size()-2);
      frame[frame.size()-2] = static_cast<std::uint8_t>(crc >> 8);
      frame.back() = static_cast<std::uint8_t>(crc); }
    assert(!FindBattery(frame.data(),frame.size(),b));
    // The existing gate must invalidate stale data after failure or disconnect.
    bt_session::Gate<Battery> gate;
    const std::uint64_t addr = 0x123456;
    assert(gate.MayOpen(addr,1000));
    gate.Succeeded(addr,1000,b);
    assert(!gate.MayOpen(addr,1001) && gate.Last(addr));
    gate.Failed(addr,1000+bt_session::kMinGapMs);
    assert(!gate.Last(addr));
    gate.Keep({});
    assert(gate.MayOpen(addr,1001));
}
