#pragma once

class NiD3DShaderProgramCreator;

// E91DC0/E91C80 share one byte. The three creators have different
// object sizes, but each slot holds a pointer to the same base type.
extern bool DAT_0126fa00;
extern NiD3DShaderProgramCreator* DAT_0126fa3c; // hlsl
extern NiD3DShaderProgramCreator* DAT_0126fa50; // vsh/psh
extern NiD3DShaderProgramCreator* DAT_0126fa54; // vso/pso
void __cdecl NiD3DShaderProgramCreatorAsm__SDMInit();
void __cdecl NiD3DShaderProgramCreatorObj__SDMInit();
void __cdecl CreateHLSLShaderProgramCreator();
// E91C95 calls the shader's cache-name release at E80690.
void __cdecl ResetGlobalString();
