

#include"StructHeader.hlsli"

PS_OutPut main(VS_OutPutNormal input)
{

	PS_OutPut output;

    float3 normal = normalize(input.normal);
    float3 light_dir = normalize(-directional_light_vec);

    float NdotL = dot(normal, light_dir);

    output.color = float4(
        saturate(NdotL),
        saturate(-NdotL),
        0.0f,
        1.0f
    );

	return output;
}