
#include"StructHeader.hlsli"

VS_OutPutDefault main(VS_InputDefault input)
{
    VS_OutPutDefault output;
    // 頂点をPivot基準にする
    float2 localPosition = input.pos.xy * ui_size;
    
    float s = sin(ui_rotation);
    float c = cos(ui_rotation);

    float2 rotatedPosition;
    
    rotatedPosition.x = localPosition.x * c - localPosition.y * s;
    rotatedPosition.y = localPosition.x * s + localPosition.y * c;

    float2 pixelPosition = rotatedPosition + ui_position + ui_pivot;
    
    // ピクセル座標からNDCへ
    float2 ndcPosition;

    ndcPosition.x = (pixelPosition.x * 2 / screen_size.x);

    ndcPosition.y = (pixelPosition.y * 2 / screen_size.y);

    output.pos = float4(
        ndcPosition,
        z_order,
        1.0f
    );
    
    return output;
}