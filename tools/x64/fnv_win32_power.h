#pragma once

// 004DD130 passes two floats to 004DD150. Only the inner call to the
// CRT (00EC9AC0) uses double arguments and a double result.
float __cdecl powf_004dd150(float, float);
namespace fnv_004dd130 {
float __cdecl pow_004dd130(float, float);
}

// Import only the original double CRT entry. Adding <cmath> to legacy
// units would also change overload selection for unrelated fabs and atan2.
namespace FnvPower {
extern "C" double __cdecl pow(double, double);
}
