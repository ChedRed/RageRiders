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
};

vertex main0_out main0_vert(main0_in in [[stage_in]], constant camera& _16 [[buffer(0)]])
{
    main0_out out = {};
    float2 n_position = (in.position / _16.viewport.xy) * 2.0;
    out.gl_Position = float4(n_position * float2(_16.viewport.z, -_16.viewport.z), 0.0, 1.0);
    out.v_color = in.color;
    return out;
}
