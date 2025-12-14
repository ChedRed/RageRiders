#include <metal_stdlib>
#include <simd/simd.h>

using namespace metal;

struct camera
{
    float3 viewport;
};

struct main0_out
{
    float4 v_color [[user(locn0)]];
    float4 gl_Position [[position]];
};

struct main0_in
{
    float2 position [[attribute(0)]];
    float4 color [[attribute(1)]];
    float2 offset [[attribute(2)]];
};

vertex main0_out main0_vert(main0_in in [[stage_in]], constant camera& _26 [[buffer(0)]])
{
    main0_out out = {};
    out.gl_Position = float4((in.position + in.offset) / _26.viewport.xy, 0.0, _26.viewport.z);
    out.v_color = in.color;
    return out;
}
