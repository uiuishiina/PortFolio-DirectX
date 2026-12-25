

#include"StructHeader.hlsli"

VS_OutPutNormal main(VS_InputNormal input)
{
	VS_OutPutNormal output;

    float4 pos = float4(input.pos, 1.0f);

    pos = mul(obj_transform, pos);
    pos = mul(camera_view, pos);
    pos = mul(camera_projection, pos);

    output.pos = pos;
    output.normal = normalize(
        mul((float3x3)obj_transform, input.normal)
    );
	return output;
}