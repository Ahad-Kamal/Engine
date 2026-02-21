const char* g_defaultShaderSource = R"(
struct vs_input_t
{
	float3 modelSpacePosition : POSITION;
	float4 color : COLOR;
	float2 uv : TEXCOORD;
};

struct v2p_t
{
	float4 clipSpacePosition : SV_Position;
	float4 color : COLOR;
	float2 uv : TEXCOORD;
};

cbuffer CameraConstants : register(b2)
{
	float4x4 WorldToCameraTransform;	// View Transform
	float4x4 CameraToRenderTransform;	// Non-standard transform from game to DirectX conventions
	float4x4 RenderToClipTransform;	// Projection transform
};

Texture2D diffuseTexture : register(t0);
SamplerState diffuseSampler : register(s0);

float Interpolate( float start, float end, float fractionTowardsEnd )
{
	return start + fractionTowardsEnd * (end - start);
}

float GetFractionWithinRange( float value, float rangeStart, float rangeEnd )
{
	float denominator = 1 / ( rangeEnd - rangeStart );

	if( rangeStart == rangeEnd )
	{
		return 0.5f;
	}
	else
	{
		return ( value - rangeStart ) * denominator;
	}	
}

float RangeMap( float inValue, float inStart, float inEnd, float outStart, float outEnd )
{
	float valueFromZeroToOne = GetFractionWithinRange( inValue, inStart, inEnd );
	float outValue = Interpolate( outStart, outEnd, valueFromZeroToOne );

	return outValue;
}

v2p_t VertexMain(vs_input_t input)
{
	float4 localPosition = float4(input.modelSpacePosition, 1);

	float4 modelSpacePosition = float4(input.modelSpacePosition, 1);
	float4 cameraSpacePosition = mul(WorldToCameraTransform, modelSpacePosition);
	float4 renderSpacePosition = mul(CameraToRenderTransform, cameraSpacePosition);
	float4 clipSpacePosition = mul(RenderToClipTransform, renderSpacePosition);

	v2p_t v2p;
	v2p.clipSpacePosition = clipSpacePosition;
	v2p.color = input.color;
	v2p.uv = input.uv;
	return v2p;
}

float4 PixelMain(v2p_t input) : SV_Target0
{
	float4 textureColor = diffuseTexture.Sample(diffuseSampler, input.uv);
	float4 vertexColor = input.color;
	float4 color = textureColor * vertexColor;
	clip(color.a - 0.01f);
	return float4(color);
}
)";