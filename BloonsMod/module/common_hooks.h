#pragma once
#include "ModuleManager.h"
#include "game_state.h"

namespace common_hooks
{
    static Il2CppImage* assembly_csharp;

    inline void init()
    {
        // set assembly csharp image
        assembly_csharp = il2utils::resolve_image("Assembly-CSharp.dll");
    }
}
