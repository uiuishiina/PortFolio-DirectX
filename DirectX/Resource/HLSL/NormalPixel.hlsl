

#include"StructHeader.hlsli"

PS_OutPut main(VS_OutPutNormal input)
{

	PS_OutPut output;

    float3 normal = normalize(input.normal);
    float3 light_dir = normalize(-directional_light_vec);

    float NdotL = max(dot(normal, light_dir), 0.0f);

    // 環境光
    float ambient = 0.2f;

    // ディフューズ光
    float3 diffuse = color_data.rgb * NdotL;

    // 最終カラー
    float3 final_color =
        color_data.rgb * ambient + diffuse;

    output.color = float4(final_color, color_data.a);

	return output;
}