#include <string>
#include <map>
#include <cassert>
enum class DeviceKind {Phone, Keyboard, Touchpad, Mouse, Gamepad, Headset, Other};
DeviceKind KindFromCategory(const std::wstring& c) {
    if (c == L"Communication.Phone" ||
        c.rfind(L"Communication.Phone.", 0) == 0)
        return DeviceKind::Phone;
    if (c == L"Input.Keyboard") return DeviceKind::Keyboard;
    if (c == L"Input.Touchpad" || c.rfind(L"Input.Digitizer.Touchpad", 0) == 0) return DeviceKind::Touchpad;
    if (c == L"Input.Mouse") return DeviceKind::Mouse;
    if (c == L"Input.Gaming") return DeviceKind::Gamepad;
    if (c.rfind(L"Communication.Headset", 0) == 0 || c == L"Audio.Headphones") return DeviceKind::Headset;
    return DeviceKind::Other;
}
DeviceKind run0(std::wstring a,std::wstring b){
std::map<std::wstring,std::wstring> containerCat;
std::wstring cid=L"same";
for(auto cat:{a,b}){            if (!cat.empty()) containerCat[cid] = cat;}
return KindFromCategory(containerCat[cid]);}
DeviceKind run1(std::wstring a,std::wstring b){
std::map<std::wstring,std::wstring> containerCat;
std::wstring cid=L"same";
for(auto cat:{a,b}){            if (KindFromCategory(cat) != DeviceKind::Other) containerCat[cid] = cat;}
return KindFromCategory(containerCat[cid]);}
int main(){
assert(run0(L"Communication.Phone",L"Unknown")==DeviceKind::Other);
for(auto c:{L"Communication.Phone",L"Communication.Phone.Cell",L"Input.Keyboard",L"Input.Mouse",L"Input.Gaming",L"Audio.Headphones",L"Input.Touchpad"})
for(auto u:{L"",L"Unknown",L"Unrecognized"}){
assert(run1(c,u)==KindFromCategory(c));assert(run1(u,c)==KindFromCategory(c));}
assert(run1(L"Unknown",L"")==DeviceKind::Other);
assert(run1(L"Input.Mouse",L"Input.Keyboard")==DeviceKind::Keyboard);
}