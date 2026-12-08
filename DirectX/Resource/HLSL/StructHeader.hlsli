
/*
    Vertex
*/

/* == Input == */

struct VS_InputNormal
{
    float3 pos : POSITION;
};

struct VS_OutPutNormal
{
    float4 pos : SV_Position;
};

struct VS_InputColor
{
    float3 pos : POSITION;
    float4 color : COLOR;
};

struct VS_OutPutColor
{
    float4 pos : SV_Position;
    float4 color : COLOR;
};


/* == ConstantBuffer == */

cbuffer CameraBuffer : register(b0)
{
    row_major matrix view_;
    row_major matrix projection_;
};

cbuffer ObjectTransform : register(b1)
{
    row_major matrix obj_transform;
};

cbuffer RendererData : register(b2)
{
    float4 color_;
};

cbuffer ScreenData : register(b3)
{
    float2 screen_size;
};

cbuffer UITransform : register(b4)
{
    float2 position_;
    float2 size_;

    float2 pivot_;
    float rotation_;
    
    
    float padding;
};

/*
    Pixel
*/

struct PS_OutPut
{
    float4 color : SV_Target;
};