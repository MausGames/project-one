///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////
#include "main.h"


// ****************************************************************
// constructor
CEnvironment::CEnvironment()noexcept
: m_pBackground     (NULL)
, m_pOldBackground  (NULL)
, m_pTempBackground (NULL)
, m_iLastID         (0)
, m_TransitionTime  (coreTimer(1.3f, 0.0f, 1u))
, m_vTransitionDir  (coreVector2(0.0f,0.0f))
, m_afStrength      {}
, m_afLerp          {}
, m_afFactor        {}
, m_fFlyOffset      (0.0f)
, m_fFlyShove       (0.0f)
, m_fSideOffset     (0.0f)
, m_vCameraPos      (CAMERA_POSITION)
, m_vLightDir       (LIGHT_DIRECTION)
, m_bActive         (false)
{
    // create environment frame buffer
    m_FrameBuffer.SetName("environment");
    m_FrameBuffer.AttachTargetTexture(CORE_FRAMEBUFFER_TARGET_COLOR, 0u, CORE_TEXTURE_SPEC_RGB8, CORE_TEXTURE_MODE_DEFAULT);
    m_FrameBuffer.Create(g_vGameResolution, CORE_FRAMEBUFFER_CREATE_NORMAL);

    // create mix object
    m_MixObject.DefineTexture(2u, "menu_background_black.png");
    m_MixObject.SetSize      (coreVector2(1.0f,1.0f));
    m_MixObject.Move();

    // 
    m_apMixProgram[ENVIRONMENT_MIX_FADE]    = Core::Manager::Resource->Get("full_transition_fade_program");
    m_apMixProgram[ENVIRONMENT_MIX_WIPE]    = Core::Manager::Resource->Get("full_transition_wipe_program");
    m_apMixProgram[ENVIRONMENT_MIX_CURTAIN] = Core::Manager::Resource->Get("full_transition_curtain_program");
    m_apMixProgram[ENVIRONMENT_MIX_CIRCLE]  = Core::Manager::Resource->Get("full_transition_circle_program");

    // reset transformation properties
    m_avDirection[1] = m_avDirection[0] = ENVIRONMENT_DEFAULT_DIRECTION;
    m_avSide     [1] = m_avSide     [0] = ENVIRONMENT_DEFAULT_SIDE;
    m_afSpeed    [1] = m_afSpeed    [0] = ENVIRONMENT_DEFAULT_SPEED;
    m_afHeight   [1] = m_afHeight   [0] = ENVIRONMENT_DEFAULT_HEIGHT;

    // load first background
    this->InitBackground();
}


// ****************************************************************
// destructor
CEnvironment::~CEnvironment()
{
    // save last background
    ASSERT(m_iLastID)
    Core::Config->SetInt("Game", "Background", m_iLastID);

    // explicitly undefine to detach textures
    m_MixObject.Undefine();

    // delete background instances
    SAFE_DELETE(m_pBackground)
    SAFE_DELETE(m_pOldBackground)
    SAFE_DELETE(m_pTempBackground)
}


// ****************************************************************
// render the environment
void CEnvironment::Render()
{
    // set environment camera and light
    Core::Graphics->SetCamera(m_vCameraPos, CAMERA_DIRECTION, coreVector3(m_avDirection[0].InvertedX(), 0.0f));
    Core::Graphics->SetLight (0u, coreVector4(0.0f,0.0f,0.0f,0.0f), coreVector4(m_vLightDir, 0.0f), coreVector4(0.0f,0.0f,0.0f,0.0f));

    // render current background
    m_pBackground->Render();

    if(m_TransitionTime.GetStatus())
    {
        if(m_MixObject.GetProgram().IsUsable())
        {
            // render old background
            m_pOldBackground->Render();

            if(m_MixObject.GetProgram()->Enable())
            {
                // set transition uniforms
                m_MixObject.GetProgram()->SendUniform("u_v1TransitionTime", m_TransitionTime.GetValue(CORE_TIMER_GET_NORMAL));
                m_MixObject.GetProgram()->SendUniform("u_v2TransitionDir",  m_vTransitionDir);

                glDisable(GL_DEPTH_TEST);
                glDisable(GL_BLEND);
                {
                    // mix both backgrounds together
                    m_FrameBuffer.StartDraw();
                    m_MixObject.Render();
                }
                glEnable(GL_DEPTH_TEST);
                glEnable(GL_BLEND);
            }

            // invalidate single backgrounds
            m_pOldBackground->GetResolvedTexture()->Invalidate(CORE_FRAMEBUFFER_TARGET_COLOR);
            m_pBackground   ->GetResolvedTexture()->Invalidate(CORE_FRAMEBUFFER_TARGET_COLOR);
        }
        else m_FrameBuffer.Clear(CORE_FRAMEBUFFER_TARGET_COLOR);
    }

    // 
    Core::Graphics->SetCamera(CAMERA_POSITION, CAMERA_DIRECTION, CAMERA_ORIENTATION);
    Core::Graphics->SetLight (0u, coreVector4(0.0f,0.0f,0.0f,0.0f), coreVector4(LIGHT_DIRECTION, 0.0f), coreVector4(0.0f,0.0f,0.0f,0.0f));
}


// ****************************************************************
// move the environment
void CEnvironment::Move()
{
    // update all transformation properties
    if(m_afStrength[0] > 0.0f) m_avDirection[0] = SmoothAim(m_avDirection[0], m_avDirection[1], m_afStrength[0]);
    if(m_afStrength[1] > 0.0f) m_avSide     [0] = m_avSide  [0] + (m_avSide  [1] - m_avSide  [0]) * (TIME * m_afStrength[1]);
    if(m_afStrength[2] > 0.0f) m_afSpeed    [0] = m_afSpeed [0] + (m_afSpeed [1] - m_afSpeed [0]) * (TIME * m_afStrength[2]);
    if(m_afStrength[3] > 0.0f) m_afHeight   [0] = m_afHeight[0] + (m_afHeight[1] - m_afHeight[0]) * (TIME * m_afStrength[3]);

    // 
    if(m_afLerp[0] > 0.0f) {m_afLerp[0].UpdateMax0(m_afFactor[0]); m_avDirection[0] = coreVector2::Direction(m_avDirection[2].x + AngleDiff(m_avDirection[1].x, m_avDirection[2].x) * (m_afLerp[0] ? (1.0f - BLENDS(m_afLerp[0])) : 1.0f));}
    if(m_afLerp[1] > 0.0f) {m_afLerp[1].UpdateMax0(m_afFactor[1]); m_avSide     [0] = LERP(m_avSide  [2], m_avSide  [1], m_afLerp[1] ? (1.0f - BLENDS(m_afLerp[1])) : 1.0f);}
    if(m_afLerp[2] > 0.0f) {m_afLerp[2].UpdateMax0(m_afFactor[2]); m_afSpeed    [0] = LERP(m_afSpeed [2], m_afSpeed [1], m_afLerp[2] ? (1.0f - BLENDS(m_afLerp[2])) : 1.0f);}
    if(m_afLerp[3] > 0.0f) {m_afLerp[3].UpdateMax0(m_afFactor[3]); m_afHeight   [0] = LERP(m_afHeight[2], m_afHeight[1], m_afLerp[3] ? (1.0f - BLENDS(m_afLerp[3])) : 1.0f);}

    // calculate global fly offset
    m_fFlyOffset += TIME * m_afSpeed[0];
    m_fFlyShove   = 0.0f;
         if(m_fFlyOffset <  0.0f)                   {m_fFlyOffset += I_TO_F(OUTDOOR_HEIGHT); m_fFlyShove =  I_TO_F(OUTDOOR_HEIGHT) * OUTDOOR_DETAIL; m_pBackground->ShoveAdds(m_fFlyShove); if(m_pOldBackground) m_pOldBackground->ShoveAdds(m_fFlyShove);}
    else if(m_fFlyOffset >= I_TO_F(OUTDOOR_HEIGHT)) {m_fFlyOffset -= I_TO_F(OUTDOOR_HEIGHT); m_fFlyShove = -I_TO_F(OUTDOOR_HEIGHT) * OUTDOOR_DETAIL; m_pBackground->ShoveAdds(m_fFlyShove); if(m_pOldBackground) m_pOldBackground->ShoveAdds(m_fFlyShove);}

    // handle rare rounding errors
    m_fFlyOffset = CLAMP(m_fFlyOffset, 0.0f, I_TO_F(OUTDOOR_HEIGHT) - EPSILON);

    // calculate global side offset (only perpendicular to flight direction, never on diagonal camera (smooth with max-min))
    const coreVector2 vAbsDir = m_avDirection[0].Processed(ABS);
    m_fSideOffset             = 0.65f * coreVector2::Dot(m_avDirection[0].Rotated90(), m_avSide[0]) * (vAbsDir.Max() - vAbsDir.Min());

    // calculate camera and light values
    m_vCameraPos = CAMERA_POSITION + coreVector3(m_fSideOffset, m_fFlyOffset * OUTDOOR_DETAIL, -m_afHeight[0]);
    m_vLightDir  = LIGHT_DIRECTION * coreMatrix3::Rotation(m_avDirection[0]);

    // move current background
    m_pBackground->Move();

    if(m_TransitionTime.GetStatus())
    {
        // update transition and move old background (do not update while new background is still loading)
        if(m_bActive && (!Core::Manager::Resource->IsLoading() || (m_TransitionTime.GetValue(CORE_TIMER_GET_NORMAL) > 0.0f)) && m_TransitionTime.Update(1.0f))
        {
            // delete old background
            this->__ClearTransition();
        }
        else m_pOldBackground->Move();
    }

    // 
    const coreVector3 vColor = m_TransitionTime.GetStatus() ? LERPH3(m_pOldBackground->GetColor(), m_pBackground->GetColor(), m_TransitionTime.GetValuePct(CORE_TIMER_GET_NORMAL)) : m_pBackground->GetColor();
    g_pMenu->SetHighlightColor(vColor);
    
    
    const coreVector3 vColor2 = m_TransitionTime.GetStatus() ? LERPH3(m_pOldBackground->GetColor2(), m_pBackground->GetColor2(), m_TransitionTime.GetValuePct(CORE_TIMER_GET_NORMAL)) : m_pBackground->GetColor2();
    g_pMenu->SetButtonColor(vColor2);
}


// ****************************************************************
// load first background
void CEnvironment::InitBackground()
{
    // 
    if(m_TransitionTime.GetStatus()) this->__ClearTransition();

    // 
    SAFE_DELETE(m_pBackground)
    m_pBackground = new CNoBackground();

    // 
    const coreInt32 iConfig = Core::Config->GetInt("Game", "Background", CCloudBackground::ID);
    this->ChangeBackground((g_pSave->GetHeader().oProgress.bFirstPlay || !iConfig) ? CCloudBackground::ID : iConfig, ENVIRONMENT_MIX_CURTAIN, 0.75f, coreVector2(1.0f,0.0f));
}


// ****************************************************************
// change current background
void CEnvironment::ChangeBackground(const coreInt32 iID, const coreUintW iTransitionType, const coreFloat fTransitionSpeed, const coreVector2 vTransitionDir)
{
    // delete possible old background
    if(m_TransitionTime.GetStatus()) this->__ClearTransition();

    // make current to old
    ASSERT(!m_pOldBackground)
    m_pOldBackground = m_pBackground;

    // create new background
    switch(iID)
    {
    default: WARN_IF(true) {} FALLTHROUGH
    case CCloudBackground  ::ID: m_pBackground = new CCloudBackground  (); break;   // fallback for invalid IDs
    case CNoBackground     ::ID: m_pBackground = new CNoBackground     (); break;
    case CGrassBackground  ::ID: m_pBackground = new CGrassBackground  (); break;
    case CSeaBackground    ::ID: m_pBackground = new CSeaBackground    (); break;
    case CDesertBackground ::ID: m_pBackground = new CDesertBackground (); break;
    case CSpaceBackground  ::ID: m_pBackground = new CSpaceBackground  (); break;
    case CVolcanoBackground::ID: m_pBackground = new CVolcanoBackground(); break;
    case CSnowBackground   ::ID: m_pBackground = new CSnowBackground   (); break;
    case CMossBackground   ::ID: m_pBackground = new CMossBackground   (); break;
    case CDarkBackground   ::ID: m_pBackground = new CDarkBackground   (); break;
    case CStomachBackground::ID: m_pBackground = new CStomachBackground(); break;
    }

    // 
    SAFE_DELETE(m_pTempBackground)

    // 
    if(!fTransitionSpeed) this->__ClearTransition();

    // 
    if((iID != CNoBackground::ID) && (iID != CStomachBackground::ID) && (!g_bDemoVersion || (iID != CDarkBackground::ID)))
        m_iLastID = iID;

    if(m_pOldBackground)
    {
        ASSERT((iTransitionType < ENVIRONMENT_MIXES) && fTransitionSpeed && vTransitionDir.IsNormalized())

        // start transition
        m_TransitionTime.Play(CORE_TIMER_PLAY_RESET);
        m_TransitionTime.SetValue(-0.15f);
        m_TransitionTime.SetSpeed(ENVIRONMENT_TRANSITION_FACTOR * fTransitionSpeed);
        m_vTransitionDir = vTransitionDir;

        // set transition resources
        m_MixObject.DefineProgram(m_apMixProgram[iTransitionType]);
        m_MixObject.DefineTexture(0u, m_pOldBackground->GetResolvedTexture()->GetColorTarget(0u).pTexture);
        m_MixObject.DefineTexture(1u, m_pBackground   ->GetResolvedTexture()->GetColorTarget(0u).pTexture);
    }

    Core::Log->Info("Background (%s) created", m_pBackground->GetName());
}


// ****************************************************************
// 
coreFloat CEnvironment::RetrieveTransitionBlend(const IBackground* pBackground)const
{
    return BLENDH3(CLAMP01(m_TransitionTime.GetValue((m_pBackground == pBackground) ? CORE_TIMER_GET_NORMAL : CORE_TIMER_GET_REVERSED)));
}


// ****************************************************************
// retrieve safe height value
coreFloat CEnvironment::RetrieveSafeHeight(const coreVector2 vPosition, const coreFloat fFallbackHeight)const
{
    // check for available outdoor-surface
    const COutdoor* pOutdoor = m_pBackground->GetOutdoor();
    if(!pOutdoor) return fFallbackHeight;

    // retrieve height value
    return pOutdoor->RetrieveHeight(vPosition.Processed(CLAMP, -FOREGROUND_AREA.x * 1.3f, FOREGROUND_AREA.x * 1.3f));
}


// ****************************************************************
// retrieve safe ray intersection point
coreVector3 CEnvironment::RetrieveSafeIntersect(const coreVector3 vRayPosition, const coreVector3 vRayDirection, const coreFloat fFallbackHeight)const
{
    ASSERT(vRayDirection.z < 0.0f)

    // check for available outdoor-surface
    const COutdoor* pOutdoor = m_pBackground->GetOutdoor();
    if(!pOutdoor) return vRayPosition + vRayDirection * ((vRayPosition.z - fFallbackHeight) * RCP(vRayDirection.z));

    // retrieve ray intersection point
    return pOutdoor->RetrieveIntersect(vRayPosition, vRayDirection);
}


// ****************************************************************
// reset with the resource manager
void CEnvironment::__Reset(const coreResourceReset eInit)
{
    if(eInit)
    {
        // re-create environment frame buffer
        m_FrameBuffer.Create(g_vGameResolution, CORE_FRAMEBUFFER_CREATE_NORMAL);

        // 
        m_MixObject.Move();
    }
    else
    {
        // delete environment frame buffer
        m_FrameBuffer.Delete();
    }
}


// ****************************************************************
// 
void CEnvironment::__ClearTransition()
{
    ASSERT(m_pOldBackground)

    // 
    m_TransitionTime.Pause();

    // 
    m_MixObject.DefineTexture(0u, NULL);
    m_MixObject.DefineTexture(1u, NULL);

    if(m_pBackground->GetID() == CNoBackground::ID)
    {
        ASSERT(!m_pTempBackground)

        // 
        m_pTempBackground = m_pOldBackground;
        m_pOldBackground  = NULL;

        // 
        m_pTempBackground->Exit();
    }
    else
    {
        // 
        SAFE_DELETE(m_pOldBackground)
    }
}