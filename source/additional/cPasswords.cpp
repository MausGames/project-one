///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#include "main.h"

coreBool     g_bCheatP1       = false;
eCheatRender g_eCheatRender   = CHEAT_RENDER_DEFAULT;
coreBool     g_bCheatOverdraw = false;


// ****************************************************************
// 
coreBool ApplyPassword(const coreChar* pcText)
{
    coreBool bRestart = false;

    // 
    ASSERT(pcText && coreData::StrIsUpper(pcText))
    const coreUint64 iHash = coreHashXXH64(pcText);

    // 
    switch(iHash)
    {
    // ZINNOBER red
    case 18123262277673915876u:
        {
            for(coreUintW i = 0u; i < SAVE_MISSIONS; ++i) g_pSave->EditProgress()->aiAdvance[i] = MAX(g_pSave->EditProgress()->aiAdvance[i], 7u);

            ADD_BIT_EX(g_pSave->EditProgress()->aiState, STATE_FULL_ACCESS)
        }
        break;

    // INDIGO blue
    case 13535575702665342035u:
        {
            std::memset(g_pSave->EditProgress()->aiFragment, 1, sizeof(g_pSave->EditProgress()->aiFragment));
        }
        break;

    // SEPIA brown
    case 4083581750562567063u:
        {
            g_pSave->EditProgress()->bFirstPlay   = true;
            g_pSave->EditProgress()->aiAdvance[0] = 0u;

            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_VIRIDO)
            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_NEVO)
            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_HARENA)
            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_RUTILUS)
            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_GELU)
            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_CALOR)
            REMOVE_BIT_EX(g_pSave->EditProgress()->aiState, STATE_STORY_MUSCUS)

            bRestart = true;
        }
        break;

    // SAFRAN orange
    case 12809514335711897236u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_MIRRORMODE))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_MAIN_CONFIG)
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_CONFIG_GAME)
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_CONFIG_MIRRORMODE)
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_MIRRORMODE)
        }
        break;

    // FUCHSIN pink
    case 17376649531488240964u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_GAMESPEEDUP))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_MAIN_START)
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_ARMORY_GAMESPEED)
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_GAMESPEEDUP)
        }
        break;

    // GAMBOGE yellow
    case 14976658933825851731u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_POWERSHIELD))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_MAIN_START)
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_ARMORY_SHIELD)
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_POWERSHIELD)
        }
        break;

    // ISABELLINE white
    case 9718367774700741137u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_MUSICBOX))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_EXTRA_MUSICBOX)   // # only
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_MUSICBOX)
        }
        break;

    // MAUVE purple
    case 11137863330129252440u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_WEAPON_PULSE))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_MAIN_START)
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_ARMORY_WEAPON)
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_WEAPON_PULSE)
        }
        break;

    // JADE green
    case 2924535458287069379u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_WEAPON_WAVE))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_MAIN_START)
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_ARMORY_WEAPON)
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_WEAPON_WAVE)
        }
        break;

    // OBSIDIAN black
    case 4726416556452842970u:
        {
            std::memset(g_pSave->EditProgress()->aiUnlock, 0, sizeof(g_pSave->EditProgress()->aiUnlock));

            bRestart = true;
        }
        break;

    // SELADON green
    case 2162088830537969827u:
        {
            g_bCheatP1 = true;
        }
        break;

    // UMBER brown
    case 5118544289638048171u:
        {
            if(!HAS_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_RENDERSTYLE))
            {
                ADD_BIT_EX(g_pSave->EditProgress()->aiNew, NEW_EXTRA_RENDERSTYLE)   // # only
            }
            ADD_BIT_EX(g_pSave->EditProgress()->aiUnlock, UNLOCK_RENDERSTYLE)
        }
        break;

    default:
        // password not valid
        return false;
    }

    // 
    if(bRestart)
    {
        g_pMenu->GetMsgBox()->ShowInformation(Core::Language->GetString("INFORMATION_RESTART"), []()
        {
            Core::Restart();
        });
    }

    // password valid
    return true;
}


// ****************************************************************
// 
void ChangeRenderStyle(const eCheatRender eRender, const coreBool bOverdraw)
{
    struct sShader final
    {
        const coreChar* pcName;
        const coreBool  bPriority;
    };

    alignas(ALIGNMENT_CACHE) constexpr sShader acShaderList[] =
    {
        {"effect_decal.frag",               false},
        {"effect_decal_inst.frag",          true},
        {"effect_energy.frag",              false},
        {"effect_energy_blink.frag",        false},
        {"effect_energy_inst.frag",         true},
        {"effect_outline.frag",             false},
        {"effect_outline_light.frag",       false},
        {"effect_outline_direct.frag",      false},
        {"effect_outline_inst.frag",        true},
        {"effect_outline_light_inst.frag",  false},
        {"effect_outline_direct_inst.frag", false},
        {"effect_particle_smoke.frag",      false},
        {"effect_particle_color.frag",      false},
        {"effect_particle_dark.frag",       false},
        {"effect_particle_fire.frag",       true},
        {"effect_shield.frag",              false},
        {"full_post.frag",                  true},
        {"full_post_distorted.frag",        false},
        //{"full_post_transparent.frag",      false},   // # skip due to double-rendering
        {"full_post_chroma.frag",           false},
        {"full_post_layer.frag",            false},
        {"full_post_debug.frag",            false},
        {"menu_icon.vert",                  true},   // vert
        {"menu_icon.frag",                  true},
        {"object_board.frag",               false},
        {"object_board_inst.frag",          false},
        {"object_ice.frag",                 false},
        {"object_meteor.frag",              false},
        {"object_meteor_blink.frag",        false},
        {"object_meteor_inst.frag",         true},
        {"object_meteor_blink_inst.frag",   false},
        {"object_plate.frag",               false},
        {"object_plate_inst.frag",          false},
        {"object_ship.frag",                false},
        {"object_ship_glow.frag",           false},
        {"object_ship_depth.frag",          false},
        {"object_ship_detail.frag",         false},
        {"object_ship_blink.frag",          false},
        {"object_ship_darkness.frag",       false},
        {"object_ship_glow_inst.frag",      false},
        {"object_ship_depth_inst.frag",     false},
        {"object_ship_detail_inst.frag",    false},
        {"object_ship_blink_inst.frag",     false},
        {"object_tile.frag",                false},
        {"object_tile_inst.frag",           false}
    };

    // 
    g_eCheatRender   = eRender;
    g_bCheatOverdraw = bOverdraw;

    // 
    coreWorkString sWork;
    for(coreUintW i = 0u; i < ARRAY_SIZE(acShaderList); ++i)
    {
        coreResourceHandle* pHandle = Core::Manager::Resource->Get(acShaderList[i].pcName);

        pHandle->LockResource([&](coreShader* OUTPUT pShader)
        {
            sWork = pShader->GetCustomCode();

            sWork.replace(SHADER_SHADING_PIXEL, "");
            sWork.replace(SHADER_SHADING_RETRO, "");
            sWork.replace(SHADER_SHADING_SEPIA, "");

                 if(g_eCheatRender == CHEAT_RENDER_PIXEL) sWork.append(SHADER_SHADING_PIXEL);
            else if(g_eCheatRender == CHEAT_RENDER_RETRO) sWork.append(SHADER_SHADING_RETRO);
            else if(g_eCheatRender == CHEAT_RENDER_SEPIA) sWork.append(SHADER_SHADING_SEPIA);

            pShader->SetCustomCode(sWork.c_str());
        });
    }

    // 
    const auto nNullifyFunc = [&](const coreBool bPriority)
    {
        Core::Manager::Resource->ForEachResource([&](coreResourceHandle* pHandle)
        {
            const coreResourceType eType = pHandle->GetRawResource()->GetResourceType();

            if(HAS_FLAG(eType, CORE_RESOURCE_TYPE_SHADER))
            {
                if(coreData::RangeContainsIf(acShaderList, acShaderList + ARRAY_SIZE(acShaderList), [&](const sShader& A) {return ((A.bPriority == bPriority) && !coreStrCmp(A.pcName, pHandle->GetName()));}))
                {
                    pHandle->Nullify();
                }
            }
            else if(HAS_FLAG(eType, CORE_RESOURCE_TYPE_PROGRAM))
            {
                const coreProgram* pProgram = d_cast<coreProgram*>(pHandle->GetRawResource());

                for(coreUintW i = 0u, ie = LOOP_NONZERO(pProgram->GetNumShaders()); i < ie; ++i)
                {
                    if(coreData::RangeContainsIf(acShaderList, acShaderList + ARRAY_SIZE(acShaderList), [&](const sShader& A) {return ((A.bPriority == bPriority) && !coreStrCmp(A.pcName, pProgram->GetShaderHandle(i)->GetName()));}))
                    {
                        pHandle->Nullify();
                        break;
                    }
                }
            }
        });
    };

    // 
    nNullifyFunc(true);

    // 
    coreSync::Finish();
    Core::Manager::Resource->UpdateWait(3.0f);   // may block if switching too fast

    // 
    nNullifyFunc(false);

    // 
    g_pSpecialEffects->MarkIconsDirty();
}