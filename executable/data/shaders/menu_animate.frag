///////////////////////////////////////////////////////
//*-------------------------------------------------*//
//| Part of Project One (https://www.maus-games.at) |//
//*-------------------------------------------------*//
//| Copyright (c) 2010 Martin Mauersics             |//
//| Released under the zlib License                 |//
//*-------------------------------------------------*//
///////////////////////////////////////////////////////


// shader uniforms
uniform mediump vec4 u_v4Scale;              // 

// shader input
smooth varying mediump vec3 v_v3AnimCoord;   // 


void FragmentMain()
{
    // prepare texture coordinates
    float v1Dir  = (v_v3AnimCoord.z > 0.5) ? v_v3AnimCoord.x : v_v3AnimCoord.y;
    float v1Lerp = (coreLinearStep(0.0, u_v4Scale.x, v_v3AnimCoord.z) +
                    coreLinearStep(u_v4Scale.y, 1.0, v_v3AnimCoord.z)) * 0.5;

    // lookup textures
    float v1Shape  = coreTextureGrad2D(0, vec2(v1Dir, v1Lerp), dFdx(v_av2TexCoord[0]), dFdy(v_av2TexCoord[0])).r;
    float v1Detail = coreTexture2D(1, v_av2TexCoord[0]).r;

    // draw shape with detail map and subtle white glow
    gl_FragColor = vec4(mix(vec3(1.0), vec3(v1Detail * 1.1), v1Shape), v1Shape * 0.85);
}