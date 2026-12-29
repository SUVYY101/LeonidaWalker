#include "sky.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <thread>

static float difference(const float* a, const float* b) {
    float d=0;
    for(int i=0;i<3;++i) d+=std::abs(a[i]-b[i]);
    return d;
}
int main() {
    Sky sky, reference;
    sky.Update(10,0);
    float original[3];
    for(int i=0;i<3;++i) original[i]=sky.consts().sunDir[i];
    auto waitForUpdate=[&](float hour) {
        auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(30);
        while(std::chrono::steady_clock::now()<deadline) {
            if(sky.Update(hour,0)) return true;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return false;
    };
    sky.RotateLight(.7f,.2f);
    if(sky.Update(10,0) || difference(sky.consts().sunDir,original)<.1f) return 13;
    if(!waitForUpdate(10) || !sky.HasLightOverride()) return 1;
    if(difference(sky.consts().sunDir,original)<.1f) return 2;
    sky.ResetLight();
    if(!waitForUpdate(10) || sky.HasLightOverride()) return 3;
    if(difference(sky.consts().sunDir,original)>1e-5f) return 4;
    sky.RotateLight(.3f,.1f);
    if(!waitForUpdate(10)) return 5;
    sky.ResetLight(); // The time slider clears the manual lighting offset.
    if(!waitForUpdate(16)) return 6;
    reference.Update(16,0);
    if(difference(sky.consts().sunDir,reference.consts().sunDir)>1e-5f) return 7;
    // Rapid slider changes must settle on the final requested hour.
    sky.Update(17,0); sky.Update(18,0); sky.Update(19,0);
    Sky finalReference; finalReference.Update(19,0);
    auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(30);
    while(difference(sky.consts().sunDir,finalReference.consts().sunDir)>1e-5f &&
          std::chrono::steady_clock::now()<deadline) {
        sky.Update(19,0);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    if(difference(sky.consts().sunDir,finalReference.consts().sunDir)>1e-5f) return 8;
    Sky pole;
    pole.Update(10,0);
    auto settlePole=[&] {
        auto end=std::chrono::steady_clock::now()+std::chrono::seconds(30);
        while(std::chrono::steady_clock::now()<end) {
            if(pole.Update(10,0)) return true;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return false;
    };
    for(int i=0;i<20;++i) pole.RotateLight(0,.5f);
    if(!settlePole()) return 9;
    float peak=pole.consts().sunDir[2];
    pole.RotateLight(0,-.3f);
    if(!settlePole() || peak-pole.consts().sunDir[2]<.02f) return 10;
    for(int i=0;i<20;++i) pole.RotateLight(0,-.5f);
    if(!settlePole()) return 11;
    float low=pole.consts().sunDir[2];
    pole.RotateLight(0,.3f);
    if(!settlePole() || pole.consts().sunDir[2]-low<.02f) return 12;
    std::puts("Lighting override, reset, rapid time changes and elevation reversal passed");
}
