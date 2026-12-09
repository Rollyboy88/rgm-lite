/*
 * Credits:
 *
 * Octowolve - Mod menu: https://github.com/z3r0Sec/Substrate-Template-With-Mod-Menu
 * And hooking: https://github.com/z3r0Sec/Substrate-Hooking-Example
 * VanHoevenTR A.K.A Nixi: https://github.com/LGLTeam/VanHoevenTR_Android_Mod_Menu
 * MrIkso - Mod menu: https://github.com/MrIkso/FloatingModMenu
 * Rprop - https://github.com/Rprop/And64InlineHook
 * MJx0 A.K.A Ruit - KittyMemory: https://github.com/MJx0/KittyMemory
 * */
#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include "Includes/obfuscate.h"
#include "KittyMemory/MemoryPatch.h"
#include "Includes/Logger.h"
#include "Includes/Utils.h"
#include "Menu.h"
#include "Toast.h"
#include "Logger.h"

#if defined(__aarch64__) //Compile for arm64 lib only
#include <And64InlineHook/And64InlineHook.hpp>
#else //Compile for armv7 lib only. Do not worry about greyed out highlighting code, it still works

#include <Substrate/SubstrateHook.h>
#include <Substrate/CydiaSubstrate.h>

#endif

// fancy struct for patches for kittyMemory
struct My_Patches {
    // let's assume we have patches for these functions for whatever game
    // like show in miniMap boolean function
    MemoryPatch Antiban,Antiban2,Antiban3, Antenna, LessRecoil, NoRecoil,NoRecoil2,NoRecoil3, Aimbot,Aimbot2, SmallCross, Esp, Magic, Flash, Body, Sky, RemoveFog, VioletFog, Wide0,Wide1,Wide2,Wide3,Wide4,Wide5,Wide6,Wide7,Wide8,Wide9,Wide10; 
    // etc...
} rgmPatches;

bool feature1 = false, feature2 = false, feature3 = false, feature4 = false, feature5 = false, feature6 = false, feature7 = false, feature8 = false, feature9 = false, feature10 = false, feature11 = false, feature12 = false, feature13 = false, feature14 = false, loggedin = false, featureHookToggle = false;
int sliderValue = 1, dmgmul = 1, defmul = 1, valueFromInput;
void *instanceBtn;

// Function pointer splitted because we want to avoid crash when the il2cpp lib isn't loaded.
// If you putted getAbsoluteAddress here, the lib tries to read the address without il2cpp loaded,
// will result in a null pointer which will cause crash
// See https://guidedhacking.com/threads/android-function-pointers-hooking-template-tutorial.14771/
void (*AddMoneyExample)(void *instance, int amount);

//Target lib here
#define targetLibName OBFUSCATE("libUE4.so")

extern "C"
JNIEXPORT void JNICALL
Java_rgm_gaming_mod_Auth_Check(JNIEnv *env, jobject thiz) {
    loggedin = true;
}


extern "C" {
JNIEXPORT void JNICALL
Java_rgm_gaming_mod_Preferences_Changes(JNIEnv *env, jclass clazz, jobject obj,
                                        jint feature, jint value, jboolean boolean, jstring str) {

    const char *featureName = env->GetStringUTFChars(str, 0);

    LOGD(OBFUSCATE("Feature name: %d - %s | Value: = %d | Bool: = %d"), feature, featureName, value,
         boolean);

    //!!! BE CAREFUL NOT TO ACCIDENTLY REMOVE break; !!!//
    
    if(feature == 1) {
      feature1 = boolean;
      if (feature1) {
      if (rgmPatches.Antiban.Modify()) {
          rgmPatches.Antiban.get_CurrBytes().c_str();
          rgmPatches.Antiban.Modify();
          rgmPatches.Antiban2.get_CurrBytes().c_str();
          rgmPatches.Antiban2.Modify();
          rgmPatches.Antiban3.get_CurrBytes().c_str();}
          rgmPatches.Antiban3.Modify();}
      else {
      if (rgmPatches.Antiban.Restore()) { 
      rgmPatches.Antiban.get_CurrBytes().c_str();
      rgmPatches.Antiban.Restore();
      rgmPatches.Antiban2.get_CurrBytes().c_str();
      rgmPatches.Antiban2.Restore();
      rgmPatches.Antiban3.get_CurrBytes().c_str();}
      rgmPatches.Antiban3.Restore();}}
  /*
      else if(feature == 2) {
      feature2 = boolean;
      if (feature2) {
      if (rgmPatches.Antenna.Modify()) {
          rgmPatches.Antenna.get_CurrBytes().c_str();}
          rgmPatches.Antenna.Modify();}
      else {
      if (rgmPatches.Antenna.Restore()) {
          rgmPatches.Antenna.get_CurrBytes().c_str();}
          rgmPatches.Antenna.Restore();}}
          */
  else if(feature == 3) {
      feature3 = boolean;
      if (feature3) {
      if (rgmPatches.LessRecoil.Modify()) {
          rgmPatches.LessRecoil.get_CurrBytes().c_str();}
          rgmPatches.LessRecoil.Modify();}
      else {
      if (rgmPatches.LessRecoil.Restore()) {
          rgmPatches.LessRecoil.get_CurrBytes().c_str();}
          rgmPatches.LessRecoil.Restore();}}
          
     else if(feature == 4) {
      feature4 = boolean;
      if (feature4) {
      if (rgmPatches.NoRecoil.Modify()) {
          rgmPatches.NoRecoil.get_CurrBytes().c_str();
          rgmPatches.NoRecoil.Modify();
          rgmPatches.NoRecoil2.get_CurrBytes().c_str();
          rgmPatches.NoRecoil2.Modify();
          rgmPatches.NoRecoil3.get_CurrBytes().c_str();}
          rgmPatches.NoRecoil3.Modify();}
      else {
      if (rgmPatches.NoRecoil.Restore()) { 
      rgmPatches.NoRecoil.get_CurrBytes().c_str();
      rgmPatches.NoRecoil.Restore();
      rgmPatches.NoRecoil2.get_CurrBytes().c_str();
      rgmPatches.NoRecoil2.Restore();
      rgmPatches.NoRecoil3.get_CurrBytes().c_str();}
      rgmPatches.NoRecoil3.Restore();}}
      
      else if(feature == 5) {
      feature5 = boolean;
      if (feature5) {
      if (rgmPatches.Aimbot.Modify()) {
          rgmPatches.Aimbot.get_CurrBytes().c_str();
          rgmPatches.Aimbot.Modify();
          rgmPatches.Aimbot2.get_CurrBytes().c_str();}
          rgmPatches.Aimbot2.Modify();}
      else {
      if (rgmPatches.Aimbot.Restore()) {
          rgmPatches.Aimbot.get_CurrBytes().c_str();
          rgmPatches.Aimbot.Restore();
          rgmPatches.Aimbot2.get_CurrBytes().c_str();}
          rgmPatches.Aimbot2.Restore();}} 
          
  else if(feature == 6) {
      feature6 = boolean;
      if (feature6) {
      if (rgmPatches.SmallCross.Modify()) {
          rgmPatches.SmallCross.get_CurrBytes().c_str();}
          rgmPatches.SmallCross.Modify();}
      else {
      if (rgmPatches.SmallCross.Restore()) { 
      rgmPatches.SmallCross.get_CurrBytes().c_str();}
      rgmPatches.SmallCross.Restore();}}
           
  else if(feature == 7) {
      feature7 = boolean;
      if (feature7) {
      if (rgmPatches.Esp.Modify()) {
          rgmPatches.Esp.get_CurrBytes().c_str();}
          rgmPatches.Esp.Modify();}
      else {
      if (rgmPatches.Esp.Restore()) { 
      rgmPatches.Esp.get_CurrBytes().c_str();}
      rgmPatches.Esp.Restore();}}
      
               
  else if(feature == 8) {
      feature8 = boolean;
      if (feature8) {
      if (rgmPatches.Magic.Modify()) {
          rgmPatches.Magic.get_CurrBytes().c_str();}
          rgmPatches.Magic.Modify();}
      else {
      if (rgmPatches.Magic.Restore()) { 
      rgmPatches.Magic.get_CurrBytes().c_str();}
      rgmPatches.Magic.Restore();}}
      
      else if(feature == 9) {
      feature9 = boolean;
      if (feature9) {
      if (rgmPatches.Flash.Modify()) {
          rgmPatches.Flash.get_CurrBytes().c_str();}
          rgmPatches.Flash.Modify();}
      else {
      if (rgmPatches.Flash.Restore()) { 
      rgmPatches.Flash.get_CurrBytes().c_str();}
      rgmPatches.Flash.Restore();}}
      
      else if(feature == 10) {
      feature10 = boolean;
      if (feature10) {
      if (rgmPatches.Body.Modify()) {
          rgmPatches.Body.get_CurrBytes().c_str();}
          rgmPatches.Body.Modify();}
      else {
      if (rgmPatches.Body.Restore()) { 
      rgmPatches.Body.get_CurrBytes().c_str();}
      rgmPatches.Body.Restore();}}
      
      else if(feature == 11) {
      feature11 = boolean;
      if (feature11) {
      if (rgmPatches.Sky.Modify()) {
          rgmPatches.Sky.get_CurrBytes().c_str();}
          rgmPatches.Sky.Modify();}
      else {
      if (rgmPatches.Sky.Restore()) { 
      rgmPatches.Sky.get_CurrBytes().c_str();}
      rgmPatches.Sky.Restore();}}
      
      else if(feature == 12) {
      feature12 = boolean;
      if (feature12) {
      if (rgmPatches.RemoveFog.Modify()) {
          rgmPatches.RemoveFog.get_CurrBytes().c_str();}
          rgmPatches.RemoveFog.Modify();}
      else {
      if (rgmPatches.RemoveFog.Restore()) { 
      rgmPatches.RemoveFog.get_CurrBytes().c_str();}
      rgmPatches.RemoveFog.Restore();}}
      
      else if(feature == 13) {
      feature13 = boolean;
      if (feature13) {
      if (rgmPatches.VioletFog.Modify()) {
          rgmPatches.VioletFog.get_CurrBytes().c_str();}
          rgmPatches.VioletFog.Modify();}
      else {
      if (rgmPatches.VioletFog.Restore()) { 
      rgmPatches.VioletFog.get_CurrBytes().c_str();}
      rgmPatches.VioletFog.Restore();}}
      
   else if (feature == 14) {
     if (value == 0) {
     rgmPatches.Wide0.Restore();   
     } else if (value == 1) {
     rgmPatches.Wide1.Modify();
     } else if (value == 2) {
     rgmPatches.Wide2.Modify();  
     } else if (value == 3) {
     rgmPatches.Wide3.Modify();  
     } else if (value == 4) {
     rgmPatches.Wide4.Modify();  
     } else if (value == 5) {
     rgmPatches.Wide5.Modify();  
     } else if (value == 6) {
     rgmPatches.Wide6.Modify();  
     } else if (value == 7) {
     rgmPatches.Wide7.Modify();  
     } else if (value == 8) {
     rgmPatches.Wide8.Modify();  
     } else if (value == 9) {
     rgmPatches.Wide9.Modify();  
     } else if (value == 10) {
     rgmPatches.Wide10.Modify();  
}
}    
          
}
}
/* if(feature == 2) {
      feature2 = boolean;
      if (feature2) {
      if (rgmPatches.Logo1.Modify()) {
          rgmPatches.Logo1.get_CurrBytes().c_str();
          rgmPatches.Logo1.Modify();
          rgmPatches.Logo2.get_CurrBytes().c_str();}
          rgmPatches.Logo2.Modify();}
      else {
      if (rgmPatches.Logo1.Restore()) { 
      rgmPatches.Logo1.get_CurrBytes().c_str();
      rgmPatches.Logo1.Restore();
      rgmPatches.Logo2.get_CurrBytes().c_str();}
      rgmPatches.Logo2.Restore();}}
       /*   
 else if(feature == 7) {
      feature7 = boolean;
      if (feature7) {
      if (rgmPatches.Aim1.Modify()) {
          rgmPatches.Aim1.get_CurrBytes().c_str();
          rgmPatches.Aim1.Modify();
          rgmPatches.Aim2.get_CurrBytes().c_str();
          rgmPatches.Aim2.Modify();
          rgmPatches.Aim3.get_CurrBytes().c_str();}
          rgmPatches.Aim3.Modify();}
      else {
      if (rgmPatches.Aim1.Restore()) { 
      rgmPatches.Aim1.get_CurrBytes().c_str();
      rgmPatches.Aim1.Restore();
      rgmPatches.Aim2.get_CurrBytes().c_str();
      rgmPatches.Aim2.Restore();
      rgmPatches.Aim3.get_CurrBytes().c_str();}
      rgmPatches.Aim3.Restore();}}
      
     else if(feature == 3) {
      feature3 = boolean;
      if (feature3) {
      if (rgmPatches.Lobby1.Modify()) {
      rgmPatches.Lobby1.get_CurrBytes().c_str();
      rgmPatches.Lobby2.get_CurrBytes().c_str();
      rgmPatches.Lobby3.get_CurrBytes().c_str();
      rgmPatches.Lobby4.get_CurrBytes().c_str();
      rgmPatches.Lobby5.get_CurrBytes().c_str();
      rgmPatches.Lobby6.get_CurrBytes().c_str();
      rgmPatches.Lobby7.get_CurrBytes().c_str();
      rgmPatches.Lobby8.get_CurrBytes().c_str();
      rgmPatches.Lobby9.get_CurrBytes().c_str();
      rgmPatches.Lobby10.get_CurrBytes().c_str();}
      rgmPatches.Lobby1.Modify();
      rgmPatches.Lobby2.Modify();
      rgmPatches.Lobby3.Modify();
      rgmPatches.Lobby4.Modify();
      rgmPatches.Lobby5.Modify();
      rgmPatches.Lobby6.Modify();
      rgmPatches.Lobby7.Modify();
      rgmPatches.Lobby8.Modify();
      rgmPatches.Lobby9.Modify();
      rgmPatches.Lobby10.Modify();}
      else {
      if (rgmPatches.Lobby1.Restore()) {
      rgmPatches.Lobby1.get_CurrBytes().c_str();
      rgmPatches.Lobby2.get_CurrBytes().c_str();
      rgmPatches.Lobby3.get_CurrBytes().c_str();
      rgmPatches.Lobby4.get_CurrBytes().c_str();
      rgmPatches.Lobby5.get_CurrBytes().c_str();
      rgmPatches.Lobby6.get_CurrBytes().c_str();
      rgmPatches.Lobby7.get_CurrBytes().c_str();
      rgmPatches.Lobby8.get_CurrBytes().c_str();
      rgmPatches.Lobby9.get_CurrBytes().c_str();
      rgmPatches.Lobby10.get_CurrBytes().c_str();}
      rgmPatches.Lobby1.Restore();
      rgmPatches.Lobby2.Restore();
      rgmPatches.Lobby3.Restore();
      rgmPatches.Lobby4.Restore();
      rgmPatches.Lobby5.Restore();
      rgmPatches.Lobby6.Restore();
      rgmPatches.Lobby7.Restore();
      rgmPatches.Lobby8.Restore();
      rgmPatches.Lobby9.Restore();
      rgmPatches.Lobby10.Restore();}}
      */
/*else if(feature == 5) {
      feature5 = boolean;
      if (feature5) {
      if (rgmPatches.Flash.Modify()) {
          rgmPatches.Flash.get_CurrBytes().c_str();
          rgmPatches.Flash1.get_CurrBytes().c_str();
          rgmPatches.Flash2.get_CurrBytes().c_str();
          rgmPatches.Flash3.get_CurrBytes().c_str();
          rgmPatches.Flash4.get_CurrBytes().c_str();}
          rgmPatches.Flash.Modify();
          rgmPatches.Flash1.Modify();
          rgmPatches.Flash2.Modify();
          rgmPatches.Flash3.Modify();
          rgmPatches.Flash4.Modify();}
      else {
      if (rgmPatches.Flash.Restore()) {
          rgmPatches.Flash.get_CurrBytes().c_str();
          rgmPatches.Flash1.get_CurrBytes().c_str();
          rgmPatches.Flash2.get_CurrBytes().c_str();
          rgmPatches.Flash3.get_CurrBytes().c_str();
          rgmPatches.Flash4.get_CurrBytes().c_str();}
          rgmPatches.Flash.Restore();
          rgmPatches.Flash1.Restore();
          rgmPatches.Flash2.Restore();
          rgmPatches.Flash3.Restore();
          rgmPatches.Flash4.Restore();}}
          */

// ---------- Hooking ---------- //

bool (*old_get_BoolExample)(void *instance);

bool get_BoolExample(void *instance) {
    if (instance != NULL && featureHookToggle) {
        return true;
    }
    return old_get_BoolExample(instance);
}

float (*old_get_FloatExample)(void *instance);

float get_FloatExample(void *instance) {
    if (instance != NULL && sliderValue > 1) {
        return (float) sliderValue;
    }
    return old_get_FloatExample(instance);
}

void (*old_Update)(void *instance);

void Update(void *instance) {
    instanceBtn = instance;
    old_Update(instance);
}

// we will run our patches in a new thread so our while loop doesn't block process main thread
// Don't forget to remove or comment out logs before you compile it.

//KittyMemory Android Example: https://github.com/MJx0/KittyMemory/blob/master/Android/test/src/main.cpp
//Note: We use OBFUSCATE_KEY for offsets which is the important part xD

void *hack_thread(void *) {
    LOGI(OBFUSCATE("pthread called"));

    //Check if target lib is loaded
    ProcMap libUE4;
    do {
        libUE4 = KittyMemory::getLibraryMap("libUE4.so");
        sleep(1);
    } while(!libUE4.isValid());
    sleep(1);

 
     rgmPatches.Antiban = MemoryPatch("libUE4.so", 0x138, "\xAE\x1B\x00\x00\x00\x00\x00\x00", 8);
     rgmPatches.Antiban2 = MemoryPatch("libtersafe.so", 0x124, "\xAE\x1B\x00\x00\x70\x6F\x00\x00", 8);
     rgmPatches.Antiban3 = MemoryPatch("libBugly.so", 0x120, "\xAE\x1B\x00\x00\x78\x0A\x00\x00", 8);

     rgmPatches.LessRecoil = MemoryPatch("libUE4.so", 0xDA5734, "\x00\x00\x00\x00\x71\x00\x00\xAA", 8);
     
     rgmPatches.NoRecoil = MemoryPatch("libUE4.so", 0xDA5734, "\x00\x00\x00\x00\x71\x00\x00\xAA", 8);
     rgmPatches.NoRecoil2 = MemoryPatch("libUE4.so", 0x2626B60, "\x00\x00\x00\x00\x00\x00\x00\x43", 8);
     rgmPatches.NoRecoil3 = MemoryPatch("libUE4.so", 0x26A2DDC, "\x00\x00\x00\x00\x1E\xFF\x2F\xE1", 8);
     
     rgmPatches.Aimbot = MemoryPatch("libUE4.so", 0x193A69C, "\x00\x00\x00\x00\x10\xFA\xF1\xEE", 8);
     rgmPatches.Aimbot2 = MemoryPatch("libUE4.so", 0x3B20A48, "\x00\x00\x00\x00\x10\xFA\xF1\xEE", 8);
 
     rgmPatches.SmallCross = MemoryPatch("libUE4.so", 0xDA5C20, "\x00\x00\xB4\x42\x02\x8B\xBD\xEC", 8);
   
     rgmPatches.Esp = MemoryPatch("libUE4.so", 0xBD011C, "\x00\x00\x00\x00\x08\x20\x9B\xE5", 8);
   
     rgmPatches.Magic = MemoryPatch("libUE4.so", 0x2A2F150, "\x00\x00\x48\x42\x24\xAF\x5F\x02", 8);
   
     rgmPatches.Flash = MemoryPatch("libUE4.so", 0x2C19B24, "\x00\x00\x10\x41\x2D\x43\x1C\xEB", 8);
   
     rgmPatches.Body = MemoryPatch("libUE4.so", 0x2164244, "00 00 00", 8);
   
     rgmPatches.Sky = MemoryPatch("libUE4.so", 0x28E5D0C, "\xB4\xC6\x27\xB7\x00\x00\x00\x00", 8);
     
     rgmPatches.RemoveFog = MemoryPatch("libUE4.so", 0x206A8B0, "\x00\x00\x00\x00\x00\x00\x95\xE7", 8);
     
     rgmPatches.VioletFog = MemoryPatch("libUE4.so", 0x206A8B4, "\x00\x00\x00\x00\x34\x00\x8D\xE5", 8);
     
   rgmPatches.Wide0 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\xB4\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide1 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\xAA\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide2 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\xA0\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide3 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x9B\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide4 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x96\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide5 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x91\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide6 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x8C\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide7 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x82\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide8 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x5C\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide9 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\x48\x43\xA4\xCC\x7A\x02", 8);
   rgmPatches.Wide10 = MemoryPatch("libUE4.so", 0x26A5CC0, "\x00\x00\xB4\x43\xA4\xCC\x7A\x02", 8);
    
 
    return NULL;
}

void *new_thread(void *) {
    do {
        sleep(1);
    } while (!loggedin);

    LOGD("Logged in!");

    return NULL;
}

//No need to use JNI_OnLoad, since we don't use JNIEnv
//We do this to hide OnLoad from disassembler
__attribute__((constructor))
void lib_main() {
    // Create a new thread so it does not block the main thread, means the game would not freeze
    pthread_t ptid;
    pthread_create(&ptid, NULL, hack_thread, NULL);
}

/*
JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *globalEnv;
    vm->GetEnv((void **) &globalEnv, JNI_VERSION_1_6);

    return JNI_VERSION_1_6;
}
 */
