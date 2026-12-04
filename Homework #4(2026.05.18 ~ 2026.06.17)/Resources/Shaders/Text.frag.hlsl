cbuffer MaterialConstants : register(b2, space0)
{
	float4 baseColor;
	float4 emissiveColor;
	float metallic;
	float roughness;
	float2 materialPadding;
};

struct FragmentInput
{
	float4 position : SV_POSITION;
	float3 normal : NORMAL;
};

float4 main(FragmentInput input) : SV_TARGET
{
	const float3 normal = normalize(input.normal);
	const float3 frontalLight = normalize(float3(-0.30f, 0.48f, -1.0f));
	const float3 edgeLight = normalize(float3(0.72f, 0.22f, 0.38f));
	const float key = pow(saturate(dot(normal, frontalLight)), 1.15f);
	const float fill = 0.16f * saturate(dot(normal, edgeLight));
	const float3 lit = baseColor.rgb * (0.34f + 0.68f * key + fill) + emissiveColor.rgb;

	return float4(lit, baseColor.a);
}
