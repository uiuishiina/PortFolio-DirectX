
#include"StructHeader.hlsli"

VS_OutPutDefault main(VS_InputDefault input)
{
    VS_OutPutDefault output;
    // 頂点をPivot基準にする
    float2 localPosition = (input.pos.xy - pivot_) * size_;
    
    float s = sin(rotation_);
    float c = cos(rotation_);

    float2 rotatedPosition;

    rotatedPosition.x = localPosition.x * c - localPosition.y * s;

    rotatedPosition.y = localPosition.x * s + localPosition.y * c;


    float2 pixelPosition = rotatedPosition + position_;

    // ピクセル座標からNDCへ
    float2 ndcPosition;

    ndcPosition.x = (pixelPosition.x / screen_size.x);

    ndcPosition.y = (pixelPosition.y / screen_size.y);

    output.pos = float4(
        ndcPosition,
        input.pos.z,
        1.0f
    );
    
    return output;
}