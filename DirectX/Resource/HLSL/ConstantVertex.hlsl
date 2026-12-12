#include"StructHeader.hlsli"

VS_OutPutDefault main(VS_InputDefault input)
{
    VS_OutPutDefault output;
   
    float4 pos = float4(input.pos, 1.0f);
    
    pos = mul(obj_transform, pos);
    pos = mul(camera_view, pos);
    pos = mul(camera_projection, pos);

    output.pos = pos;
    
    return output;
}