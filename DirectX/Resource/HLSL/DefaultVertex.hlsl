
#include"StructHeader.hlsli"

VS_OutPutDefault main(VS_InputDefault input )
{
	
    VS_OutPutDefault output;
    output.pos = float4(input.pos, 1.0f);
    
    return output;
}