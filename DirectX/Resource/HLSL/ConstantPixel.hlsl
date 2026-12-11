#include"StructHeader.hlsli"

PS_OutPut main(VS_OutPutDefault input)
{
    PS_OutPut output;
	
    output.color = color_;
    
    return output;
}