#include "uniforms.hlsli"
#include "lighting.hlsli"
#include "utils.hlsli"

Texture2D<float4> base_map : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState base_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);

cbuffer FrameUniforms : register(FRAME_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Frame frame;
}

cbuffer MaterialUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
}

struct Input
{
    float2 TexCoord : TEXCOORD0;
    float4 Position : SV_Position;
};

float4 main(Input input) : SV_Target0
{
    float2 uv = input.TexCoord;
    
    //Warp
    if (material.iparams[0] & WAVE)
    {
        uv.x = uv.x + sin((frame.time * 3) + (uv.y * 20.0)) * 0.01;
    }
    
    //Pixelate
    if (material.iparams[0] & PIXELATE)
    {
        uv = floor(uv * 300.0) / 300.0;
    }
    
    float3 color = base_map.Sample(base_sampler, uv).rgb;
    
    if (material.iparams[0] & INVERT)
    {
        color = float3(1, 1, 1) - color; // invert color
    }
    
    //Grayscale
    if (material.iparams[0] & GRAYSCALE)
    {
        color = dot(color, float3(0.299, 0.587, 0.114));
    }
    
    //tint
    if (material.iparams[0] & TINT)
    {
        color *= material.baseColor.rgb;
    }
    
    //brightness
    //color *= material.params[1]; 
    
    //Scanlines
    if (material.iparams[0] & SCANLINE)
    {
        if (fmod(input.Position.y, 3.0) < 1.0)
            color *= 0.5;
    }
    
    //Vignette
    if (material.iparams[0] & VIGNETTE)
    {
        float d = distance(uv, float2(0.5, 0.5));
        color *= 1.0 - smoothstep(0.3, 0.8, d);
    }
    
    //Posterize
    if (material.iparams[0] & POSTERIZE)
    {
        float levels = max(2.0, (float) material.iparams[1]);
        color = floor(color * (levels - 1.0) + 0.5) / (levels - 1.0);
    }
    
    //grain
    if (material.iparams[0] & GRAIN)
    {
        float noise = Random(input.Position.xy + frame.time);
        color += (noise - 0.5) * 0.25;
    }
    
    return float4(color, 1.0);
}