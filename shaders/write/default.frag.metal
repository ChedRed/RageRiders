#include <metal_stdlib>
#include <simd/simd.h>

using namespace metal;

struct main0_out
{
    float4 frag [[color(0)]];
};

struct main0_in
{
    float4 color [[user(locn0)]];
};

fragment main0_out main0_frag(main0_in in [[stage_in]])
{
    main0_out out = {};
    out.frag = in.color;
    return out;
}
