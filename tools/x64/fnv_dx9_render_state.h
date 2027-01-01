#pragma once

#pragma pack(push, 8)
#include <d3d9.h>
#include <array>
#pragma pack(pop)

namespace FnvStartup {

// The renderer owns this cache (PC 0x00e91590). It is not a binary view
// of the x86 NiDX9RenderState and must not be sent through its vtable.
class DX9RenderState {
public:
    explicit DX9RenderState(IDirect3DDevice9& device) noexcept : m_device(device) {}

    // E6C3DC: before PS 2.0 the sampler limit follows blend stages,
    // not MaxSimultaneousTextures (which is tracked separately).
    static unsigned SamplerCount(const D3DCAPS9& caps) noexcept
    {
        return caps.PixelShaderVersion >= D3DPS_VERSION(2, 0) ? 16u : caps.MaxTextureBlendStages;
    }

    HRESULT Initialize(const D3DCAPS9& caps) noexcept
    {
        // Initial values and order: PC tables 0x011bfce8 / 0x011c04f0 /
        // 0x011c0538, applied by 0x00e88000 and adjusted by 0x00e911e0.
        constexpr DWORD one = 0x3f800000;
        constexpr DWORD rgb = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE;
        static constexpr struct { D3DRENDERSTATETYPE id; DWORD value; } defaults[] = {
            {D3DRS_ZENABLE, D3DZB_TRUE}, {D3DRS_FILLMODE, D3DFILL_SOLID}, {D3DRS_SHADEMODE, D3DSHADE_GOURAUD},
            {D3DRS_ZWRITEENABLE, TRUE}, {D3DRS_ALPHATESTENABLE, FALSE}, {D3DRS_LASTPIXEL, TRUE},
            {D3DRS_SRCBLEND, D3DBLEND_ONE}, {D3DRS_DESTBLEND, D3DBLEND_ZERO}, {D3DRS_CULLMODE, D3DCULL_CW},
            {D3DRS_ZFUNC, D3DCMP_LESSEQUAL}, {D3DRS_ALPHAREF, 0}, {D3DRS_ALPHAFUNC, D3DCMP_GREATER},
            {D3DRS_DITHERENABLE, FALSE}, {D3DRS_ALPHABLENDENABLE, FALSE}, {D3DRS_FOGENABLE, FALSE},
            {D3DRS_SPECULARENABLE, FALSE}, {D3DRS_FOGCOLOR, 0}, {D3DRS_FOGTABLEMODE, D3DFOG_NONE},
            {D3DRS_FOGSTART, 0}, {D3DRS_FOGEND, one}, {D3DRS_FOGDENSITY, one}, {D3DRS_RANGEFOGENABLE, FALSE},
            {D3DRS_STENCILENABLE, FALSE}, {D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP}, {D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP},
            {D3DRS_STENCILPASS, D3DSTENCILOP_KEEP}, {D3DRS_STENCILFUNC, D3DCMP_ALWAYS}, {D3DRS_STENCILREF, 0},
            {D3DRS_STENCILMASK, 0xffffffffu}, {D3DRS_STENCILWRITEMASK, 0xffffffffu}, {D3DRS_TEXTUREFACTOR, 0xffffffffu},
            {D3DRS_WRAP0, 0}, {D3DRS_WRAP1, 0}, {D3DRS_WRAP2, 0}, {D3DRS_WRAP3, 0},
            {D3DRS_WRAP4, 0}, {D3DRS_WRAP5, 0}, {D3DRS_WRAP6, 0}, {D3DRS_WRAP7, 0},
            {D3DRS_CLIPPING, TRUE}, {D3DRS_LIGHTING, TRUE}, {D3DRS_AMBIENT, 0}, {D3DRS_FOGVERTEXMODE, D3DFOG_NONE},
            {D3DRS_COLORVERTEX, TRUE}, {D3DRS_LOCALVIEWER, TRUE}, {D3DRS_NORMALIZENORMALS, FALSE},
            {D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1}, {D3DRS_SPECULARMATERIALSOURCE, D3DMCS_COLOR2},
            {D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL}, {D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL},
            {D3DRS_VERTEXBLEND, D3DVBF_DISABLE}, {D3DRS_CLIPPLANEENABLE, 0}, {D3DRS_POINTSIZE, one},
            {D3DRS_POINTSIZE_MIN, one}, {D3DRS_POINTSPRITEENABLE, FALSE}, {D3DRS_POINTSCALEENABLE, FALSE},
            {D3DRS_POINTSCALE_A, one}, {D3DRS_POINTSCALE_B, 0}, {D3DRS_POINTSCALE_C, 0},
            {D3DRS_MULTISAMPLEANTIALIAS, TRUE}, {D3DRS_MULTISAMPLEMASK, 0xffffffffu},
            {D3DRS_PATCHEDGESTYLE, D3DPATCHEDGE_DISCRETE}, {D3DRS_DEBUGMONITORTOKEN, 0},
            {D3DRS_POINTSIZE_MAX, 0x42800000}, {D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE}, {D3DRS_COLORWRITEENABLE, rgb},
            {D3DRS_TWEENFACTOR, 0}, {D3DRS_BLENDOP, D3DBLENDOP_ADD}, {D3DRS_POSITIONDEGREE, D3DDEGREE_CUBIC},
            {D3DRS_NORMALDEGREE, D3DDEGREE_LINEAR}, {D3DRS_SCISSORTESTENABLE, FALSE}, {D3DRS_SLOPESCALEDEPTHBIAS, 0},
            {D3DRS_ANTIALIASEDLINEENABLE, FALSE}, {D3DRS_MINTESSELLATIONLEVEL, one}, {D3DRS_MAXTESSELLATIONLEVEL, one},
            {D3DRS_ADAPTIVETESS_X, 0}, {D3DRS_ADAPTIVETESS_Y, 0}, {D3DRS_ADAPTIVETESS_Z, one}, {D3DRS_ADAPTIVETESS_W, 0},
            {D3DRS_ENABLEADAPTIVETESSELLATION, FALSE}, {D3DRS_TWOSIDEDSTENCILMODE, FALSE},
            {D3DRS_CCW_STENCILFAIL, D3DSTENCILOP_KEEP}, {D3DRS_CCW_STENCILZFAIL, D3DSTENCILOP_KEEP},
            {D3DRS_CCW_STENCILPASS, D3DSTENCILOP_KEEP}, {D3DRS_CCW_STENCILFUNC, D3DCMP_ALWAYS},
            {D3DRS_COLORWRITEENABLE1, rgb}, {D3DRS_COLORWRITEENABLE2, rgb}, {D3DRS_COLORWRITEENABLE3, rgb},
            {D3DRS_BLENDFACTOR, 0xffffffffu}, {D3DRS_SRGBWRITEENABLE, FALSE}, {D3DRS_DEPTHBIAS, 0},
            {D3DRS_WRAP8, 0}, {D3DRS_WRAP9, 0}, {D3DRS_WRAP10, 0}, {D3DRS_WRAP11, 0},
            {D3DRS_WRAP12, 0}, {D3DRS_WRAP13, 0}, {D3DRS_WRAP14, 0}, {D3DRS_WRAP15, 0},
            {D3DRS_SEPARATEALPHABLENDENABLE, FALSE}, {D3DRS_SRCBLENDALPHA, D3DBLEND_ONE},
            {D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO}, {D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD}
        };
        static constexpr struct { D3DTEXTURESTAGESTATETYPE id; DWORD value; } stages[] = {
            {D3DTSS_COLOROP, D3DTOP_MODULATE}, {D3DTSS_COLORARG1, D3DTA_TEXTURE}, {D3DTSS_COLORARG2, D3DTA_CURRENT},
            {D3DTSS_ALPHAOP, D3DTOP_SELECTARG1}, {D3DTSS_ALPHAARG1, D3DTA_TEXTURE}, {D3DTSS_ALPHAARG2, D3DTA_CURRENT},
            {D3DTSS_BUMPENVMAT00, 0}
        };
        static constexpr struct { D3DSAMPLERSTATETYPE id; DWORD value; } samplers[] = {
            {D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP}, {D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP},
            {D3DSAMP_MAGFILTER, D3DTEXF_LINEAR}, {D3DSAMP_MINFILTER, D3DTEXF_LINEAR}, {D3DSAMP_MIPFILTER, D3DTEXF_LINEAR}
        };

        // Re-running this after a device reset must not suppress writes
        // based on the old driver's state, even for identical values.
        m_render.fill({});
        for (auto& stage : m_stages)
            stage.fill({});
        for (auto& sampler : m_samplers)
            sampler.fill({});
        m_mirrored = m_nonUnitScale = false;
        for (const auto& entry : defaults)
        {
            if (entry.id >= D3DRS_COLORWRITEENABLE1 && entry.id <= D3DRS_COLORWRITEENABLE3 &&
                !(caps.PrimitiveMiscCaps & D3DPMISCCAPS_INDEPENDENTWRITEMASKS))
                continue;
            const HRESULT hr = SetState(entry.id, entry.value);
            if (FAILED(hr))
                return hr;
            m_render[entry.id].saved = entry.value;
            m_render[entry.id].hasSaved = true;
        }
        for (unsigned i = 0; i < m_stages.size() && i < caps.MaxTextureBlendStages; ++i)
        {
            for (const auto& entry : stages)
            {
                const DWORD value = (i != 0 && (entry.id == D3DTSS_COLOROP || entry.id == D3DTSS_ALPHAOP))
                    ? static_cast<DWORD>(D3DTOP_DISABLE) : entry.value;
                const HRESULT hr = SetStage(i, entry.id, value);
                if (FAILED(hr))
                    return hr;
            }
        }
        const unsigned samplerCount = SamplerCount(caps);
        for (unsigned i = 0; i < m_samplers.size() && i < samplerCount; ++i)
        {
            for (const auto& entry : samplers)
            {
                const HRESULT hr = SetSampler(i, entry.id, entry.value);
                if (FAILED(hr))
                    return hr;
            }
        }

        // E912D4 reads the blend pair set by E88328. The table values
        // ONE/ZERO stay in the saved slots for RestoreState.
        const DWORD tableFogCaps = D3DPRASTERCAPS_FOGTABLE | D3DPRASTERCAPS_WFOG;
        const DWORD fogMode = (caps.RasterCaps & tableFogCaps) == tableFogCaps ? D3DFOG_LINEAR : D3DFOG_NONE;
        const struct { D3DRENDERSTATETYPE id; DWORD value; } startupOverrides[] = {
            {D3DRS_SRCBLEND, D3DBLEND_SRCALPHA}, {D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA},
            {D3DRS_ALPHAFUNC, D3DCMP_ALWAYS}, {D3DRS_ZFUNC, D3DCMP_ALWAYS}, {D3DRS_ZWRITEENABLE, FALSE},
            {D3DRS_FOGTABLEMODE, fogMode},
            {D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR}, {D3DRS_NORMALIZENORMALS, TRUE}
        };
        for (const auto& entry : startupOverrides)
        {
            const HRESULT hr = SetState(entry.id, entry.value);
            if (FAILED(hr))
                return hr;
        }
        return S_OK;
    }

    // Raw state IDs are used by render-pass lists (and vendor-specific
    // POINTSIZE/ADAPTIVETESS_Y values), but never as object offsets.
    HRESULT SetState(unsigned id, DWORD value, bool save = false, bool lock = false) noexcept
    {
        if (!id || id >= m_render.size())
            return D3DERR_INVALIDCALL;
        auto& state = m_render[id];
        if (state.locked)
            return S_FALSE;
        const auto old = state.current;
        const auto known = state.known;
        const HRESULT hr = Write(state, value, [&] { return m_device.SetRenderState(static_cast<D3DRENDERSTATETYPE>(id), value); });
        if (SUCCEEDED(hr))
        {
            if (save && known)
            {
                state.saved = old;
                state.hasSaved = true;
            }
            state.locked = lock;
        }
        return hr;
    }

#if defined(_M_IX86)
    // E88780 with save=lock=false. The fixed-function light manager's
    // cache advances even on a failed device submission.
    void SetLightState(D3DRENDERSTATETYPE id, DWORD value) noexcept
    {
        auto& slot = m_render[id];
        if (slot.locked || (slot.known && slot.current == value))
            return;
        m_device.SetRenderState(id, value);
        slot.current = value;
        slot.known = true;
    }

    // E88690 indexes the five entries at +0x0C by the low word. Do not
    // interpret unrelated fields beyond the table as blend modes.
    void SetVertexBlendCount(unsigned count) noexcept
    {
        constexpr std::array<DWORD, 5> modes = {
            D3DVBF_DISABLE, D3DVBF_1WEIGHTS, D3DVBF_1WEIGHTS, D3DVBF_2WEIGHTS, D3DVBF_3WEIGHTS
        };
        const auto index = static_cast<unsigned short>(count);
        if (index < modes.size())
            SetLightState(D3DRS_VERTEXBLEND, modes[index]);
    }

    // E88AB0 only sets +0x10F4. The other override (+0x10F5) is set by
    // SetNonUnitScale; neither is the mirrored-culling selector (+0xF4).
    void SetForceNormalizeNormals(bool force) noexcept { m_forceNormalizeNormals = force; }

    void SetNormalizeNormals(float scale) noexcept
    {
        // E879E0: both endpoints count as unit scale; unordered does not.
        const bool unit = scale >= 0.99f && scale <= 1.01f;
        SetLightState(D3DRS_NORMALIZENORMALS, !unit || m_nonUnitScale || m_forceNormalizeNormals);
    }
#endif

    // 0x00e887d0: this paired operation ignores the generic save/lock flags.
    // The PC cache records both requested values, even when the device fails.
    void SetBlend(DWORD source, DWORD destination) noexcept
    {
        auto submit = [&](D3DRENDERSTATETYPE id, DWORD value) {
            auto& state = m_render[id];
            if (!state.known || state.current != value)
                m_device.SetRenderState(id, value);
            state.current = value;
            state.known = true;
        };
        submit(D3DRS_SRCBLEND, source);
        submit(D3DRS_DESTBLEND, destination);
    }

    HRESULT RestoreState(unsigned id) noexcept
    {
        if (!id || id >= m_render.size() || !m_render[id].hasSaved)
            return D3DERR_INVALIDCALL;
        auto& state = m_render[id];
        const HRESULT hr = Write(state, state.saved,
            [&] { return m_device.SetRenderState(static_cast<D3DRENDERSTATETYPE>(id), state.saved); });
        if (SUCCEEDED(hr))
            state.locked = false;
        return hr;
    }

    bool ReadState(unsigned id, DWORD& value) const noexcept
    {
        if (id >= m_render.size() || !m_render[id].known)
            return false;
        value = m_render[id].current;
        return true;
    }

    HRESULT SetStage(unsigned stage, D3DTEXTURESTAGESTATETYPE id, DWORD value) noexcept
    {
        const auto key = static_cast<unsigned>(id);
        if (stage >= m_stages.size() || !key || key >= m_stages[stage].size())
            return D3DERR_INVALIDCALL;
        return Write(m_stages[stage][key], value, [&] { return m_device.SetTextureStageState(stage, id, value); });
    }

    HRESULT SetSampler(unsigned sampler, D3DSAMPLERSTATETYPE id, DWORD value) noexcept
    {
        const auto key = static_cast<unsigned>(id);
        if (sampler >= m_samplers.size() || !key || key >= m_samplers[sampler].size())
            return D3DERR_INVALIDCALL;
        return Write(m_samplers[sampler][key], value, [&] { return m_device.SetSamplerState(sampler, id, value); });
    }

    HRESULT SetCullMode(unsigned mode, bool lock = false) noexcept
    {
        // 0x00e879b0, pairs initialized in 0x00e881a0.
        static constexpr D3DCULL modes[][2] = {
            {D3DCULL_CW, D3DCULL_CCW}, {D3DCULL_CW, D3DCULL_CCW}, {D3DCULL_CCW, D3DCULL_CW},
            {D3DCULL_NONE, D3DCULL_NONE}
        };
        return mode < 4 ? SetState(D3DRS_CULLMODE, modes[mode][m_mirrored], false, lock) : D3DERR_INVALIDCALL;
    }
    void SetMirrored(bool mirrored) noexcept { m_mirrored = mirrored; }
    void SetNonUnitScale(bool scaled) noexcept { m_nonUnitScale = scaled; } // 0x00e88ad0 only sets the flag
    bool HasNonUnitScale() const noexcept { return m_nonUnitScale; }

private:
    struct Value {
        DWORD current = 0;
        bool known = false;
    };
    struct RenderValue : Value {
        DWORD saved = 0;
        bool hasSaved = false;
        bool locked = false;
    };

    template<class Setter>
    static HRESULT Write(Value& entry, DWORD value, Setter&& setter) noexcept
    {
        if (entry.known && entry.current == value)
            return S_OK;
        const HRESULT hr = setter();
        if (SUCCEEDED(hr))
        {
            entry.current = value;
            entry.known = true;
        }
        return hr;
    }

    IDirect3DDevice9& m_device; // borrowed; renderer tears us down before releasing the device
    std::array<RenderValue, D3DRS_BLENDOPALPHA + 1> m_render{};
    std::array<std::array<Value, D3DTSS_CONSTANT + 1>, 8> m_stages{};
    std::array<std::array<Value, D3DSAMP_DMAPOFFSET + 1>, 16> m_samplers{};
    bool m_mirrored = false;
    bool m_nonUnitScale = false;
#if defined(_M_IX86)
    bool m_forceNormalizeNormals = false;
#endif
};

}
