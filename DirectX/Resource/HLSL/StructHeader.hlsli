
/*
    Vertex
*/

/* == Input == */

struct VS_InputDefault
{
    float3 pos : POSITION;
};

struct VS_InputColor
{
    float3 pos : POSITION;
    float4 color : COLOR;
};

struct VS_InputNormal
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
};

struct VS_OutPutDefault
{
    float4 pos : SV_POSITION;
};

struct VS_OutPutColor
{
    float4 pos : SV_POSITION;
    float4 color : COLOR;
};


struct VS_OutPutNormal
{
    float4 pos : SV_POSITION;
    float3 normal : NORMAL;
};


/* == ConstantBuffer == */

cbuffer CameraBuffer : register(b0)
{
    row_major matrix camera_view;
    row_major matrix camera_projection;
};

cbuffer ObjectTransform : register(b1)
{
    row_major matrix obj_transform;
};

cbuffer RendererData : register(b2)
{
    float4 color_data;
};

cbuffer ScreenData : register(b3)
{
    float2 screen_size;
};

cbuffer UITransform : register(b4)
{
    float2 ui_position;
    float2 ui_size;

    float2 ui_pivot;
    float ui_rotation;
    
    
    float ui_padding;
};

cbuffer DirectionalLightData : register(b5)
{
    float3 directional_light_vec;
    
    float directional_light_padding;
    
    float4 directional_light_color;
}

/* == sampler == */

SamplerState LinnerSampler : register(s0);

/*
    Pixel
*/

struct PS_OutPut
{
    float4 color : SV_Target;
};