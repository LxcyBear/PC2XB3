#include "reader.hpp"
#include "Game/T4/T4_Assets.h"


// clang-format off: Order of includes matters here





// clang-format on

namespace T4
{
    enum XAssetType
    {
        ASSET_TYPE_XMODELPIECES,
        ASSET_TYPE_PHYSPRESET,
        ASSET_TYPE_PHYSCONSTRAINTS,
        ASSET_TYPE_DESTRUCTIBLEDEF,
        ASSET_TYPE_XANIMPARTS,
        ASSET_TYPE_XMODEL,
        ASSET_TYPE_MATERIAL,
        ASSET_TYPE_TECHNIQUE_SET,
        ASSET_TYPE_IMAGE,
        ASSET_TYPE_SOUND,
        ASSET_TYPE_LOADED_SOUND,
        ASSET_TYPE_CLIPMAP,
        ASSET_TYPE_CLIPMAP_PVS,
        ASSET_TYPE_COMWORLD,
        ASSET_TYPE_GAMEWORLD_SP,
        ASSET_TYPE_GAMEWORLD_MP,
        ASSET_TYPE_MAP_ENTS,
        ASSET_TYPE_GFXWORLD,
        ASSET_TYPE_LIGHT_DEF,
        ASSET_TYPE_UI_MAP,
        ASSET_TYPE_FONT,
        ASSET_TYPE_MENULIST,
        ASSET_TYPE_MENU,
        ASSET_TYPE_LOCALIZE_ENTRY,
        ASSET_TYPE_WEAPON,
        ASSET_TYPE_SNDDRIVER_GLOBALS,
        ASSET_TYPE_FX,
        ASSET_TYPE_IMPACT_FX,
        ASSET_TYPE_AITYPE,
        ASSET_TYPE_MPTYPE,
        ASSET_TYPE_CHARACTER,
        ASSET_TYPE_XMODELALIAS,
        ASSET_TYPE_RAWFILE,
        ASSET_TYPE_STRINGTABLE,
        ASSET_TYPE_PACK_INDEX,

        ASSET_TYPE_COUNT,

        ASSET_TYPE_STRING = ASSET_TYPE_COUNT,
        ASSET_TYPE_ASSETLIST
    };

    enum SubAssetType
    {
        SUB_ASSET_TYPE_TECHNIQUE,
        SUB_ASSET_TYPE_VERTEX_DECL,
        SUB_ASSET_TYPE_VERTEX_SHADER,
        SUB_ASSET_TYPE_PIXEL_SHADER,
        SUB_ASSET_TYPE_ACCURACY_GRAPH,
        SUB_ASSET_TYPE_FLAME_TABLE,

        SUB_ASSET_TYPE_COUNT
    };

    struct ScriptStringList
    {
        int count;
        const char** strings;
    };

    struct XAsset
    {
        XAssetType type;
        XAssetHeader header;
    };

    struct XAssetList
    {
        ScriptStringList stringList;
        int assetCount;
        XAsset* assets;
    };

    struct cspField_t
    {
        const char* szName;
        int iOffset;
        int iFieldType;
    };

    enum csParseFieldType_t
    {
        CSPFT_STRING,
        CSPFT_STRING_MAX_STRING_CHARS,
        CSPFT_STRING_MAX_QPATH,
        CSPFT_STRING_MAX_OSPATH,
        CSPFT_INT,
        CSPFT_BOOL,
        CSPFT_FLOAT,
        CSPFT_MILLISECONDS,
        CSPFT_FX,
        CSPFT_XMODEL,
        CSPFT_MATERIAL,
        CSPFT_SOUND,

        CSPFT_NUM_BASE_FIELD_TYPES
    };

    enum weapFieldType_t
    {
        WFT_WEAPONTYPE = CSPFT_NUM_BASE_FIELD_TYPES,
        WFT_WEAPONCLASS,
        WFT_OVERLAYRETICLE,
        WFT_PENETRATE_TYPE,
        WFT_IMPACT_TYPE,
        WFT_STANCE,
        WFT_PROJ_EXPLOSION,
        WFT_OFFHAND_CLASS,
        WFT_ANIMTYPE,
        WFT_ACTIVE_RETICLE_TYPE,
        WFT_GUIDED_MISSILE_TYPE,
        WFT_BOUNCE_SOUND,
        WFT_STICKINESS,
        WFT_OVERLAYINTERFACE,
        WFT_INVENTORYTYPE,
        WFT_FIRETYPE,
        WFT_CLIPTYPE,
        WFT_AMMOCOUNTER_CLIPTYPE,
        WFT_ICONRATIO_HUD,
        WFT_ICONRATIO_AMMOCOUNTER,
        WFT_ICONRATIO_KILL,
        WFT_ICONRATIO_DPAD,
        WFT_HIDETAGS,
        WFT_NOTETRACKSOUNDMAP,

        WFT_ANIM_NAME,

        WFT_NUM_FIELD_TYPES,
    };

    enum constraintsFieldType_t
    {
        CFT_TYPE = CSPFT_NUM_BASE_FIELD_TYPES,

        CFT_NUM_FIELD_TYPES
    };

    struct AccuracyGraph
    {
        vec2_t* graphKnots;
        int graphKnotCount;
    };

    using AssetPhysPreset = Asset<ASSET_TYPE_PHYSPRESET, PhysPreset>;
    using AssetPhysConstraints = Asset<ASSET_TYPE_PHYSCONSTRAINTS, PhysConstraints>;
    using AssetDestructibleDef = Asset<ASSET_TYPE_DESTRUCTIBLEDEF, DestructibleDef>;
    using AssetXAnim = Asset<ASSET_TYPE_XANIMPARTS, XAnimParts>;
    using AssetXModel = Asset<ASSET_TYPE_XMODEL, XModel>;
    using AssetMaterial = Asset<ASSET_TYPE_MATERIAL, Material>;
    using AssetTechniqueSet = Asset<ASSET_TYPE_TECHNIQUE_SET, MaterialTechniqueSet>;
    using AssetImage = Asset<ASSET_TYPE_IMAGE, GfxImage>;
    using AssetSound = Asset<ASSET_TYPE_SOUND, snd_alias_list_t>;
    using AssetLoadedSound = Asset<ASSET_TYPE_LOADED_SOUND, LoadedSound>;
    using AssetClipMap = Asset<ASSET_TYPE_CLIPMAP, clipMap_t>;
    using AssetClipMapPvs = Asset<ASSET_TYPE_CLIPMAP_PVS, clipMap_t>;
    using AssetComWorld = Asset<ASSET_TYPE_COMWORLD, ComWorld>;
    using AssetGameWorldSp = Asset<ASSET_TYPE_GAMEWORLD_SP, GameWorldSp>;
    using AssetGameWorldMp = Asset<ASSET_TYPE_GAMEWORLD_MP, GameWorldMp>;
    using AssetMapEnts = Asset<ASSET_TYPE_MAP_ENTS, MapEnts>;
    using AssetGfxWorld = Asset<ASSET_TYPE_GFXWORLD, GfxWorld>;
    using AssetLightDef = Asset<ASSET_TYPE_LIGHT_DEF, GfxLightDef>;
    using AssetFont = Asset<ASSET_TYPE_FONT, Font_s>;
    using AssetMenuList = Asset<ASSET_TYPE_MENULIST, MenuList>;
    using AssetMenu = Asset<ASSET_TYPE_MENU, menuDef_t>;
    using AssetLocalize = Asset<ASSET_TYPE_LOCALIZE_ENTRY, LocalizeEntry>;
    using AssetWeapon = Asset<ASSET_TYPE_WEAPON, WeaponDef>;
    using AssetSoundDriverGlobals = Asset<ASSET_TYPE_SNDDRIVER_GLOBALS, SndDriverGlobals>;
    using AssetFx = Asset<ASSET_TYPE_FX, FxEffectDef>;
    using AssetImpactFx = Asset<ASSET_TYPE_IMPACT_FX, FxImpactTable>;
    using AssetRawFile = Asset<ASSET_TYPE_RAWFILE, RawFile>;
    using AssetStringTable = Asset<ASSET_TYPE_STRINGTABLE, StringTable>;
    using AssetPackIndex = Asset<ASSET_TYPE_PACK_INDEX, PackIndex>;

    using SubAssetTechnique = SubAsset<SUB_ASSET_TYPE_TECHNIQUE, MaterialTechnique>;
    using SubAssetVertexDecl = SubAsset<SUB_ASSET_TYPE_VERTEX_DECL, MaterialVertexDeclaration>;
    using SubAssetVertexShader = SubAsset<SUB_ASSET_TYPE_VERTEX_SHADER, MaterialVertexShader>;
    using SubAssetPixelShader = SubAsset<SUB_ASSET_TYPE_PIXEL_SHADER, MaterialPixelShader>;
    using SubAssetAccuracyGraph = SubAsset<SUB_ASSET_TYPE_ACCURACY_GRAPH, AccuracyGraph>;
    using SubAssetFlameTable = SubAsset<SUB_ASSET_TYPE_FLAME_TABLE, FlameTable>;
} // namespace T4

DEFINE_ASSET_NAME_ACCESSOR(T4::AssetPhysPreset, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetPhysConstraints, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetDestructibleDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetXAnim, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetXModel, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetMaterial, info.name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetTechniqueSet, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetImage, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetSound, aliasName);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetLoadedSound, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetClipMap, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetClipMapPvs, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetComWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetGameWorldSp, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetGameWorldMp, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetMapEnts, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetGfxWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetLightDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetFont, fontName);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetMenuList, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetMenu, window.name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetLocalize, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetWeapon, szInternalName);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetSoundDriverGlobals, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetFx, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetImpactFx, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetRawFile, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetStringTable, name);
DEFINE_ASSET_NAME_ACCESSOR(T4::AssetPackIndex, name);

#include "Game/T4Xenon/T4Xenon_Assets.h"


// clang-format off: Order of includes matters here






// clang-format on

namespace T4Xenon
{
    using T4::csParseFieldType_t;
    using T4::cspField_t;
    using T4::weapFieldType_t;
    using enum T4::csParseFieldType_t;
    using enum T4::weapFieldType_t;

    enum SubAssetType
    {
        SUB_ASSET_TYPE_TECHNIQUE,
        SUB_ASSET_TYPE_VERTEX_DECL,
        SUB_ASSET_TYPE_VERTEX_SHADER,
        SUB_ASSET_TYPE_ACCURACY_GRAPH,
        SUB_ASSET_TYPE_FLAME_TABLE,

        SUB_ASSET_TYPE_COUNT
    };

    struct DB_AuthHash
    {
        char bytes[32];
    };

    struct DB_AuthSignature
    {
        char bytes[256];
    };

    struct DB_AuthSubHeader
    {
        char fastfileName[32];
        unsigned int reserved;
        DB_AuthHash masterBlockHashes[244];
    };

    struct DB_AuthHeader
    {
        char magic[8];
        unsigned int reserved;
        DB_AuthHash subheaderHash;
        DB_AuthSignature signedSubheaderHash;
        DB_AuthSubHeader subheader;
    };

    struct ScriptStringList
    {
        int count;
        const char** strings;
    };

    struct XAsset
    {
        XAssetType type;
        XAssetHeader header;
    };

    struct XAssetList
    {
        ScriptStringList stringList;
        int assetCount;
        XAsset* assets;
    };

    struct AccuracyGraph
    {
        vec2_t* graphKnots;
        int graphKnotCount;
    };

    using AssetPhysPreset = Asset<ASSET_TYPE_PHYSPRESET, PhysPreset>;
    using AssetPhysConstraints = Asset<ASSET_TYPE_PHYSCONSTRAINTS, PhysConstraints>;
    using AssetDestructibleDef = Asset<ASSET_TYPE_DESTRUCTIBLEDEF, DestructibleDef>;
    using AssetXAnim = Asset<ASSET_TYPE_XANIMPARTS, XAnimParts>;
    using AssetXModel = Asset<ASSET_TYPE_XMODEL, XModel>;
    using AssetMaterial = Asset<ASSET_TYPE_MATERIAL, Material>;
    using AssetPixelShader = Asset<ASSET_TYPE_PIXELSHADER, MaterialPixelShader>;
    using AssetTechniqueSet = Asset<ASSET_TYPE_TECHNIQUE_SET, MaterialTechniqueSet>;
    using AssetImage = Asset<ASSET_TYPE_IMAGE, GfxImage>;
    using AssetSound = Asset<ASSET_TYPE_SOUND, snd_alias_list_t>;
    using AssetLoadedSound = Asset<ASSET_TYPE_LOADED_SOUND, LoadedSound>;
    using AssetClipMap = Asset<ASSET_TYPE_CLIPMAP, clipMap_t>;
    using AssetClipMapPvs = Asset<ASSET_TYPE_CLIPMAP_PVS, clipMap_t>;
    using AssetComWorld = Asset<ASSET_TYPE_COMWORLD, ComWorld>;
    using AssetGameWorldSp = Asset<ASSET_TYPE_GAMEWORLD_SP, GameWorldSp>;
    using AssetGameWorldMp = Asset<ASSET_TYPE_GAMEWORLD_MP, GameWorldMp>;
    using AssetMapEnts = Asset<ASSET_TYPE_MAP_ENTS, MapEnts>;
    using AssetGfxWorld = Asset<ASSET_TYPE_GFXWORLD, GfxWorld>;
    using AssetLightDef = Asset<ASSET_TYPE_LIGHT_DEF, GfxLightDef>;
    using AssetFont = Asset<ASSET_TYPE_FONT, Font_s>;
    using AssetMenuList = Asset<ASSET_TYPE_MENULIST, MenuList>;
    using AssetMenu = Asset<ASSET_TYPE_MENU, menuDef_t>;
    using AssetLocalize = Asset<ASSET_TYPE_LOCALIZE_ENTRY, LocalizeEntry>;
    using AssetWeapon = Asset<ASSET_TYPE_WEAPON, WeaponDef>;
    using AssetSndDriverGlobals = Asset<ASSET_TYPE_SNDDRIVER_GLOBALS, SndDriverGlobals>;
    using AssetFx = Asset<ASSET_TYPE_FX, FxEffectDef>;
    using AssetImpactFx = Asset<ASSET_TYPE_IMPACT_FX, FxImpactTable>;
    using AssetRawFile = Asset<ASSET_TYPE_RAWFILE, RawFile>;
    using AssetStringTable = Asset<ASSET_TYPE_STRINGTABLE, StringTable>;
    using AssetPackIndex = Asset<ASSET_TYPE_PACKINDEX, PackIndex>;

    using SubAssetTechnique = SubAsset<SUB_ASSET_TYPE_TECHNIQUE, MaterialTechnique>;
    using SubAssetVertexDecl = SubAsset<SUB_ASSET_TYPE_VERTEX_DECL, MaterialVertexDeclaration>;
    using SubAssetVertexShader = SubAsset<SUB_ASSET_TYPE_VERTEX_SHADER, MaterialVertexShader>;
    using SubAssetAccuracyGraph = SubAsset<SUB_ASSET_TYPE_ACCURACY_GRAPH, AccuracyGraph>;
    using SubAssetFlameTable = SubAsset<SUB_ASSET_TYPE_FLAME_TABLE, FlameTable>;
} // namespace T4Xenon

DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetPhysPreset, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetPhysConstraints, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetDestructibleDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetXAnim, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetXModel, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetMaterial, info.name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetPixelShader, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetTechniqueSet, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetImage, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetSound, aliasName);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetLoadedSound, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetClipMap, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetClipMapPvs, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetComWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetGameWorldSp, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetGameWorldMp, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetMapEnts, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetGfxWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetLightDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetFont, fontName);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetMenuList, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetMenu, window.name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetLocalize, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetWeapon, szInternalName);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetSndDriverGlobals, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetFx, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetImpactFx, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetRawFile, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetStringTable, name);
DEFINE_ASSET_NAME_ACCESSOR(T4Xenon::AssetPackIndex, name);











namespace T4Xenon
{
    enum class EndianOperation
    {
        Decode,
        Encode
    };

    // ---- Endian Swap Helpers

    static inline void EndianSwap(uint8_t&) {}

    static inline void EndianSwap(int8_t&) {}

    static inline void EndianSwap(char&) {}

    static inline void EndianSwap(bool&) {}

    static inline void EndianSwap(uint16_t& v)
    {
        v = endianness::FromBigEndian(v);
    }

    static inline void EndianSwap(int16_t& v)
    {
        v = endianness::FromBigEndian(v);
    }

    static inline void EndianSwap(uint32_t& v)
    {
        v = endianness::FromBigEndian(v);
    }

    static inline void EndianSwap(int32_t& v)
    {
        v = endianness::FromBigEndian(v);
    }

    static inline void EndianSwap(uint64_t& v)
    {
        v = endianness::FromBigEndian(v);
    }

    static inline void EndianSwap(float& v)
    {
        EndianSwap(reinterpret_cast<uint32_t&>(v));
    }

    template<typename T> static inline void EndianSwap(T*& p)
    {
        EndianSwap(reinterpret_cast<uint32_t&>(p));
    }

    template<typename T>
        requires std::is_enum_v<T>
    static inline void EndianSwap(T& v)
    {
        EndianSwap(reinterpret_cast<std::underlying_type_t<T>&>(v));
    }

    template<typename T, size_t N> static inline void EndianSwap(T (&v)[N])
    {
        for (size_t i = 0; i < N; i++)
            EndianSwap(v[i]);
    }

    template<typename T> static inline T EndianSwapDiscriminator(T& value, const EndianOperation operation)
    {
        if (operation == EndianOperation::Decode)
        {
            EndianSwap(value);
            return value;
        }

        const auto hostValue = value;
        EndianSwap(value);
        return hostValue;
    }

    // ---- PhysPreset

    static inline void EndianSwap(T4Xenon::PhysPreset& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.type);
        EndianSwap(v.mass);
        EndianSwap(v.bounce);
        EndianSwap(v.friction);
        EndianSwap(v.bulletForceScale);
        EndianSwap(v.explosiveForceScale);
        EndianSwap(v.sndAliasPrefix);
        EndianSwap(v.piecesSpreadFraction);
        EndianSwap(v.piecesUpwardVelocity);
        // bool tempDefaultToCylinder
        EndianSwap(v.canFloat);
    }

    static inline void EndianSwap(T4Xenon::vec2_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.v);
    }

    static inline void EndianSwap(T4Xenon::vec3_t& v, [[maybe_unused]] const EndianOperation operation = EndianOperation::Decode)
    {
        EndianSwap(v.v);
    }

    // ---- XAnimParts

    static inline void EndianSwap(T4Xenon::XQuat2& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.value);
    }

    static inline void EndianSwap(T4Xenon::XAnimNotifyInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.time);
    }

    static inline void EndianSwap(T4Xenon::XAnimDeltaPart& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.trans);
        EndianSwap(v.quat);
    }

    static inline void EndianSwapPartial(T4Xenon::XAnimPartTrans& v, [[maybe_unused]] const size_t loadedSize, [[maybe_unused]] const EndianOperation operation)
    {
        assert(loadedSize == offsetof(T4Xenon::XAnimPartTrans, u));

        EndianSwap(v.size);
    }

    static inline void
        EndianSwapPartial(T4Xenon::XAnimPartTransFrames& v, [[maybe_unused]] const size_t loadedSize, [[maybe_unused]] const EndianOperation operation)
    {
        assert(loadedSize == offsetof(T4Xenon::XAnimPartTransFrames, indices));

        EndianSwap(v.mins, operation);
        EndianSwap(v.size, operation);
        EndianSwap(v.frames._1);
    }

    static inline void EndianSwap(T4Xenon::XAnimDynamicFrames& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void
        EndianSwapPartial(T4Xenon::XAnimDeltaPartQuat& v, [[maybe_unused]] const size_t loadedSize, [[maybe_unused]] const EndianOperation operation)
    {
        assert(loadedSize == offsetof(T4Xenon::XAnimDeltaPartQuat, u));

        EndianSwap(v.size);
    }

    static inline void
        EndianSwapPartial(T4Xenon::XAnimDeltaPartQuatDataFrames& v, [[maybe_unused]] const size_t loadedSize, [[maybe_unused]] const EndianOperation operation)
    {
        assert(loadedSize == offsetof(T4Xenon::XAnimDeltaPartQuatDataFrames, indices));

        EndianSwap(v.frames);
    }

    static inline void EndianSwap(T4Xenon::XAnimIndices& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::XAnimParts& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.dataByteCount);
        EndianSwap(v.dataShortCount);
        EndianSwap(v.dataIntCount);
        EndianSwap(v.randomDataByteCount);
        EndianSwap(v.randomDataIntCount);
        EndianSwap(v.numframes);

        EndianSwap(v.randomDataShortCount);
        EndianSwap(v.indexCount);

        EndianSwap(v.framerate);
        EndianSwap(v.frequency);
        EndianSwap(v.names);
        EndianSwap(v.dataByte);
        EndianSwap(v.dataShort);
        EndianSwap(v.dataInt);
        EndianSwap(v.randomDataShort);
        EndianSwap(v.randomDataByte);
        EndianSwap(v.randomDataInt);

        // Union of pointers
        EndianSwap(v.indices.data);

        EndianSwap(v.notify);
        EndianSwap(v.deltaPart);
    }

    // ---- XModel

    static inline void EndianSwap(T4Xenon::vec4_t& v, [[maybe_unused]] const EndianOperation operation = EndianOperation::Decode)
    {
        EndianSwap(v.v);
    }

    static inline void EndianSwap(T4Xenon::XModelQuat& v, [[maybe_unused]] const EndianOperation operation = EndianOperation::Decode)
    {
        EndianSwap(v.v);
    }

    static inline void EndianSwap(T4Xenon::XSurfaceTri& v, [[maybe_unused]] const EndianOperation operation = EndianOperation::Decode)
    {
        EndianSwap(v.i);
    }

    static inline void EndianSwap(T4Xenon::GfxColor& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.packed);
    }

    static inline void EndianSwap(T4Xenon::GfxPackedVertex& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.xyz);
        EndianSwap(v.binormalSign);
        EndianSwap(v.color, operation);
        EndianSwap(v.texCoord.packed);
        EndianSwap(v.normal.packed);
        EndianSwap(v.tangent.packed);
    }

    static inline void EndianSwap(T4Xenon::XSurfaceCollisionNode& v, [[maybe_unused]] const EndianOperation operation)
    {
        // XSurfaceCollisionAabb aabb;
        EndianSwap(v.aabb.mins);
        EndianSwap(v.aabb.maxs);
        EndianSwap(v.childBeginIndex);
        EndianSwap(v.childCount);
    }

    static inline void EndianSwap(T4Xenon::XSurfaceCollisionLeaf& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.triangleBeginIndex);
    }

    static inline void EndianSwap(T4Xenon::XModelHighMipBounds& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
    }

    static inline void EndianSwap(T4Xenon::DObjAnimMat& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.quat);
        EndianSwap(v.trans);
        EndianSwap(v.transWeight);
    }

    static inline void EndianSwap(T4Xenon::XModelCollSurf_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.boneIdx);
        EndianSwap(v.contents);
        EndianSwap(v.surfFlags);
    }

    static inline void EndianSwap(T4Xenon::XBoneInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.bounds);
        EndianSwap(v.offset);
        EndianSwap(v.radiusSquared);
    }

    static inline void EndianSwap(T4Xenon::XSurface& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.vertCount);
        EndianSwap(v.triCount);
        EndianSwap(v.triIndices);
        EndianSwap(v.vertInfo.vertCount);
        EndianSwap(v.vertInfo.vertsBlend);
        EndianSwap(v.verts0);
        EndianSwap(v.vertListCount);
        EndianSwap(v.vertList);
        EndianSwap(v.partBits);
    }

    static inline void EndianSwap(T4Xenon::XSurfaceVertexInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.vertCount);
        EndianSwap(v.vertsBlend);
    }

    static inline void EndianSwap(T4Xenon::XRigidVertList& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.boneOffset);
        EndianSwap(v.vertCount);
        EndianSwap(v.triOffset);
        EndianSwap(v.triCount);
        EndianSwap(v.collisionTree);
    }

    static inline void EndianSwap(T4Xenon::XSurfaceCollisionTree& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.trans);
        EndianSwap(v.scale);
        EndianSwap(v.nodeCount);
        EndianSwap(v.nodes);
        EndianSwap(v.leafCount);
        EndianSwap(v.leafs);
    }

    static inline void EndianSwap(T4Xenon::XModelStreamInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.highMipBounds);
    }

    static inline void EndianSwap(T4Xenon::PhysGeomList& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.count);
        EndianSwap(v.geoms);
        EndianSwap(v.mass.centerOfMass);
    }

    static inline void EndianSwap(T4Xenon::PhysGeomInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.brush);
        EndianSwap(v.type);
        EndianSwap(v.orientation);
        EndianSwap(v.offset);
        EndianSwap(v.halfLengths);
    }

    static inline void EndianSwap(T4Xenon::BrushWrapper& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.contents);
        EndianSwap(v.maxs);
        EndianSwap(v.numsides);
        EndianSwap(v.sides);
        EndianSwap(v.axialMaterialNum);
        EndianSwap(v.baseAdjacentSide);
        EndianSwap(v.firstAdjacentSideOffsets);
        // edgeCount[2][3] - unsigned __int8, no swap
        EndianSwap(v.numverts);
        EndianSwap(v.verts);
        EndianSwap(v.totalEdgeCount);
        EndianSwap(v.planes);
    }

    static inline void EndianSwap(T4Xenon::PhysConstraint& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.targetname);
        EndianSwap(v.type);
        EndianSwap(v.attach_point_type1);
        EndianSwap(v.target_index1);
        EndianSwap(v.target_ent1);
        EndianSwap(v.target_bone1);
        EndianSwap(v.attach_point_type2);
        EndianSwap(v.target_index2);
        EndianSwap(v.target_ent2);
        EndianSwap(v.target_bone2);
        EndianSwap(v.offset);
        EndianSwap(v.pos);
        EndianSwap(v.pos2);
        EndianSwap(v.dir);
        EndianSwap(v.flags);
        EndianSwap(v.timeout);
        EndianSwap(v.min_health);
        EndianSwap(v.max_health);
        EndianSwap(v.distance);
        EndianSwap(v.damp);
        EndianSwap(v.power);
        EndianSwap(v.scale);
        EndianSwap(v.spin_scale);
        EndianSwap(v.minAngle);
        EndianSwap(v.maxAngle);
        EndianSwap(v.material);
        EndianSwap(v.constraintHandle);
        EndianSwap(v.rope_index);
    }

    static inline void EndianSwap(T4Xenon::PhysConstraints& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.count);
        for (int i = 0; i < 16; i++)
            EndianSwap(v.data[i], operation);
    }

    static inline void EndianSwap(T4Xenon::DestructibleModel& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.model);
        EndianSwap(v.breakHealth);
        EndianSwap(v.flags);
        EndianSwap(v.breakEffect);
        EndianSwap(v.breakSound);
        EndianSwap(v.breakNotify);
        EndianSwap(v.loopSound);
        EndianSwap(v.spawnModel);
    }

    static inline void EndianSwap(T4Xenon::DestructiblePiece& v, [[maybe_unused]] const EndianOperation operation)
    {
        for (auto& dmodel : v.dmodels)
            EndianSwap(dmodel, operation);

        EndianSwap(v.attachBone);
        EndianSwap(v.attachBoneHash);
        // parentPiece - unsigned char, no swap
        EndianSwap(v.parentDamagePercent);
        EndianSwap(v.bulletDamageScale);
        EndianSwap(v.explosiveDamageScale);
        EndianSwap(v.entityDamageTransfer);
        EndianSwap(v.physConstraints);
        EndianSwap(v.health);
        EndianSwap(v.damageSound);
        EndianSwap(v.burnEffect);
        EndianSwap(v.burnSound);
        EndianSwap(v.enableLabel);
    }

    static inline void EndianSwap(T4Xenon::DestructibleDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.baseModel);
        EndianSwap(v.numPieces);
        EndianSwap(v.pieces);
        EndianSwap(v.clientOnly);
    }

    static inline void EndianSwap(T4Xenon::cbrushside_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.plane);
        EndianSwap(v.materialNum);
        EndianSwap(v.firstAdjacentSideOffset);
        // edgeCount - unsigned __int8, no swap
    }

    static inline void EndianSwap(T4Xenon::XModel& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.boneNames);
        EndianSwap(v.parentList);
        EndianSwap(v.quats);
        EndianSwap(v.trans);
        EndianSwap(v.partClassification);
        EndianSwap(v.baseMat);
        EndianSwap(v.surfs);
        EndianSwap(v.materialHandles);
        for (int i = 0; i < 4; i++)
        {
            EndianSwap(v.lodInfo[i].dist);
            EndianSwap(v.lodInfo[i].numsurfs);
            EndianSwap(v.lodInfo[i].surfIndex);
            EndianSwap(v.lodInfo[i].partBits);
        }
        EndianSwap(v.collSurfs);
        EndianSwap(v.numCollSurfs);
        EndianSwap(v.contents);
        EndianSwap(v.boneInfo);
        EndianSwap(v.radius);
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.numLods);
        EndianSwap(v.collLod);
        EndianSwap(v.streamInfo.highMipBounds);
        EndianSwap(v.memUsage);
        EndianSwap(v.physPreset);
        EndianSwap(v.physGeoms);
        EndianSwap(v.collmap);
        EndianSwap(v.physConstraints);
    }

    // ---- Material

    static inline void EndianSwap(T4Xenon::MaterialVertexDeclaration& v, [[maybe_unused]] const EndianOperation operation)
    {
        // unsigned __int8 streamCount;
        // bool hasOptionalSource;
        // MaterialVertexStreamRouting routing; - all unsigned __int8 fields
    }

    static inline void EndianSwap(T4Xenon::MaterialConstantDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.nameHash);
        // char name[12];
        EndianSwap(v.literal);
    }

    static inline void EndianSwap(T4Xenon::GfxStateBits& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.loadBits.raw);
    }

    static inline void EndianSwap(T4Xenon::MaterialTextureDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.nameHash);
        EndianSwap(v.u.image);
    }

    static inline void EndianSwap(T4Xenon::MaterialInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        // name: XString handle (zone pointer)
        EndianSwap(v.name);

        // gameFlags, sortKey, textureAtlasRowCount, textureAtlasColumnCount: all uint8, no swap needed

        // drawSurf: union with uint64 packed field
        EndianSwap(v.drawSurf.packed);

        // surfaceTypeBits: uint32
        EndianSwap(v.surfaceTypeBits);

        // layeredSurfaceTypes: packed five-bit terrain scorch surface types
        EndianSwap(v.layeredSurfaceTypes);
    }

    static inline void EndianSwap(T4Xenon::MaterialTextureDefInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        // Union: could be either image or water pointer
        // Both are pointers, so we swap as a generic 32-bit pointer
        EndianSwap(v.image);
    }

    static inline void EndianSwap(T4Xenon::water_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        // writable.floatTime: float (32-bit), needs swap
        EndianSwap(v.writable.floatTime);

        // Pointer fields
        EndianSwap(v.H0X);
        EndianSwap(v.H0Y);
        EndianSwap(v.wTerm);

        // Integer fields
        EndianSwap(v.M);
        EndianSwap(v.N);

        // Float fields
        EndianSwap(v.Lx);
        EndianSwap(v.Lz);
        EndianSwap(v.gravity);
        EndianSwap(v.windvel);
        EndianSwap(v.winddir);
        EndianSwap(v.amplitude);

        // Float array
        EndianSwap(v.codeConstant);

        // Image pointer
        EndianSwap(v.image);
    }

    static inline void EndianSwap(T4Xenon::Material& v, [[maybe_unused]] const EndianOperation operation)
    {
        // info: MaterialInfo struct - handle via its fixup function
        EndianSwap(v.info, operation);

        // stateBitsEntry[26]: array of uint8, no swap needed
        // textureCount, constantCount, stateBitsCount, stateFlags, cameraRegion: all uint8, no swap needed

        // Pointer fields
        EndianSwap(v.techniqueSet);
        EndianSwap(v.textureTable);
        EndianSwap(v.constantTable);
        EndianSwap(v.stateBitsTable);
    }

    // ---- MaterialTechniqueSet

    static inline void EndianSwap(T4Xenon::MaterialTechniqueSet& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.remappedTechniqueSet);
        EndianSwap(v.techniques);
    }

    static inline void EndianSwap(T4Xenon::MaterialVertexShader& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);

        auto& ld = v.prog.loadDef;
        EndianSwap(ld.cachedPart);
        EndianSwap(ld.physicalPart);
        EndianSwap(ld.cachedPartSize);
        EndianSwap(ld.physicalPartSize);
    }

    static inline void EndianSwap(T4Xenon::MaterialVertexShaderProgram& v, [[maybe_unused]] const EndianOperation operation)
    {
        // Embedded loadDef is handled separately to avoid double-swapping
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxVertexShaderLoadDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::MaterialPixelShader& v, [[maybe_unused]] const EndianOperation operation)
    {
        // name: XString handle (FOLLOWING / OFFSET / etc.)
        EndianSwap(v.name);

        // prog: union storage from the file is treated as loadDef for zone loading
        auto& ld = v.prog.loadDef;

        EndianSwap(ld.cachedPart);
        EndianSwap(ld.physicalPart);

        EndianSwap(ld.cachedPartSize);
        EndianSwap(ld.physicalPartSize);
    }

    static inline void EndianSwap(T4Xenon::MaterialPixelShaderProgram& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxPixelShaderLoadDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::MaterialShaderArgument& v, [[maybe_unused]] const EndianOperation operation)
    {
        const auto type = EndianSwapDiscriminator(v.type, operation);

        EndianSwap(v.dest);

        switch (type)
        {
        case T4Xenon::MTL_ARG_LITERAL_VERTEX_CONST:
        case T4Xenon::MTL_ARG_LITERAL_PIXEL_CONST:
            // literalConst: pointer
            EndianSwap(v.u.literalConst);
            break;

        case T4Xenon::MTL_ARG_CODE_VERTEX_CONST:
        case T4Xenon::MTL_ARG_CODE_PIXEL_CONST:
            // codeConst: struct with uint16 index + uint8 firstRow + uint8 rowCount
            EndianSwap(v.u.codeConst.index);
            // firstRow and rowCount are uint8, no swap needed
            break;

        case T4Xenon::MTL_ARG_CODE_PIXEL_SAMPLER:
            // codeSampler: uint32
            EndianSwap(v.u.codeSampler);
            break;

        case T4Xenon::MTL_ARG_MATERIAL_VERTEX_CONST:
        case T4Xenon::MTL_ARG_MATERIAL_PIXEL_SAMPLER:
        case T4Xenon::MTL_ARG_MATERIAL_PIXEL_CONST:
            // nameHash: uint32
            EndianSwap(v.u.nameHash);
            break;

        default:
            // Preserve the payload when the argument type has no known union layout.
            break;
        }
    }

    static inline void EndianSwap(T4Xenon::MaterialArgumentDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        // The enclosing MaterialShaderArgument swaps the active union member.
        return;
    }

    static inline void EndianSwap(T4Xenon::MaterialPass& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.vertexDecl);

        EndianSwap(v.vertexShaderArray);

        EndianSwap(v.vertexShader);
        EndianSwap(v.pixelShader);
        EndianSwap(v.args);

        // uint8 fields: no swap
    }

    static inline void
        EndianSwapPartial(T4Xenon::MaterialTechnique& v, [[maybe_unused]] const size_t loadedSize, [[maybe_unused]] const EndianOperation operation)
    {
        assert(loadedSize == offsetof(T4Xenon::MaterialTechnique, passArray));

        EndianSwap(v.name);
        EndianSwap(v.flags);
        EndianSwap(v.passCount);
    }

    // ---- GfxImage

    static inline void EndianSwap(T4Xenon::D3DBaseTexture&, [[maybe_unused]] const EndianOperation operation = EndianOperation::Decode)
    {
        // GPU resource and fetch words retain their serialized little-endian order.
    }

    static inline void EndianSwap(T4Xenon::GfxTexture& v, [[maybe_unused]] const EndianOperation operation)
    {
        // Union with loadDef pointer
        EndianSwap(v.cubemap);
    }

    static inline void EndianSwap(T4Xenon::GfxImageLoadDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        // levelCount: uint8, no swap needed
        // flags: uint8, no swap needed

        // dimensions[3]: array of int16
        EndianSwap(v.dimensions);

        // format: int (32-bit)
        EndianSwap(v.format);

        // texture: GfxTexture union - handle via its fixup function
        EndianSwap(v.texture, operation);
    }

    static inline void EndianSwap(T4Xenon::GfxTextureLoad& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.loadDef);
    }

    static inline void EndianSwap(T4Xenon::GfxImage& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mapType);

        // texture: GfxTexture union
        EndianSwap(v.texture.loadDef);

        // semantic: uint8, no swap needed

        // cardMemory.platform[1]: array of int (32-bit)
        EndianSwap(v.cardMemory.platform[0]);

        // width, height, depth: uint16
        EndianSwap(v.width);
        EndianSwap(v.height);
        EndianSwap(v.depth);

        // category: uint8, no swap needed
        // delayLoadPixels: bool, no swap needed

        // pixels: pointer
        EndianSwap(v.pixels);

        // baseSize: uint (32-bit)
        EndianSwap(v.baseSize);

        // streamSlot: uint16
        EndianSwap(v.streamSlot);

        // streaming: bool, no swap needed

        // name: pointer
        EndianSwap(v.name);
    }

    // ---- snd_alias_list_t

    static inline void EndianSwap(T4Xenon::XAUDIOCHANNELMAPENTRY& v, [[maybe_unused]] const EndianOperation operation)
    {
        // unsigned __int8 InputChannel;
        // unsigned __int8 OutputChannel;
        EndianSwap(v.Volume);
    }

    static inline void EndianSwap(T4Xenon::snd_alias_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.aliasName);
        EndianSwap(v.aliasNameHash);
        EndianSwap(v.subtitle);
        EndianSwap(v.secondaryAliasName);
        EndianSwap(v.chainAliasName);
        EndianSwap(v.soundFile);
        EndianSwap(v.sequence);
        EndianSwap(v.volMin);
        EndianSwap(v.volMax);
        EndianSwap(v.pitchMin);
        EndianSwap(v.pitchMax);
        EndianSwap(v.distMin);
        EndianSwap(v.distMax);
        EndianSwap(v.distReverbMax);
        EndianSwap(v.slavePercentage);
        EndianSwap(v.probability);
        EndianSwap(v.lfePercentage);
        EndianSwap(v.centerPercentage);
        EndianSwap(v.envelopMin);
        EndianSwap(v.envelopMax);
        EndianSwap(v.envelopPercentage);
        EndianSwap(v.minPriority);
        EndianSwap(v.maxPriority);
        EndianSwap(v.minPriorityThreshold);
        EndianSwap(v.maxPriorityThreshold);
        EndianSwap(v.reverbSend);
        EndianSwap(v.gap2);
        EndianSwap(v.gap3);
        EndianSwap(v.occlusionLevel);
        EndianSwap(v.occlusionWetDry);
        EndianSwap(v.moveTime);
        EndianSwap(v.startDelay);
        EndianSwap(v.speakerMap);
        EndianSwap(v.flags);
        EndianSwap(v.volumeFalloffCurve);
        EndianSwap(v.reverbFalloffCurve);
        EndianSwap(v.volumeMinFalloffCurve);
        EndianSwap(v.reverbMinFalloffCurve);
        EndianSwap(v.limitType);
        EndianSwap(v.gap5);
        EndianSwap(v.entityLimitCount);
        EndianSwap(v.gap6);
        EndianSwap(v.randomizeType);
        EndianSwap(v.gap7);
        EndianSwap(v.gap8);
        EndianSwap(v.gap9);
    }

    static inline void EndianSwap(T4Xenon::XAUDIOCHANNELMAP& v, [[maybe_unused]] const EndianOperation operation)
    {
        // EntryCount is a byte, no swap needed.
        // paEntries is part of SpeakerMap::channelMaps in the generated T4Xenon sound code.
        // The enclosing SpeakerMap swaps it so inline array traversal does not double-swap it.
    }

    static inline void EndianSwap(T4Xenon::SoundFile& v, [[maybe_unused]] const EndianOperation operation)
    {
        // type and exists are bytes - no swap
        if (v.type == T4Xenon::SAT_LOADED)
        {
            EndianSwap(v.u.loadSnd);
        }
        else
        {
            EndianSwap(v.u.streamSnd.filename.hash);
            EndianSwap(v.u.streamSnd.filename.dir);
            EndianSwap(v.u.streamSnd.filename.name);
            EndianSwap(v.u.streamSnd.primeSnd);
        }
    }

    static inline void EndianSwap(T4Xenon::SoundFileRef& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::StreamedSound& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.filename.hash);
        EndianSwap(v.filename.dir);
        EndianSwap(v.filename.name);
        EndianSwap(v.primeSnd);
    }

    static inline void EndianSwap(T4Xenon::StreamFileName& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.hash);
        EndianSwap(v.dir);
        EndianSwap(v.name);
    }

    static inline void EndianSwap(T4Xenon::PrimedSound& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.buffer);
        EndianSwap(v.size);
    }

    static inline void EndianSwap(T4Xenon::SpeakerMap& v, [[maybe_unused]] const EndianOperation operation)
    {
        // isDefault is bool (1 byte) - no swap
        EndianSwap(v.name);
        // XAUDIOCHANNELMAP channelMaps[2][2]
        for (int i = 0; i < 2; i++)
        {
            for (int j = 0; j < 2; j++)
            {
                // EntryCount is byte - no swap
                EndianSwap(v.channelMaps[i][j].paEntries);
            }
        }
    }

    static inline void EndianSwap(T4Xenon::snd_alias_list_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.aliasName);
        EndianSwap(v.head);
        EndianSwap(v.count);
    }

    // ---- SndCurve

    static inline void EndianSwap(T4Xenon::SndCurve& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.filename);
        EndianSwap(v.knotCount);

        EndianSwap(v.knots);
    }

    // ---- LoadedSound

    static inline void EndianSwap(T4Xenon::XaSound& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::XAUDIOPACKET_ALIGNED& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::XaSeekTable& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::LoadedSound& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);

        // XaSound sound
        // XAUDIOPACKET_ALIGNED packet
        EndianSwap(v.sound.packet.pBuffer);
        EndianSwap(v.sound.packet.BufferSize);
        EndianSwap(v.sound.packet.LoopCount);
        // XMALOOPREGION XMALoop[6]
        for (int i = 0; i < 6; i++)
        {
            EndianSwap(v.sound.packet.XMALoop[i].LoopStart);
            EndianSwap(v.sound.packet.XMALoop[i].LoopEnd);
            // LoopSubframeEnd and LoopSubframeSkip are bytes - no swap
        }
        EndianSwap(v.sound.packet.pContext);

        // XAUDIOSOURCEFORMAT format
        // SampleType is byte - no swap
        // XAUDIO_SAMPLE_TYPE_XMA == 3 (retail assets and source-voice setup).
        // NumStreams/ChannelCount and DecodeBufferSize are bytes, not dwords.
        if (v.sound.format.SampleType == 3u)
        {
            for (auto& stream : v.sound.format.___u2.Stream)
                EndianSwap(stream.SampleRate);
        }
        else
            EndianSwap(v.sound.format.___u2.SampleRate);

        // XaIwXmaDataInfo xaIwXmaDataInfo
        EndianSwap(v.sound.xaIwXmaDataInfo.totalMsec);

        // XaSeekTable seekTable
        EndianSwap(v.sound.seekTable.size);
        EndianSwap(v.sound.seekTable.data);
    }

    // ---- clipMap_t
    static inline void EndianSwap(T4Xenon::PackIndexEntry& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.hash);
        EndianSwap(value.offset);
        EndianSwap(value.size);
    }

    static inline void EndianSwap(T4Xenon::PackIndexHeader& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.magic);
        EndianSwap(value.timestamp);
        EndianSwap(value.count);
        EndianSwap(value.alignment);
        EndianSwap(value.data_start);
    }

    static inline void EndianSwap(T4Xenon::PackIndex& value, const EndianOperation operation)
    {
        EndianSwap(value.name);
        EndianSwap(value.header, operation);
        EndianSwap(value.entries);
    }

    static inline void EndianSwap(T4Xenon::cplane_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.normal);
        EndianSwap(v.dist);
        // unsigned __int8 type;
        // unsigned __int8 signbits;
        // unsigned __int8 pad[2];
    }

    static inline void EndianSwap(T4Xenon::dmaterial_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        // char material[64];
        EndianSwap(v.surfaceFlags);
        EndianSwap(v.contentFlags);
    }

    static inline void EndianSwap(T4Xenon::cLeaf_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.firstCollAabbIndex);
        EndianSwap(v.collAabbCount);
        EndianSwap(v.brushContents);
        EndianSwap(v.terrainContents);
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.leafBrushNode);
        EndianSwap(v.cluster);
    }

    static inline void EndianSwap(T4Xenon::CollisionBorder& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.distEq);
        EndianSwap(v.zBase);
        EndianSwap(v.zSlope);
        EndianSwap(v.start);
        EndianSwap(v.length);
    }

    static inline void EndianSwap(T4Xenon::CollisionAabbTree& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.origin);
        EndianSwap(v.halfSize);
        EndianSwap(v.materialIndex);
        EndianSwap(v.childCount);
        // Union of ints
        EndianSwap(v.u.firstChildIndex);
    }

    static inline void EndianSwap(T4Xenon::cmodel_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.radius);
        EndianSwap(v.leaf, operation);
    }

    static inline void EndianSwap(T4Xenon::DynEntityPose& v, [[maybe_unused]] const EndianOperation operation)
    {
        // GfxPlacement pose;
        EndianSwap(v.pose.quat);
        EndianSwap(v.pose.origin);
        EndianSwap(v.radius);
    }

    static inline void EndianSwap(T4Xenon::DynEntityClient& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.physObjId);
        EndianSwap(v.flags);
        EndianSwap(v.lightingHandle);
        EndianSwap(v.health);
        EndianSwap(v.burnTime);
        EndianSwap(v.fadeTime);
    }

    static inline void EndianSwap(T4Xenon::DynEntityServer& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.flags);
        EndianSwap(v.health);
    }

    static inline void EndianSwap(T4Xenon::DynEntityColl& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.sector);
        EndianSwap(v.nextEntInSector);
        EndianSwap(v.linkMins);
        EndianSwap(v.linkMaxs);
        EndianSwap(v.contents);
    }

    static inline void EndianSwap(T4Xenon::XModelPieces& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.numpieces);
        EndianSwap(v.pieces);
    }

    static inline void EndianSwap(T4Xenon::cLeafBrushNodeLeaf_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::cLeafBrushNodeData_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::XModelPiece& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.model);
        EndianSwap(v.offset);
    }

    static inline void EndianSwap(T4Xenon::DynEntityDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.type);

        // GfxPlacement pose (embedded)
        EndianSwap(v.pose.quat);
        EndianSwap(v.pose.origin);

        EndianSwap(v.xModel);
        EndianSwap(v.brushModel);
        EndianSwap(v.physicsBrushModel);
        EndianSwap(v.destroyFx);
        EndianSwap(v.destroyPieces);
        EndianSwap(v.physPreset);
        EndianSwap(v.health);

        // PhysMass mass (embedded)
        EndianSwap(v.mass.centerOfMass);

        EndianSwap(v.flags);
        EndianSwap(v.contents);
        EndianSwap(v.targetname);
    }

    static inline void EndianSwap(T4Xenon::cbrush_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.contents);
        EndianSwap(v.maxs);
        EndianSwap(v.numsides);
        EndianSwap(v.sides);
        EndianSwap(v.axialMaterialNum);
        EndianSwap(v.baseAdjacentSide);
        EndianSwap(v.firstAdjacentSideOffsets);
        // edgeCount[2][3] - unsigned __int8, no swap
        EndianSwap(v.numverts);
        EndianSwap(v.verts);
    }

    static inline void EndianSwap(T4Xenon::CollisionPartition& v, [[maybe_unused]] const EndianOperation operation)
    {
        // triCount - unsigned __int8, no swap
        // borderCount - unsigned __int8, no swap
        EndianSwap(v.firstTri);
        EndianSwap(v.nuinds);
        EndianSwap(v.fuind);
        EndianSwap(v.borders);
    }

    static inline void EndianSwap(T4Xenon::cLeafBrushNode_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        // axis - unsigned __int8, no swap
        EndianSwap(v.leafBrushCount);
        EndianSwap(v.contents);

        // cLeafBrushNodeData_t data (union) - axis determines which member
        if (v.axis >= 3)
        {
            // leaf
            EndianSwap(v.data.leaf.brushes);
        }
        else
        {
            // children
            EndianSwap(v.data.children.dist);
            EndianSwap(v.data.children.range);
            EndianSwap(v.data.children.childOffset);
        }
    }

    static inline void EndianSwap(T4Xenon::cNode_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.plane);
        EndianSwap(v.children);
    }

    static inline void EndianSwap(T4Xenon::cStaticModel_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        // cStaticModelWritable writable (embedded)
        EndianSwap(v.writable.nextModelInWorldSector);

        EndianSwap(v.xmodel);
        EndianSwap(v.origin);
        EndianSwap(v.invScaledAxis);
        EndianSwap(v.absmin);
        EndianSwap(v.absmax);
    }

    static inline void EndianSwap(T4Xenon::clipMap_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.isInUse);
        EndianSwap(v.planeCount);
        EndianSwap(v.planes);
        EndianSwap(v.numStaticModels);
        EndianSwap(v.staticModelList);
        EndianSwap(v.numMaterials);
        EndianSwap(v.materials);
        EndianSwap(v.numBrushSides);
        EndianSwap(v.brushsides);
        EndianSwap(v.numBrushEdges);
        EndianSwap(v.brushEdges);
        EndianSwap(v.numNodes);
        EndianSwap(v.nodes);
        EndianSwap(v.numLeafs);
        EndianSwap(v.leafs);
        EndianSwap(v.leafbrushNodesCount);
        EndianSwap(v.leafbrushNodes);
        EndianSwap(v.numLeafBrushes);
        EndianSwap(v.leafbrushes);
        EndianSwap(v.numLeafSurfaces);
        EndianSwap(v.leafsurfaces);
        EndianSwap(v.vertCount);
        EndianSwap(v.verts);
        EndianSwap(v.numBrushVerts);
        EndianSwap(v.brushVerts);
        EndianSwap(v.nuinds);
        EndianSwap(v.uinds);
        EndianSwap(v.triCount);
        EndianSwap(v.triIndices);
        EndianSwap(v.triEdgeIsWalkable);
        EndianSwap(v.borderCount);
        EndianSwap(v.borders);
        EndianSwap(v.partitionCount);
        EndianSwap(v.partitions);
        EndianSwap(v.aabbTreeCount);
        EndianSwap(v.aabbTrees);
        EndianSwap(v.numSubModels);
        EndianSwap(v.cmodels);
        EndianSwap(v.numBrushes);
        EndianSwap(v.brushes);
        EndianSwap(v.numClusters);
        EndianSwap(v.clusterBytes);
        EndianSwap(v.visibility);
        EndianSwap(v.vised);
        EndianSwap(v.mapEnts);
        EndianSwap(v.box_brush);

        // cmodel_t box_model (embedded)
        EndianSwap(v.box_model.mins);
        EndianSwap(v.box_model.maxs);
        EndianSwap(v.box_model.radius);
        // cLeaf_t leaf (embedded in box_model)
        EndianSwap(v.box_model.leaf.firstCollAabbIndex);
        EndianSwap(v.box_model.leaf.collAabbCount);
        EndianSwap(v.box_model.leaf.brushContents);
        EndianSwap(v.box_model.leaf.terrainContents);
        EndianSwap(v.box_model.leaf.mins);
        EndianSwap(v.box_model.leaf.maxs);
        EndianSwap(v.box_model.leaf.leafBrushNode);
        EndianSwap(v.box_model.leaf.cluster);

        EndianSwap(v.originalDynEntCount);
        EndianSwap(v.dynEntCount);
        EndianSwap(v.dynEntDefList);
        EndianSwap(v.dynEntPoseList);
        EndianSwap(v.dynEntClientList);
        EndianSwap(v.dynEntServerList);
        EndianSwap(v.dynEntCollList);
        EndianSwap(v.num_constraints);
        EndianSwap(v.constraints);
        EndianSwap(v.checksum);
    }

    // ---- ComWorld

    static inline void EndianSwap(T4Xenon::ComPrimaryLight& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.cullDist);
        EndianSwap(v.color);
        EndianSwap(v.dir);
        EndianSwap(v.origin);
        EndianSwap(v.radius);
        EndianSwap(v.cosHalfFovOuter);
        EndianSwap(v.cosHalfFovInner);
        EndianSwap(v.cosHalfFovExpanded);
        EndianSwap(v.rotationLimit);
        EndianSwap(v.translationLimit);
        EndianSwap(v.defName);
    }

    static inline void EndianSwap(T4Xenon::ComWaterHeader& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.minx);
        EndianSwap(v.miny);
        EndianSwap(v.maxx);
        EndianSwap(v.maxy);
    }

    static inline void EndianSwap(T4Xenon::ComWaterCell& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.waterheight);
    }

    static inline void EndianSwap(T4Xenon::ComBurnableHeader& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.minx);
        EndianSwap(v.miny);
        EndianSwap(v.maxx);
        EndianSwap(v.maxy);
    }

    static inline void EndianSwap(T4Xenon::ComBurnableSample&, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(T4Xenon::ComBurnableCell& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.x);
        EndianSwap(v.y);
        EndianSwap(v.data);
    }

    static inline void EndianSwap(T4Xenon::ComWorld& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.isInUse);
        EndianSwap(v.primaryLightCount);
        EndianSwap(v.primaryLights);
        EndianSwap(v.waterHeader, operation);
        EndianSwap(v.numWaterCells);
        EndianSwap(v.waterCells);
        EndianSwap(v.burnableHeader, operation);
        EndianSwap(v.numBurnableCells);
        EndianSwap(v.burnableCells);
    }

    // ---- GameWorldSp

    static inline void EndianSwap(T4Xenon::pathbasenode_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.vOrigin);
        EndianSwap(v.type);
    }

    static inline void EndianSwap(T4Xenon::pathlink_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.fDist);
        EndianSwap(v.nodeNum);
        //     unsigned __int8 disconnectCount;
        // unsigned __int8 negotiationLink;
        // unsigned __int8 ubBadPlaceCount[4];
    }

    static inline void EndianSwap(T4Xenon::pathnode_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        // pathnode_constant_t constant (embedded)
        EndianSwap(v.constant.type);
        EndianSwap(v.constant.spawnflags);
        EndianSwap(v.constant.targetname);
        EndianSwap(v.constant.script_linkName);
        EndianSwap(v.constant.script_noteworthy);
        EndianSwap(v.constant.target);
        EndianSwap(v.constant.animscript);
        EndianSwap(v.constant.animscriptfunc);
        EndianSwap(v.constant.vOrigin);
        EndianSwap(v.constant.fAngle);
        EndianSwap(v.constant.forward);
        EndianSwap(v.constant.fRadius);
        EndianSwap(v.constant.minUseDistSq);
        EndianSwap(v.constant.wOverlapNode);
        EndianSwap(v.constant.wChainId);
        EndianSwap(v.constant.wChainDepth);
        EndianSwap(v.constant.wChainParent);
        EndianSwap(v.constant.totalLinkCount);
        EndianSwap(v.constant.Links);

        // pathnode_dynamic_t dynamic (embedded)
        EndianSwap(v.dynamic.pOwner);
        EndianSwap(v.dynamic.iFreeTime);
        EndianSwap(v.dynamic.iValidTime);
        EndianSwap(v.dynamic.inPlayerLOSTime);
        EndianSwap(v.dynamic.wLinkCount);
        EndianSwap(v.dynamic.wOverlapCount);
        EndianSwap(v.dynamic.turretEntNumber);
        EndianSwap(v.dynamic.userCount);

        // pathnode_transient_t transient (embedded)
        EndianSwap(v.transient.iSearchFrame);
        EndianSwap(v.transient.pNextOpen);
        EndianSwap(v.transient.pPrevOpen);
        EndianSwap(v.transient.pParent);
        EndianSwap(v.transient.fCost);
        EndianSwap(v.transient.fHeuristic);
        EndianSwap(v.transient.costFactor);
    }

    static inline void EndianSwap(T4Xenon::pathnode_tree_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        const auto axis = EndianSwapDiscriminator(v.axis, operation);
        EndianSwap(v.dist);
        if (axis >= 0)
        {
            EndianSwap(v.u.child[0]);
            EndianSwap(v.u.child[1]);
        }
        else
        {
            EndianSwap(v.u.s.nodeCount);
            EndianSwap(v.u.s.nodes);
        }
    }

    static inline void EndianSwap(T4Xenon::PathData& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::pathnode_constant_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::pathnode_tree_info_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::pathnode_tree_nodes_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.nodeCount);
        EndianSwap(v.nodes);
    }

    static inline void EndianSwap(T4Xenon::GameWorldSp& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);

        // PathData path (embedded)
        EndianSwap(v.path.nodeCount);
        EndianSwap(v.path.nodes);
        EndianSwap(v.path.basenodes);
        EndianSwap(v.path.chainNodeCount);
        EndianSwap(v.path.chainNodeForNode);
        EndianSwap(v.path.nodeForChainNode);
        EndianSwap(v.path.visBytes);
        EndianSwap(v.path.pathVis);
        EndianSwap(v.path.nodeTreeCount);
        EndianSwap(v.path.nodeTree);
    }

    // ---- GameWorldMp

    static inline void EndianSwap(T4Xenon::GameWorldMp& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);

        // PathData path (embedded)
        EndianSwap(v.path.nodeCount);
        EndianSwap(v.path.nodes);
        EndianSwap(v.path.basenodes);
        EndianSwap(v.path.chainNodeCount);
        EndianSwap(v.path.chainNodeForNode);
        EndianSwap(v.path.nodeForChainNode);
        EndianSwap(v.path.visBytes);
        EndianSwap(v.path.pathVis);
        EndianSwap(v.path.nodeTreeCount);
        EndianSwap(v.path.nodeTree);
    }

    // ---- MapEnts

    static inline void EndianSwap(T4Xenon::MapEnts& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.entityString);
        EndianSwap(v.numEntityChars);
    }

    // ---- GfxWorld

    static inline void EndianSwap(T4Xenon::GfxStreamingAabbTree& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.firstItem);
        EndianSwap(v.itemCount);
        EndianSwap(v.firstChild);
        EndianSwap(v.childCount);
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
    }

    static inline void EndianSwap(T4Xenon::GfxLightGridEntry& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.colorsIndex);
        // unsigned __int8 primaryLightIndex;
        // unsigned __int8 needsTrace;
    }

    static inline void EndianSwap(T4Xenon::GfxLightGridColors& v, [[maybe_unused]] const EndianOperation operation)
    {
        // unsigned __int8 rgb[56][3];
    }

    static inline void EndianSwap(T4Xenon::GfxWorldVertex& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.xyz);
        EndianSwap(v.binormalSign);
        EndianSwap(v.color, operation);
        EndianSwap(v.texCoord);
        EndianSwap(v.lmapCoord);
        EndianSwap(v.normal.packed);
        EndianSwap(v.tangent.packed);
    }

    static inline void EndianSwap(T4Xenon::GfxLightRegionAxis& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.dir);
        EndianSwap(v.midPoint);
        EndianSwap(v.halfSize);
    }

    static inline void EndianSwap(T4Xenon::GfxStaticModelInst& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.groundLighting, operation);
    }

    static inline void EndianSwap(T4Xenon::GfxCullGroup& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.surfaceCount);
        EndianSwap(v.startSurfIndex);
    }

    static inline void EndianSwap(T4Xenon::GfxDrawSurf& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.packed);
    }

    static inline void EndianSwap(T4Xenon::GfxBrushModel& v, [[maybe_unused]] const EndianOperation operation)
    {
        // GfxBrushModelWritable writable;
        EndianSwap(v.writable.mins);
        EndianSwap(v.writable.maxs);
        EndianSwap(v.bounds);
        EndianSwap(v.surfaceCount);
        EndianSwap(v.startSurfIndex);
    }

    static inline void EndianSwap(T4Xenon::GfxSceneDynModel& v, [[maybe_unused]] const EndianOperation operation)
    {
        // XModelDrawInfo info;
        EndianSwap(v.info.lod);
        EndianSwap(v.info.surfId);
        EndianSwap(v.dynEntId);
    }

    static inline void EndianSwap(T4Xenon::GfxSceneDynBrush& v, [[maybe_unused]] const EndianOperation operation)
    {
        // BModelDrawInfo info;
        EndianSwap(v.info.surfId);
        EndianSwap(v.dynEntId);
    }

    static inline void EndianSwap(T4Xenon::GfxReflectionProbe& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.origin);
        EndianSwap(v.reflectionImage);
    }

    static inline void EndianSwap(T4Xenon::GfxLightCorona& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.origin);
        EndianSwap(v.radius);
        EndianSwap(v.color);
        EndianSwap(v.intensity);
    }

    static inline void EndianSwap(T4Xenon::GfxCell& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.aabbTreeCount);
        EndianSwap(v.aabbTree);
        EndianSwap(v.portalCount);
        EndianSwap(v.portals);
        EndianSwap(v.cullGroupCount);
        EndianSwap(v.cullGroups);
        // reflectionProbeCount is byte - no swap
        EndianSwap(v.reflectionProbes);
    }

    static inline void EndianSwap(T4Xenon::GfxAabbTree& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.childCount);
        EndianSwap(v.surfaceCount);
        EndianSwap(v.startSurfIndex);
        EndianSwap(v.smodelIndexCount);
        EndianSwap(v.smodelIndexes);
        EndianSwap(v.childrenOffset);
    }

    static inline void EndianSwap(T4Xenon::GfxPortal& v, [[maybe_unused]] const EndianOperation operation)
    {
        // GfxPortalWritable writable - embedded struct
        // isQueued, isAncestor, recursionDepth, hullPointCount are bytes - no swap
        EndianSwap(v.writable.hullPoints);
        EndianSwap(v.writable.queuedParent);
        // DpvsPlane plane - embedded struct
        EndianSwap(v.plane.coeffs);
        // side[3] and pad are bytes - no swap
        EndianSwap(v.cell);
        EndianSwap(v.vertices);
        // vertexCount is byte - no swap
        EndianSwap(v.hullAxis);
    }

    static inline void EndianSwap(T4Xenon::GfxLightmapArray& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.primary);
        EndianSwap(v.secondary);
    }

    static inline void EndianSwap(T4Xenon::MaterialMemory& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.material);
        EndianSwap(v.memory);
    }

    static inline void EndianSwap(T4Xenon::GfxShadowGeometry& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.surfaceCount);
        EndianSwap(v.smodelCount);
        EndianSwap(v.sortedSurfIndex);
        EndianSwap(v.smodelIndex);
    }

    static inline void EndianSwap(T4Xenon::GfxLightRegion& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.hullCount);
        EndianSwap(v.hulls);
    }

    static inline void EndianSwap(T4Xenon::GfxLightRegionHull& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.kdopMidPoint);
        EndianSwap(v.kdopHalfSize);
        EndianSwap(v.axisCount);
        EndianSwap(v.axis);
    }

    static inline void EndianSwap(T4Xenon::GfxSurface& v, [[maybe_unused]] const EndianOperation operation)
    {
        // srfTriangles_t tris (embedded)
        EndianSwap(v.tris.vertexLayerData);
        EndianSwap(v.tris.firstVertex);
        EndianSwap(v.tris.vertexCount);
        EndianSwap(v.tris.triCount);
        EndianSwap(v.tris.baseIndex);
        EndianSwap(v.tris.topMipMins);
        EndianSwap(v.tris.topMipMaxs);

        EndianSwap(v.pad);
        EndianSwap(v.material);
        // lightmapIndex - unsigned __int8, no swap
        // reflectionProbeIndex - unsigned __int8, no swap
        // primaryLightIndex - unsigned __int8, no swap
        // flags - unsigned __int8, no swap
        EndianSwap(v.bounds);
    }

    static inline void EndianSwap(T4Xenon::GfxStaticModelDrawInst& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.cullDist);
        // GfxPackedPlacement placement
        EndianSwap(v.placement.origin);
        for (int i = 0; i < 3; i++)
            EndianSwap(v.placement.axis[i].packed);
        EndianSwap(v.placement.scale);
        EndianSwap(v.model);
        // unsigned __int8 reflectionProbeIndex;
        // unsigned __int8 primaryLightIndex;
        EndianSwap(v.lightingHandle);
        // unsigned __int8 flags;
        // pad[19] - no swap
    }

    static inline void EndianSwap(T4Xenon::GfxWorldStreamInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxLight& v, [[maybe_unused]] const EndianOperation operation)
    {
        // type and canUseShadowMap are bytes - no swap
        EndianSwap(v.cullDist);
        EndianSwap(v.color);
        EndianSwap(v.dir);
        EndianSwap(v.origin);
        EndianSwap(v.radius);
        EndianSwap(v.cosHalfFovOuter);
        EndianSwap(v.cosHalfFovInner);
        EndianSwap(v.exponent);
        EndianSwap(v.spotShadowIndex);
        EndianSwap(v.def);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldDpvsPlanes& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxLightGrid& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldVertexData& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldVertexLayerData& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::sunflare_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldDpvsStatic& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldDpvsDynamic& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldLodChain& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.origin);
        EndianSwap(v.lastDist);
        EndianSwap(v.firstLodInfo);
        EndianSwap(v.lodInfoCount);
    }

    static inline void EndianSwap(T4Xenon::GfxWorldLodInfo& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.dist);
        EndianSwap(v.firstSurf);
        EndianSwap(v.surfCount);
    }

    static inline void EndianSwap(T4Xenon::GfxWaterBuffer& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.bufferSize);
        EndianSwap(v.buffer);
    }

    static inline void EndianSwap(T4Xenon::GfxWorld& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.baseName);
        EndianSwap(v.planeCount);
        EndianSwap(v.nodeCount);
        EndianSwap(v.indexCount);
        EndianSwap(v.indices);
        // D3DIndexBuffer indexBuffer - opaque 0x20 bytes, no swap needed
        EndianSwap(v.surfaceCount);
        // GfxWorldStreamInfo streamInfo - embedded struct, swap inline
        EndianSwap(v.streamInfo.aabbTreeCount);
        EndianSwap(v.streamInfo.aabbTrees);
        EndianSwap(v.streamInfo.leafRefCount);
        EndianSwap(v.streamInfo.leafRefs);
        EndianSwap(v.skySurfCount);
        EndianSwap(v.skyStartSurfs);
        EndianSwap(v.skyImage);
        // skySamplerState is byte - no swap
        EndianSwap(v.skyBoxModel);
        EndianSwap(v.vertexCount);
        // GfxWorldVertexData vd - embedded struct
        EndianSwap(v.vd.vertices);
        // D3DVertexBuffer worldVb - opaque 0x20 bytes, no swap needed
        EndianSwap(v.vertexLayerDataSize);
        // GfxWorldVertexLayerData vld - embedded struct
        EndianSwap(v.vld.data);
        // D3DVertexBuffer layerVb - opaque 0x20 bytes, no swap needed
        EndianSwap(v.vertexStream2DataSize);
        // SunLightParseParams sunParse - embedded struct
        // name[64] is char array - no swap
        EndianSwap(v.sunParse.ambientScale);
        EndianSwap(v.sunParse.ambientColor);
        EndianSwap(v.sunParse.diffuseFraction);
        EndianSwap(v.sunParse.sunLight);
        EndianSwap(v.sunParse.sunColor);
        EndianSwap(v.sunParse.diffuseColor);
        // diffuseColorHasBeenSet is bool - no swap
        EndianSwap(v.sunParse.angles);
        EndianSwap(v.sunParse.treeScatterIntensity);
        EndianSwap(v.sunParse.treeScatterAmount);
        EndianSwap(v.sunLight);
        EndianSwap(v.sunColorFromBsp);
        EndianSwap(v.sunPrimaryLightIndex);
        EndianSwap(v.primaryLightCount);
        EndianSwap(v.cullGroupCount);
        EndianSwap(v.reflectionProbeCount);
        EndianSwap(v.reflectionProbes);
        EndianSwap(v.reflectionProbeTextures);
        EndianSwap(v.coronaCount);
        EndianSwap(v.coronas);
        // GfxWorldDpvsPlanes dpvsPlanes - embedded struct
        EndianSwap(v.dpvsPlanes.cellCount);
        EndianSwap(v.dpvsPlanes.planes);
        EndianSwap(v.dpvsPlanes.nodes);
        EndianSwap(v.dpvsPlanes.sceneEntCellBits);
        EndianSwap(v.cellBitsCount);
        EndianSwap(v.cells);
        EndianSwap(v.lightmapCount);
        EndianSwap(v.lightmaps);
        // GfxLightGrid lightGrid - embedded struct
        // hasLightRegions is bool - no swap
        EndianSwap(v.lightGrid.sunPrimaryLightIndex);
        EndianSwap(v.lightGrid.mins);
        EndianSwap(v.lightGrid.maxs);
        EndianSwap(v.lightGrid.rowAxis);
        EndianSwap(v.lightGrid.colAxis);
        EndianSwap(v.lightGrid.rowDataStart);
        EndianSwap(v.lightGrid.rawRowDataSize);
        EndianSwap(v.lightGrid.rawRowData);
        EndianSwap(v.lightGrid.entryCount);
        EndianSwap(v.lightGrid.entries);
        EndianSwap(v.lightGrid.colorCount);
        EndianSwap(v.lightGrid.colors);
        EndianSwap(v.lightmapPrimaryTextures);
        EndianSwap(v.lightmapSecondaryTextures);
        EndianSwap(v.modelCount);
        EndianSwap(v.models);
        EndianSwap(v.mins);
        EndianSwap(v.maxs);
        EndianSwap(v.checksum);
        EndianSwap(v.materialMemoryCount);
        EndianSwap(v.materialMemory);
        // sunflare_t sun - embedded struct
        // hasValidData is bool - no swap
        EndianSwap(v.sun.spriteMaterial);
        EndianSwap(v.sun.flareMaterial);
        EndianSwap(v.sun.spriteSize);
        EndianSwap(v.sun.flareMinSize);
        EndianSwap(v.sun.flareMinDot);
        EndianSwap(v.sun.flareMaxSize);
        EndianSwap(v.sun.flareMaxDot);
        EndianSwap(v.sun.flareMaxAlpha);
        EndianSwap(v.sun.flareFadeInTime);
        EndianSwap(v.sun.flareFadeOutTime);
        EndianSwap(v.sun.blindMinDot);
        EndianSwap(v.sun.blindMaxDot);
        EndianSwap(v.sun.blindMaxDarken);
        EndianSwap(v.sun.blindFadeInTime);
        EndianSwap(v.sun.blindFadeOutTime);
        EndianSwap(v.sun.glareMinDot);
        EndianSwap(v.sun.glareMaxDot);
        EndianSwap(v.sun.glareMaxLighten);
        EndianSwap(v.sun.glareFadeInTime);
        EndianSwap(v.sun.glareFadeOutTime);
        EndianSwap(v.sun.sunFxPosition);
        // outdoorLookupMatrix[4][4]
        EndianSwap(v.outdoorLookupMatrix);
        EndianSwap(v.outdoorImage);
        EndianSwap(v.cellCasterBits);
        EndianSwap(v.sceneDynModel);
        EndianSwap(v.sceneDynBrush);
        EndianSwap(v.primaryLightEntityShadowVis);
        EndianSwap(v.primaryLightDynEntShadowVis);
        EndianSwap(v.nonSunPrimaryLightForModelDynEnt);
        EndianSwap(v.shadowGeom);
        EndianSwap(v.lightRegion);
        // GfxWorldDpvsStatic dpvs - embedded struct
        EndianSwap(v.dpvs.smodelCount);
        EndianSwap(v.dpvs.staticSurfaceCount);
        EndianSwap(v.dpvs.litSurfsBegin);
        EndianSwap(v.dpvs.litSurfsEnd);
        EndianSwap(v.dpvs.decalSurfsBegin);
        EndianSwap(v.dpvs.decalSurfsEnd);
        EndianSwap(v.dpvs.emissiveSurfsBegin);
        EndianSwap(v.dpvs.emissiveSurfsEnd);
        EndianSwap(v.dpvs.smodelVisDataCount);
        EndianSwap(v.dpvs.surfaceVisDataCount);
        EndianSwap(v.dpvs.smodelVisData);
        EndianSwap(v.dpvs.surfaceVisData);
        EndianSwap(v.dpvs.lodData);
        EndianSwap(v.dpvs.sortedSurfIndex);
        EndianSwap(v.dpvs.smodelInsts);
        EndianSwap(v.dpvs.surfaces);
        EndianSwap(v.dpvs.cullGroups);
        EndianSwap(v.dpvs.smodelDrawInsts);
        EndianSwap(v.dpvs.surfaceMaterials);
        EndianSwap(v.dpvs.surfaceCastsSunShadow);
        EndianSwap(v.dpvs.usageCount);
        // GfxWorldDpvsDynamic dpvsDyn - embedded struct
        EndianSwap(v.dpvsDyn.dynEntClientWordCount);
        EndianSwap(v.dpvsDyn.dynEntClientCount);
        EndianSwap(v.dpvsDyn.dynEntCellBits);
        EndianSwap(v.dpvsDyn.dynEntVisData);
        EndianSwap(v.worldLodChainCount);
        EndianSwap(v.worldLodChains);
        EndianSwap(v.worldLodInfoCount);
        EndianSwap(v.worldLodInfos);
        EndianSwap(v.worldLodSurfaceCount);
        EndianSwap(v.worldLodSurfaces);
        EndianSwap(v.waterDirection);
        EndianSwap(v.waterBuffers[0], operation);
        EndianSwap(v.waterBuffers[1], operation);
        EndianSwap(v.waterMaterial);
    }

    // ---- GfxLightDef
    static inline void EndianSwap(T4Xenon::GfxLightImage& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.image);
        // samplerState is a byte - no swap
    }

    static inline void EndianSwap(T4Xenon::GfxLightDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        // GfxLightImage attenuation
        EndianSwap(v.attenuation.image);
        // samplerState is a byte - no swap
        EndianSwap(v.lmapLookupStart);
    }

    // ---- Font_s

    static inline void EndianSwap(T4Xenon::Glyph& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.letter);
        // char x0;
        // char y0;
        // unsigned __int8 dx;
        // unsigned __int8 pixelWidth;
        // unsigned __int8 pixelHeight;
        EndianSwap(v.s0);
        EndianSwap(v.t0);
        EndianSwap(v.s1);
        EndianSwap(v.t1);
    }

    static inline void EndianSwap(T4Xenon::Font_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.fontName);
        EndianSwap(v.pixelHeight);
        EndianSwap(v.glyphCount);
        EndianSwap(v.material);
        EndianSwap(v.glowMaterial);
        EndianSwap(v.glyphs);
    }

    // ---- MenuList

    static inline void EndianSwap(T4Xenon::MenuList& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.menuCount);
        EndianSwap(v.menus);
    }

    // ---- menuDef_t

    static inline void EndianSwap(T4Xenon::editFieldDef_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.minVal);
        EndianSwap(v.maxVal);
        EndianSwap(v.defVal);
        EndianSwap(v.range);
        EndianSwap(v.maxChars);
        EndianSwap(v.maxCharsGotoNext);
        EndianSwap(v.maxPaintChars);
        EndianSwap(v.paintOffset);
    }

    static inline void EndianSwap(T4Xenon::windowDef_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.rect.x);
        EndianSwap(v.rect.y);
        EndianSwap(v.rect.w);
        EndianSwap(v.rect.h);
        EndianSwap(v.rect.horzAlign);
        EndianSwap(v.rect.vertAlign);
        EndianSwap(v.rectClient.x);
        EndianSwap(v.rectClient.y);
        EndianSwap(v.rectClient.w);
        EndianSwap(v.rectClient.h);
        EndianSwap(v.rectClient.horzAlign);
        EndianSwap(v.rectClient.vertAlign);
        EndianSwap(v.group);
        EndianSwap(v.style);
        EndianSwap(v.border);
        EndianSwap(v.ownerDraw);
        EndianSwap(v.ownerDrawFlags);
        EndianSwap(v.borderSize);
        EndianSwap(v.staticFlags);
        EndianSwap(v.dynamicFlags);
        EndianSwap(v.nextTime);
        EndianSwap(v.foreColor);
        EndianSwap(v.backColor);
        EndianSwap(v.borderColor);
        EndianSwap(v.outlineColor);
        EndianSwap(v.background);
    }

    static inline void EndianSwap(T4Xenon::ItemKeyHandler& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.key);
        EndianSwap(v.action);
        EndianSwap(v.next);
    }

    static inline void EndianSwap(T4Xenon::statement_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::operandInternalDataUnion& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::Operand& v, [[maybe_unused]] const EndianOperation operation)
    {
        const auto dataType = EndianSwapDiscriminator(v.dataType, operation);

        switch (dataType)
        {
        case T4Xenon::VAL_INT:
            EndianSwap(v.internals.intVal);
            break;

        case T4Xenon::VAL_FLOAT:
            EndianSwap(v.internals.floatVal);
            break;

        case T4Xenon::VAL_STRING:
            EndianSwap(v.internals.stringVal);
            break;

        default:
            assert(false);
            break;
        }
    }

    static inline void EndianSwap(T4Xenon::entryInternalData& v, [[maybe_unused]] const EndianOperation operation)
    {
        // Union - contents swapped based on context in expressionEntry
    }

    static inline void EndianSwap(T4Xenon::expressionEntry& v, [[maybe_unused]] const EndianOperation operation)
    {
        const auto type = EndianSwapDiscriminator(v.type, operation);

        switch (type)
        {
        case T4Xenon::EET_OPERATOR:
            EndianSwap(v.data.op);
            break;

        case T4Xenon::EET_OPERAND:
            EndianSwap(v.data.operand, operation);
            break;

        default:
            assert(false);
            break;
        }
    }

    static inline void EndianSwap(T4Xenon::itemDef_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        // windowDef_t window
        EndianSwap(v.window, operation);

        // rectDef_s textRect[4]
        for (int i = 0; i < 4; i++)
        {
            EndianSwap(v.textRect[i].x);
            EndianSwap(v.textRect[i].y);
            EndianSwap(v.textRect[i].w);
            EndianSwap(v.textRect[i].h);
            EndianSwap(v.textRect[i].horzAlign);
            EndianSwap(v.textRect[i].vertAlign);
        }

        // itemDef_s members
        EndianSwap(v.type);
        EndianSwap(v.dataType);
        EndianSwap(v.alignment);
        EndianSwap(v.fontEnum);
        EndianSwap(v.textAlignMode);
        EndianSwap(v.textalignx);
        EndianSwap(v.textaligny);
        EndianSwap(v.textscale);
        EndianSwap(v.textStyle);
        EndianSwap(v.gameMsgWindowIndex);
        EndianSwap(v.gameMsgWindowMode);
        EndianSwap(v.text);
        EndianSwap(v.itemFlags);
        EndianSwap(v.parent);
        EndianSwap(v.mouseEnterText);
        EndianSwap(v.mouseExitText);
        EndianSwap(v.mouseEnter);
        EndianSwap(v.mouseExit);
        EndianSwap(v.action);
        EndianSwap(v.onAccept);
        EndianSwap(v.onFocus);
        EndianSwap(v.leaveFocus);
        EndianSwap(v.dvar);
        EndianSwap(v.dvarTest);
        EndianSwap(v.onListboxSelectionChange);
        EndianSwap(v.onKey);
        EndianSwap(v.enableDvar);
        EndianSwap(v.dvarFlags);
        EndianSwap(v.focusSound);
        EndianSwap(v.special);
        EndianSwap(v.cursorPos);

        // itemDefData_t typeData (union with pointer)
        EndianSwap(v.typeData.data);

        EndianSwap(v.imageTrack);

        // statement_s visibleExp
        EndianSwap(v.visibleExp.numEntries);
        EndianSwap(v.visibleExp.entries);

        // statement_s textExp
        EndianSwap(v.textExp.numEntries);
        EndianSwap(v.textExp.entries);

        // statement_s materialExp
        EndianSwap(v.materialExp.numEntries);
        EndianSwap(v.materialExp.entries);

        // statement_s rectXExp
        EndianSwap(v.rectXExp.numEntries);
        EndianSwap(v.rectXExp.entries);

        // statement_s rectYExp
        EndianSwap(v.rectYExp.numEntries);
        EndianSwap(v.rectYExp.entries);

        // statement_s rectWExp
        EndianSwap(v.rectWExp.numEntries);
        EndianSwap(v.rectWExp.entries);

        // statement_s rectHExp
        EndianSwap(v.rectHExp.numEntries);
        EndianSwap(v.rectHExp.entries);

        // statement_s forecolorAExp
        EndianSwap(v.forecolorAExp.numEntries);
        EndianSwap(v.forecolorAExp.entries);
    }

    static inline void EndianSwap(T4Xenon::itemDefData_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::listBoxDef_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        // int startPos[4];
        EndianSwap(v.startPos);

        // int endPos[4];
        EndianSwap(v.endPos);

        EndianSwap(v.drawPadding);
        EndianSwap(v.elementWidth);
        EndianSwap(v.elementHeight);
        EndianSwap(v.elementStyle);
        EndianSwap(v.numColumns);

        for (int i = 0; i < 16; i++)
        {
            EndianSwap(v.columnInfo[i].pos);
            EndianSwap(v.columnInfo[i].width);
            EndianSwap(v.columnInfo[i].maxChars);
            EndianSwap(v.columnInfo[i].alignment);
        }

        EndianSwap(v.onDoubleClick);
        EndianSwap(v.notselectable);
        EndianSwap(v.noScrollBars);
        EndianSwap(v.usePaging);

        // int selectBorder[4];
        EndianSwap(v.selectBorder);

        // int disableColor[4];
        EndianSwap(v.disableColor);

        EndianSwap(v.focusColor);
        EndianSwap(v.selectIcon);
        EndianSwap(v.backgroundItemListbox);
        EndianSwap(v.highlightTexture);
    }

    static inline void EndianSwap(T4Xenon::multiDef_s& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.dvarList);
        EndianSwap(v.dvarStr);
        EndianSwap(v.dvarValue);
        EndianSwap(v.count);
        EndianSwap(v.strDef);
    }

    static inline void EndianSwap(T4Xenon::menuDef_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        // windowDef_t window
        EndianSwap(v.window, operation);

        // menuDef_t members
        EndianSwap(v.font);
        EndianSwap(v.fullScreen);
        EndianSwap(v.itemCount);
        EndianSwap(v.fontIndex);
        EndianSwap(v.cursorItem);
        EndianSwap(v.fadeCycle);
        EndianSwap(v.fadeClamp);
        EndianSwap(v.fadeAmount);
        EndianSwap(v.fadeInAmount);
        EndianSwap(v.blurRadius);
        EndianSwap(v.onOpen);
        EndianSwap(v.onClose);
        EndianSwap(v.onESC);
        EndianSwap(v.onFocus);
        EndianSwap(v.onKey);
        EndianSwap(v.visibleExp.numEntries);
        EndianSwap(v.visibleExp.entries);
        EndianSwap(v.allowedBinding);
        EndianSwap(v.soundName);
        EndianSwap(v.imageTrack);
        EndianSwap(v.focusColor);
        EndianSwap(v.disableColor);
        EndianSwap(v.rectXExp.numEntries);
        EndianSwap(v.rectXExp.entries);
        EndianSwap(v.rectYExp.numEntries);
        EndianSwap(v.rectYExp.entries);
        EndianSwap(v.items);
    }

    // ---- LocalizeEntry

    static inline void EndianSwap(T4Xenon::LocalizeEntry& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.value);
    }

    // ---- WeaponDef

    static inline void EndianSwap(T4Xenon::snd_alias_list_name& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.soundName);
    }

    static inline void EndianSwap(T4Xenon::SndAliasCustom& v, [[maybe_unused]] const EndianOperation operation)
    {
        // union of pointers so swap any
        EndianSwap(v.name);
    }

    static inline void EndianSwap(T4Xenon::FlameTable& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.flameVar_streamChunkGravityStart);
        EndianSwap(v.flameVar_streamChunkGravityEnd);
        EndianSwap(v.flameVar_streamChunkMaxSize);
        EndianSwap(v.flameVar_streamChunkStartSize);
        EndianSwap(v.flameVar_streamChunkEndSize);
        EndianSwap(v.flameVar_streamChunkStartSizeRand);
        EndianSwap(v.flameVar_streamChunkEndSizeRand);
        EndianSwap(v.flameVar_streamChunkDistScalar);
        EndianSwap(v.flameVar_streamChunkDistSwayScale);
        EndianSwap(v.flameVar_streamChunkDistSwayVelMax);
        EndianSwap(v.flameVar_streamChunkSpeed);
        EndianSwap(v.flameVar_streamChunkDecel);
        EndianSwap(v.flameVar_streamChunkVelocityAddScale);
        EndianSwap(v.flameVar_streamChunkDuration);
        EndianSwap(v.flameVar_streamChunkDurationScaleMaxVel);
        EndianSwap(v.flameVar_streamChunkDurationVelScalar);
        EndianSwap(v.flameVar_streamChunkSizeSpeedScale);
        EndianSwap(v.flameVar_streamChunkSizeAgeScale);
        EndianSwap(v.flameVar_streamChunkSpawnFireIntervalStart);
        EndianSwap(v.flameVar_streamChunkSpawnFireIntervalEnd);
        EndianSwap(v.flameVar_streamChunkSpawnFireMinLifeFrac);
        EndianSwap(v.flameVar_streamChunkSpawnFireMaxLifeFrac);
        EndianSwap(v.flameVar_streamChunkFireMinLifeFrac);
        EndianSwap(v.flameVar_streamChunkFireMinLifeFracStart);
        EndianSwap(v.flameVar_streamChunkFireMinLifeFracEnd);
        EndianSwap(v.flameVar_streamChunkDripsMinLifeFrac);
        EndianSwap(v.flameVar_streamChunkDripsMinLifeFracStart);
        EndianSwap(v.flameVar_streamChunkDripsMinLifeFracEnd);
        EndianSwap(v.flameVar_streamChunkRotationRange);
        EndianSwap(v.flameVar_streamSizeRandSinWave);
        EndianSwap(v.flameVar_streamSizeRandCosWave);
        EndianSwap(v.flameVar_streamDripsChunkInterval);
        EndianSwap(v.flameVar_streamDripsChunkMinFrac);
        EndianSwap(v.flameVar_streamDripsChunkRandFrac);
        EndianSwap(v.flameVar_streamSmokeChunkInterval);
        EndianSwap(v.flameVar_streamSmokeChunkMinFrac);
        EndianSwap(v.flameVar_streamSmokeChunkRandFrac);
        EndianSwap(v.flameVar_streamChunkCullDistSizeFrac);
        EndianSwap(v.flameVar_streamChunkCullMinLife);
        EndianSwap(v.flameVar_streamChunkCullMaxLife);
        EndianSwap(v.flameVar_streamFuelSizeStart);
        EndianSwap(v.flameVar_streamFuelSizeEnd);
        EndianSwap(v.flameVar_streamFuelLength);
        EndianSwap(v.flameVar_streamFuelNumSegments);
        EndianSwap(v.flameVar_streamFuelAnimLoopTime);
        EndianSwap(v.flameVar_streamFlameSizeStart);
        EndianSwap(v.flameVar_streamFlameSizeEnd);
        EndianSwap(v.flameVar_streamFlameLength);
        EndianSwap(v.flameVar_streamFlameNumSegments);
        EndianSwap(v.flameVar_streamFlameAnimLoopTime);
        EndianSwap(v.flameVar_streamPrimaryLightRadius);
        EndianSwap(v.flameVar_streamPrimaryLightRadiusFlutter);
        EndianSwap(v.flameVar_streamPrimaryLightR);
        EndianSwap(v.flameVar_streamPrimaryLightG);
        EndianSwap(v.flameVar_streamPrimaryLightB);
        EndianSwap(v.flameVar_streamPrimaryLightFlutterR);
        EndianSwap(v.flameVar_streamPrimaryLightFlutterG);
        EndianSwap(v.flameVar_streamPrimaryLightFlutterB);
        EndianSwap(v.flameVar_fireLife);
        EndianSwap(v.flameVar_fireLifeRand);
        EndianSwap(v.flameVar_fireSpeedScale);
        EndianSwap(v.flameVar_fireSpeedScaleRand);
        EndianSwap(v.flameVar_fireVelocityAddZ);
        EndianSwap(v.flameVar_fireVelocityAddZRand);
        EndianSwap(v.flameVar_fireVelocityAddSideways);
        EndianSwap(v.flameVar_fireGravity);
        EndianSwap(v.flameVar_fireGravityEnd);
        EndianSwap(v.flameVar_fireMaxRotVel);
        EndianSwap(v.flameVar_fireFriction);
        EndianSwap(v.flameVar_fireEndSizeAdd);
        EndianSwap(v.flameVar_fireStartSizeScale);
        EndianSwap(v.flameVar_fireEndSizeScale);
        EndianSwap(v.flameVar_dripsLife);
        EndianSwap(v.flameVar_dripsLifeRand);
        EndianSwap(v.flameVar_dripsSpeedScale);
        EndianSwap(v.flameVar_dripsSpeedScaleRand);
        EndianSwap(v.flameVar_dripsVelocityAddZ);
        EndianSwap(v.flameVar_dripsVelocityAddZRand);
        EndianSwap(v.flameVar_dripsVelocityAddSideways);
        EndianSwap(v.flameVar_dripsGravity);
        EndianSwap(v.flameVar_dripsGravityEnd);
        EndianSwap(v.flameVar_dripsMaxRotVel);
        EndianSwap(v.flameVar_dripsFriction);
        EndianSwap(v.flameVar_dripsEndSizeAdd);
        EndianSwap(v.flameVar_dripsStartSizeScale);
        EndianSwap(v.flameVar_dripsEndSizeScale);
        EndianSwap(v.flameVar_smokeLife);
        EndianSwap(v.flameVar_smokeLifeRand);
        EndianSwap(v.flameVar_smokeSpeedScale);
        EndianSwap(v.flameVar_smokeVelocityAddZ);
        EndianSwap(v.flameVar_smokeGravity);
        EndianSwap(v.flameVar_smokeGravityEnd);
        EndianSwap(v.flameVar_smokeMaxRotation);
        EndianSwap(v.flameVar_smokeMaxRotVel);
        EndianSwap(v.flameVar_smokeFriction);
        EndianSwap(v.flameVar_smokeEndSizeAdd);
        EndianSwap(v.flameVar_smokeStartSizeAdd);
        EndianSwap(v.flameVar_smokeOriginSizeOfsZScale);
        EndianSwap(v.flameVar_smokeOriginOfsZ);
        EndianSwap(v.flameVar_smokeFadein);
        EndianSwap(v.flameVar_smokeFadeout);
        EndianSwap(v.flameVar_smokeMaxAlpha);
        EndianSwap(v.flameVar_smokeBrightness);
        EndianSwap(v.flameVar_smokeOriginOffset);
        EndianSwap(v.flameVar_collisionSpeedScale);
        EndianSwap(v.flameVar_collisionVolumeScale);
        EndianSwap(v.name);
        EndianSwap(v.fire);
        EndianSwap(v.smoke);
        EndianSwap(v.heat);
        EndianSwap(v.drips);
        EndianSwap(v.streamFuel);
        EndianSwap(v.streamFuel2);
        EndianSwap(v.streamFlame);
        EndianSwap(v.streamFlame2);
        EndianSwap(v.flameOffLoopSound.name);
        EndianSwap(v.flameIgniteSound.name);
        EndianSwap(v.flameOnLoopSound.name);
        EndianSwap(v.flameCooldownSound.name);
    }

    static inline void EndianSwap(T4Xenon::WeaponDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.szInternalName);
        EndianSwap(v.szDisplayName);
        EndianSwap(v.szOverlayName);
        EndianSwap(v.gunXModel);
        EndianSwap(v.handXModel);
        EndianSwap(v.szXAnims);
        EndianSwap(v.szModeName);
        EndianSwap(v.hideTags);
        EndianSwap(v.notetrackSoundMapKeys);
        EndianSwap(v.notetrackSoundMapValues);
        EndianSwap(v.playerAnimType);
        EndianSwap(v.weapType);
        EndianSwap(v.weapClass);
        EndianSwap(v.penetrateType);
        EndianSwap(v.impactType);
        EndianSwap(v.inventoryType);
        EndianSwap(v.fireType);
        EndianSwap(v.clipType);
        EndianSwap(v.overheatWeapon);
        EndianSwap(v.overheatRate);
        EndianSwap(v.cooldownRate);
        EndianSwap(v.overheatEndVal);
        EndianSwap(v.coolWhileFiring);
        EndianSwap(v.offhandClass);
        EndianSwap(v.stance);
        EndianSwap(v.viewFlashEffect);
        EndianSwap(v.worldFlashEffect);
        EndianSwap(v.pickupSound.name);
        EndianSwap(v.pickupSoundPlayer.name);
        EndianSwap(v.ammoPickupSound.name);
        EndianSwap(v.ammoPickupSoundPlayer.name);
        EndianSwap(v.projectileSound.name);
        EndianSwap(v.pullbackSound.name);
        EndianSwap(v.pullbackSoundPlayer.name);
        EndianSwap(v.fireSound.name);
        EndianSwap(v.fireSoundPlayer.name);
        EndianSwap(v.fireLoopSound.name);
        EndianSwap(v.fireLoopSoundPlayer.name);
        EndianSwap(v.fireStopSound.name);
        EndianSwap(v.fireStopSoundPlayer.name);
        EndianSwap(v.fireLastSound.name);
        EndianSwap(v.fireLastSoundPlayer.name);
        EndianSwap(v.emptyFireSound.name);
        EndianSwap(v.emptyFireSoundPlayer.name);
        EndianSwap(v.crackSound.name);
        EndianSwap(v.whizbySound.name);
        EndianSwap(v.meleeSwipeSound.name);
        EndianSwap(v.meleeSwipeSoundPlayer.name);
        EndianSwap(v.meleeHitSound.name);
        EndianSwap(v.meleeMissSound.name);
        EndianSwap(v.rechamberSound.name);
        EndianSwap(v.rechamberSoundPlayer.name);
        EndianSwap(v.reloadSound.name);
        EndianSwap(v.reloadSoundPlayer.name);
        EndianSwap(v.reloadEmptySound.name);
        EndianSwap(v.reloadEmptySoundPlayer.name);
        EndianSwap(v.reloadStartSound.name);
        EndianSwap(v.reloadStartSoundPlayer.name);
        EndianSwap(v.reloadEndSound.name);
        EndianSwap(v.reloadEndSoundPlayer.name);
        EndianSwap(v.rotateLoopSound.name);
        EndianSwap(v.rotateLoopSoundPlayer.name);
        EndianSwap(v.deploySound.name);
        EndianSwap(v.deploySoundPlayer.name);
        EndianSwap(v.finishDeploySound.name);
        EndianSwap(v.finishDeploySoundPlayer.name);
        EndianSwap(v.breakdownSound.name);
        EndianSwap(v.breakdownSoundPlayer.name);
        EndianSwap(v.finishBreakdownSound.name);
        EndianSwap(v.finishBreakdownSoundPlayer.name);
        EndianSwap(v.detonateSound.name);
        EndianSwap(v.detonateSoundPlayer.name);
        EndianSwap(v.nightVisionWearSound.name);
        EndianSwap(v.nightVisionWearSoundPlayer.name);
        EndianSwap(v.nightVisionRemoveSound.name);
        EndianSwap(v.nightVisionRemoveSoundPlayer.name);
        EndianSwap(v.altSwitchSound.name);
        EndianSwap(v.altSwitchSoundPlayer.name);
        EndianSwap(v.raiseSound.name);
        EndianSwap(v.raiseSoundPlayer.name);
        EndianSwap(v.firstRaiseSound.name);
        EndianSwap(v.firstRaiseSoundPlayer.name);
        EndianSwap(v.putawaySound.name);
        EndianSwap(v.putawaySoundPlayer.name);
        EndianSwap(v.overheatSound.name);
        EndianSwap(v.overheatSoundPlayer.name);
        EndianSwap(v.bounceSound);
        EndianSwap(v.standMountedWeapdef);
        EndianSwap(v.crouchMountedWeapdef);
        EndianSwap(v.proneMountedWeapdef);
        EndianSwap(v.standMountedIndex);
        EndianSwap(v.crouchMountedIndex);
        EndianSwap(v.proneMountedIndex);
        EndianSwap(v.viewShellEjectEffect);
        EndianSwap(v.worldShellEjectEffect);
        EndianSwap(v.viewLastShotEjectEffect);
        EndianSwap(v.worldLastShotEjectEffect);
        EndianSwap(v.reticleCenter);
        EndianSwap(v.reticleSide);
        EndianSwap(v.iReticleCenterSize);
        EndianSwap(v.iReticleSideSize);
        EndianSwap(v.iReticleMinOfs);
        EndianSwap(v.activeReticleType);
        EndianSwap(v.vStandMove);
        EndianSwap(v.vStandRot);
        EndianSwap(v.vDuckedOfs);
        EndianSwap(v.vDuckedMove);
        EndianSwap(v.duckedSprintOfs);
        EndianSwap(v.duckedSprintRot);
        EndianSwap(v.duckedSprintBob);
        EndianSwap(v.duckedSprintScale);
        EndianSwap(v.sprintOfs);
        EndianSwap(v.sprintRot);
        EndianSwap(v.sprintBob);
        EndianSwap(v.sprintScale);
        EndianSwap(v.vDuckedRot);
        EndianSwap(v.vProneOfs);
        EndianSwap(v.vProneMove);
        EndianSwap(v.vProneRot);
        EndianSwap(v.fPosMoveRate);
        EndianSwap(v.fPosProneMoveRate);
        EndianSwap(v.fStandMoveMinSpeed);
        EndianSwap(v.fDuckedMoveMinSpeed);
        EndianSwap(v.fProneMoveMinSpeed);
        EndianSwap(v.fPosRotRate);
        EndianSwap(v.fPosProneRotRate);
        EndianSwap(v.fStandRotMinSpeed);
        EndianSwap(v.fDuckedRotMinSpeed);
        EndianSwap(v.fProneRotMinSpeed);
        EndianSwap(v.worldModel);
        EndianSwap(v.worldClipModel);
        EndianSwap(v.rocketModel);
        EndianSwap(v.knifeModel);
        EndianSwap(v.worldKnifeModel);
        EndianSwap(v.mountedModel);
        EndianSwap(v.hudIcon);
        EndianSwap(v.hudIconRatio);
        EndianSwap(v.ammoCounterIcon);
        EndianSwap(v.ammoCounterIconRatio);
        EndianSwap(v.ammoCounterClip);
        EndianSwap(v.iStartAmmo);
        EndianSwap(v.szAmmoName);
        EndianSwap(v.iAmmoIndex);
        EndianSwap(v.szClipName);
        EndianSwap(v.iClipIndex);
        EndianSwap(v.iHeatIndex);
        EndianSwap(v.iMaxAmmo);
        EndianSwap(v.iClipSize);
        EndianSwap(v.shotCount);
        EndianSwap(v.szSharedAmmoCapName);
        EndianSwap(v.iSharedAmmoCapIndex);
        EndianSwap(v.iSharedAmmoCap);
        EndianSwap(v.unlimitedAmmo);
        EndianSwap(v.damage);
        EndianSwap(v.damageDuration);
        EndianSwap(v.damageInterval);
        EndianSwap(v.playerDamage);
        EndianSwap(v.iMeleeDamage);
        EndianSwap(v.iDamageType);
        EndianSwap(v.iFireDelay);
        EndianSwap(v.iMeleeDelay);
        EndianSwap(v.meleeChargeDelay);
        EndianSwap(v.iDetonateDelay);
        EndianSwap(v.iFireTime);
        EndianSwap(v.iRechamberTime);
        EndianSwap(v.iRechamberBoltTime);
        EndianSwap(v.iHoldFireTime);
        EndianSwap(v.iDetonateTime);
        EndianSwap(v.iMeleeTime);
        EndianSwap(v.meleeChargeTime);
        EndianSwap(v.iReloadTime);
        EndianSwap(v.reloadShowRocketTime);
        EndianSwap(v.iReloadEmptyTime);
        EndianSwap(v.iReloadAddTime);
        EndianSwap(v.reloadEmptyAddTime);
        EndianSwap(v.iReloadStartTime);
        EndianSwap(v.iReloadStartAddTime);
        EndianSwap(v.iReloadEndTime);
        EndianSwap(v.iDropTime);
        EndianSwap(v.iRaiseTime);
        EndianSwap(v.iAltDropTime);
        EndianSwap(v.iAltRaiseTime);
        EndianSwap(v.quickDropTime);
        EndianSwap(v.quickRaiseTime);
        EndianSwap(v.iFirstRaiseTime);
        EndianSwap(v.iEmptyRaiseTime);
        EndianSwap(v.iEmptyDropTime);
        EndianSwap(v.sprintInTime);
        EndianSwap(v.sprintLoopTime);
        EndianSwap(v.sprintOutTime);
        EndianSwap(v.deployTime);
        EndianSwap(v.breakdownTime);
        EndianSwap(v.nightVisionWearTime);
        EndianSwap(v.nightVisionWearTimeFadeOutEnd);
        EndianSwap(v.nightVisionWearTimePowerUp);
        EndianSwap(v.nightVisionRemoveTime);
        EndianSwap(v.nightVisionRemoveTimePowerDown);
        EndianSwap(v.nightVisionRemoveTimeFadeInStart);
        EndianSwap(v.fuseTime);
        EndianSwap(v.aiFuseTime);
        EndianSwap(v.requireLockonToFire);
        EndianSwap(v.noAdsWhenMagEmpty);
        EndianSwap(v.avoidDropCleanup);
        EndianSwap(v.autoAimRange);
        EndianSwap(v.aimAssistRange);
        EndianSwap(v.aimAssistRangeAds);
        EndianSwap(v.mountableWeapon);
        EndianSwap(v.aimPadding);
        EndianSwap(v.enemyCrosshairRange);
        EndianSwap(v.crosshairColorChange);
        EndianSwap(v.moveSpeedScale);
        EndianSwap(v.adsMoveSpeedScale);
        EndianSwap(v.sprintDurationScale);
        EndianSwap(v.fAdsZoomFov);
        EndianSwap(v.fAdsZoomInFrac);
        EndianSwap(v.fAdsZoomOutFrac);
        EndianSwap(v.overlayMaterial);
        EndianSwap(v.overlayMaterialLowRes);
        EndianSwap(v.overlayReticle);
        EndianSwap(v.overlayInterface);
        EndianSwap(v.overlayWidth);
        EndianSwap(v.overlayHeight);
        EndianSwap(v.fAdsBobFactor);
        EndianSwap(v.fAdsViewBobMult);
        EndianSwap(v.fHipSpreadStandMin);
        EndianSwap(v.fHipSpreadDuckedMin);
        EndianSwap(v.fHipSpreadProneMin);
        EndianSwap(v.hipSpreadStandMax);
        EndianSwap(v.hipSpreadDuckedMax);
        EndianSwap(v.hipSpreadProneMax);
        EndianSwap(v.fHipSpreadDecayRate);
        EndianSwap(v.fHipSpreadFireAdd);
        EndianSwap(v.fHipSpreadTurnAdd);
        EndianSwap(v.fHipSpreadMoveAdd);
        EndianSwap(v.fHipSpreadDuckedDecay);
        EndianSwap(v.fHipSpreadProneDecay);
        EndianSwap(v.fHipReticleSidePos);
        EndianSwap(v.iAdsTransInTime);
        EndianSwap(v.iAdsTransOutTime);
        EndianSwap(v.fAdsIdleAmount);
        EndianSwap(v.fHipIdleAmount);
        EndianSwap(v.adsIdleSpeed);
        EndianSwap(v.hipIdleSpeed);
        EndianSwap(v.fIdleCrouchFactor);
        EndianSwap(v.fIdleProneFactor);
        EndianSwap(v.fGunMaxPitch);
        EndianSwap(v.fGunMaxYaw);
        EndianSwap(v.swayMaxAngle);
        EndianSwap(v.swayLerpSpeed);
        EndianSwap(v.swayPitchScale);
        EndianSwap(v.swayYawScale);
        EndianSwap(v.swayHorizScale);
        EndianSwap(v.swayVertScale);
        EndianSwap(v.swayShellShockScale);
        EndianSwap(v.adsSwayMaxAngle);
        EndianSwap(v.adsSwayLerpSpeed);
        EndianSwap(v.adsSwayPitchScale);
        EndianSwap(v.adsSwayYawScale);
        EndianSwap(v.adsSwayHorizScale);
        EndianSwap(v.adsSwayVertScale);
        EndianSwap(v.bRifleBullet);
        EndianSwap(v.armorPiercing);
        EndianSwap(v.bBoltAction);
        EndianSwap(v.aimDownSight);
        EndianSwap(v.bRechamberWhileAds);
        EndianSwap(v.adsViewErrorMin);
        EndianSwap(v.adsViewErrorMax);
        EndianSwap(v.bCookOffHold);
        EndianSwap(v.bClipOnly);
        EndianSwap(v.canUseInVehicle);
        EndianSwap(v.noDropsOrRaises);
        EndianSwap(v.adsFireOnly);
        EndianSwap(v.cancelAutoHolsterWhenEmpty);
        EndianSwap(v.suppressAmmoReserveDisplay);
        EndianSwap(v.enhanced);
        EndianSwap(v.laserSightDuringNightvision);
        EndianSwap(v.bayonet);
        EndianSwap(v.killIcon);
        EndianSwap(v.killIconRatio);
        EndianSwap(v.flipKillIcon);
        EndianSwap(v.dpadIcon);
        EndianSwap(v.dpadIconRatio);
        EndianSwap(v.bNoPartialReload);
        EndianSwap(v.bSegmentedReload);
        EndianSwap(v.noADSAutoReload);
        EndianSwap(v.iReloadAmmoAdd);
        EndianSwap(v.iReloadStartAdd);
        EndianSwap(v.szAltWeaponName);
        EndianSwap(v.altWeaponIndex);
        EndianSwap(v.iDropAmmoMin);
        EndianSwap(v.iDropAmmoMax);
        EndianSwap(v.blocksProne);
        EndianSwap(v.silenced);
        EndianSwap(v.iExplosionRadius);
        EndianSwap(v.iExplosionRadiusMin);
        EndianSwap(v.iExplosionInnerDamage);
        EndianSwap(v.iExplosionOuterDamage);
        EndianSwap(v.damageConeAngle);
        EndianSwap(v.iProjectileSpeed);
        EndianSwap(v.iProjectileSpeedUp);
        EndianSwap(v.iProjectileSpeedForward);
        EndianSwap(v.iProjectileActivateDist);
        EndianSwap(v.projLifetime);
        EndianSwap(v.timeToAccelerate);
        EndianSwap(v.projectileCurvature);
        EndianSwap(v.projectileModel);
        EndianSwap(v.projExplosion);
        EndianSwap(v.projExplosionEffect);
        EndianSwap(v.projExplosionEffectForceNormalUp);
        EndianSwap(v.projDudEffect);
        EndianSwap(v.projExplosionSound.name);
        EndianSwap(v.projDudSound.name);
        EndianSwap(v.mortarShellSound.name);
        EndianSwap(v.tankShellSound.name);
        EndianSwap(v.bProjImpactExplode);
        EndianSwap(v.stickiness);
        EndianSwap(v.hasDetonator);
        EndianSwap(v.timedDetonation);
        EndianSwap(v.rotate);
        EndianSwap(v.holdButtonToThrow);
        EndianSwap(v.freezeMovementWhenFiring);
        EndianSwap(v.lowAmmoWarningThreshold);
        EndianSwap(v.parallelBounce);
        EndianSwap(v.perpendicularBounce);
        EndianSwap(v.projTrailEffect);
        EndianSwap(v.vProjectileColor);
        EndianSwap(v.guidedMissileType);
        EndianSwap(v.maxSteeringAccel);
        EndianSwap(v.projIgnitionDelay);
        EndianSwap(v.projIgnitionEffect);
        EndianSwap(v.projIgnitionSound.name);
        EndianSwap(v.fAdsAimPitch);
        EndianSwap(v.fAdsCrosshairInFrac);
        EndianSwap(v.fAdsCrosshairOutFrac);
        EndianSwap(v.adsGunKickReducedKickBullets);
        EndianSwap(v.adsGunKickReducedKickPercent);
        EndianSwap(v.fAdsGunKickPitchMin);
        EndianSwap(v.fAdsGunKickPitchMax);
        EndianSwap(v.fAdsGunKickYawMin);
        EndianSwap(v.fAdsGunKickYawMax);
        EndianSwap(v.fAdsGunKickAccel);
        EndianSwap(v.fAdsGunKickSpeedMax);
        EndianSwap(v.fAdsGunKickSpeedDecay);
        EndianSwap(v.fAdsGunKickStaticDecay);
        EndianSwap(v.fAdsViewKickPitchMin);
        EndianSwap(v.fAdsViewKickPitchMax);
        EndianSwap(v.fAdsViewKickYawMin);
        EndianSwap(v.fAdsViewKickYawMax);
        EndianSwap(v.fAdsViewKickCenterSpeed);
        EndianSwap(v.fAdsViewScatterMin);
        EndianSwap(v.fAdsViewScatterMax);
        EndianSwap(v.fAdsSpread);
        EndianSwap(v.hipGunKickReducedKickBullets);
        EndianSwap(v.hipGunKickReducedKickPercent);
        EndianSwap(v.fHipGunKickPitchMin);
        EndianSwap(v.fHipGunKickPitchMax);
        EndianSwap(v.fHipGunKickYawMin);
        EndianSwap(v.fHipGunKickYawMax);
        EndianSwap(v.fHipGunKickAccel);
        EndianSwap(v.fHipGunKickSpeedMax);
        EndianSwap(v.fHipGunKickSpeedDecay);
        EndianSwap(v.fHipGunKickStaticDecay);
        EndianSwap(v.fHipViewKickPitchMin);
        EndianSwap(v.fHipViewKickPitchMax);
        EndianSwap(v.fHipViewKickYawMin);
        EndianSwap(v.fHipViewKickYawMax);
        EndianSwap(v.fHipViewKickCenterSpeed);
        EndianSwap(v.fHipViewScatterMin);
        EndianSwap(v.fHipViewScatterMax);
        EndianSwap(v.fightDist);
        EndianSwap(v.maxDist);
        EndianSwap(v.aiVsAiAccuracyGraphName);
        EndianSwap(v.aiVsPlayerAccuracyGraphName);
        EndianSwap(v.aiVsAiAccuracyGraphKnots);
        EndianSwap(v.aiVsPlayerAccuracyGraphKnots);
        EndianSwap(v.originalAiVsAiAccuracyGraphKnots);
        EndianSwap(v.originalAiVsPlayerAccuracyGraphKnots);
        EndianSwap(v.aiVsAiAccuracyGraphKnotCount);
        EndianSwap(v.aiVsPlayerAccuracyGraphKnotCount);
        EndianSwap(v.originalAiVsAiAccuracyGraphKnotCount);
        EndianSwap(v.originalAiVsPlayerAccuracyGraphKnotCount);
        EndianSwap(v.iPositionReloadTransTime);
        EndianSwap(v.leftArc);
        EndianSwap(v.rightArc);
        EndianSwap(v.topArc);
        EndianSwap(v.bottomArc);
        EndianSwap(v.accuracy);
        EndianSwap(v.aiSpread);
        EndianSwap(v.playerSpread);
        EndianSwap(v.minTurnSpeed);
        EndianSwap(v.maxTurnSpeed);
        EndianSwap(v.pitchConvergenceTime);
        EndianSwap(v.yawConvergenceTime);
        EndianSwap(v.suppressTime);
        EndianSwap(v.maxRange);
        EndianSwap(v.fAnimHorRotateInc);
        EndianSwap(v.fPlayerPositionDist);
        EndianSwap(v.szUseHintString);
        EndianSwap(v.dropHintString);
        EndianSwap(v.iUseHintStringIndex);
        EndianSwap(v.dropHintStringIndex);
        EndianSwap(v.horizViewJitter);
        EndianSwap(v.vertViewJitter);
        EndianSwap(v.szScript);
        EndianSwap(v.fOOPosAnimLength);
        EndianSwap(v.minDamage);
        EndianSwap(v.minPlayerDamage);
        EndianSwap(v.fMaxDamageRange);
        EndianSwap(v.fMinDamageRange);
        EndianSwap(v.destabilizationRateTime);
        EndianSwap(v.destabilizationCurvatureMax);
        EndianSwap(v.destabilizeDistance);
        EndianSwap(v.locationDamageMultipliers);
        EndianSwap(v.fireRumble);
        EndianSwap(v.meleeImpactRumble);
        EndianSwap(v.adsDofStart);
        EndianSwap(v.adsDofEnd);
        EndianSwap(v.hipDofStart);
        EndianSwap(v.hipDofEnd);
        EndianSwap(v.flameTableFirstPerson);
        EndianSwap(v.flameTableThirdPerson);
        EndianSwap(v.flameTableFirstPersonPtr);
        EndianSwap(v.flameTableThirdPersonPtr);
        EndianSwap(v.tagFx_preparationEffect);
        EndianSwap(v.tagFlash_preparationEffect);
    }

    // ---- SndDriverGlobals

    static inline void EndianSwap(T4Xenon::snd_reverb_patch_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.room);
        EndianSwap(v.roomHF);
        EndianSwap(v.roomRolloffFactor);
        EndianSwap(v.decayTime);
        EndianSwap(v.decayHFRatio);
        EndianSwap(v.reflections);
        EndianSwap(v.reflectionsDelay);
        EndianSwap(v.reverb);
        EndianSwap(v.reverbDelay);
        EndianSwap(v.diffusion);
        EndianSwap(v.density);
        EndianSwap(v.HFReference);
    }

    static inline void EndianSwap(T4Xenon::snd_bus_info_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.volumeMod);
        EndianSwap(v.maxVoices);
        EndianSwap(v.restricted);
        EndianSwap(v.pausable);
        EndianSwap(v.stopOnDeath);
        EndianSwap(v.isMusic);
        EndianSwap(v.category);
        EndianSwap(v.voiceLimitType);
    }

    static inline void EndianSwap(T4Xenon::snd_curve_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.pointCount);
        EndianSwap(v.points);
    }

    static inline void EndianSwap(T4Xenon::snd_speaker_map& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.input_channel_count);
        EndianSwap(v.output_channel_count);
        EndianSwap(v.volumes);
    }

    static inline void EndianSwap(T4Xenon::snd_speaker_map_set& v, [[maybe_unused]] const EndianOperation operation)
    {
        for (auto& channelMap : v.channelMaps)
            EndianSwap(channelMap, operation);
    }

    static inline void EndianSwap(T4Xenon::snd_master_effect_t& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.masterRingmod);
        EndianSwap(v.reverbRingmod);
        EndianSwap(v.masterLPRatio);
        EndianSwap(v.masterLPDB);
        EndianSwap(v.masterHPRatio);
        EndianSwap(v.masterHPDB);
    }

    static inline void EndianSwap(T4Xenon::SndDriverGlobals& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        for (auto& reverbPatch : v.reverbPatches)
            EndianSwap(reverbPatch, operation);
        for (auto& bus : v.buses)
            EndianSwap(bus, operation);
        for (auto& curve : v.curves)
            EndianSwap(curve, operation);
        for (auto& speakerMap : v.speakerMaps)
            EndianSwap(speakerMap, operation);
        for (auto& masterEffect : v.masterEffects)
            EndianSwap(masterEffect, operation);
    }

    // ---- FXEffectDef

    static inline void EndianSwap(T4Xenon::FxElemVelStateSample& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.local.velocity.base);
        EndianSwap(v.local.velocity.amplitude);
        EndianSwap(v.local.totalDelta.base);
        EndianSwap(v.local.totalDelta.amplitude);
        EndianSwap(v.world.velocity.base);
        EndianSwap(v.world.velocity.amplitude);
        EndianSwap(v.world.totalDelta.base);
        EndianSwap(v.world.totalDelta.amplitude);
    }

    static inline void EndianSwap(T4Xenon::FxElemVisStateSample& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.base.rotationDelta);
        EndianSwap(v.base.rotationTotal);
        EndianSwap(v.base.size);
        EndianSwap(v.base.scale);
        EndianSwap(v.amplitude.rotationDelta);
        EndianSwap(v.amplitude.rotationTotal);
        EndianSwap(v.amplitude.size);
        EndianSwap(v.amplitude.scale);
    }

    static inline void EndianSwap(T4Xenon::FxTrailVertex& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.pos);
        EndianSwap(v.normal);
        EndianSwap(v.texCoord);
    }

    static inline void EndianSwap(T4Xenon::FxElemDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.flags);

        // FxSpawnDef spawn (union - both members have same layout: 2 ints)
        EndianSwap(v.spawn.looping.intervalMsec);
        EndianSwap(v.spawn.looping.count);

        // FxFloatRange spawnRange
        EndianSwap(v.spawnRange.base);
        EndianSwap(v.spawnRange.amplitude);

        // FxFloatRange fadeInRange
        EndianSwap(v.fadeInRange.base);
        EndianSwap(v.fadeInRange.amplitude);

        // FxFloatRange fadeOutRange
        EndianSwap(v.fadeOutRange.base);
        EndianSwap(v.fadeOutRange.amplitude);

        EndianSwap(v.spawnFrustumCullRadius);

        // FxIntRange spawnDelayMsec
        EndianSwap(v.spawnDelayMsec.base);
        EndianSwap(v.spawnDelayMsec.amplitude);

        // FxIntRange lifeSpanMsec
        EndianSwap(v.lifeSpanMsec.base);
        EndianSwap(v.lifeSpanMsec.amplitude);

        // FxFloatRange spawnOrigin[3]
        for (int i = 0; i < 3; i++)
        {
            EndianSwap(v.spawnOrigin[i].base);
            EndianSwap(v.spawnOrigin[i].amplitude);
        }

        // FxFloatRange spawnOffsetRadius
        EndianSwap(v.spawnOffsetRadius.base);
        EndianSwap(v.spawnOffsetRadius.amplitude);

        // FxFloatRange spawnOffsetHeight
        EndianSwap(v.spawnOffsetHeight.base);
        EndianSwap(v.spawnOffsetHeight.amplitude);

        // FxFloatRange spawnAngles[3]
        for (int i = 0; i < 3; i++)
        {
            EndianSwap(v.spawnAngles[i].base);
            EndianSwap(v.spawnAngles[i].amplitude);
        }

        // FxFloatRange angularVelocity[3]
        for (int i = 0; i < 3; i++)
        {
            EndianSwap(v.angularVelocity[i].base);
            EndianSwap(v.angularVelocity[i].amplitude);
        }

        // FxFloatRange initialRotation
        EndianSwap(v.initialRotation.base);
        EndianSwap(v.initialRotation.amplitude);

        // FxFloatRange gravity
        EndianSwap(v.gravity.base);
        EndianSwap(v.gravity.amplitude);

        // FxFloatRange reflectionFactor
        EndianSwap(v.reflectionFactor.base);
        EndianSwap(v.reflectionFactor.amplitude);

        // FxElemAtlas atlas - only entryCount needs swap (rest are bytes)
        EndianSwap(v.atlas.entryCount);

        EndianSwap(v.windInfluence);

        // bytes: elemType, visualCount, velIntervalCount, visStateIntervalCount - no swap

        EndianSwap(v.velSamples);
        EndianSwap(v.visSamples);

        // FxElemDefVisuals visuals - union of pointers, swap as pointer
        EndianSwap(v.visuals.markArray);

        // float collMins[3]
        EndianSwap(v.collMins);

        // float collMaxs[3]
        EndianSwap(v.collMaxs);

        // FxEffectDefRef - union of pointers
        EndianSwap(v.effectOnImpact.handle);
        EndianSwap(v.effectOnDeath.handle);
        EndianSwap(v.effectEmitted.handle);

        // FxFloatRange emitDist
        EndianSwap(v.emitDist.base);
        EndianSwap(v.emitDist.amplitude);

        // FxFloatRange emitDistVariance
        EndianSwap(v.emitDistVariance.base);
        EndianSwap(v.emitDistVariance.amplitude);

        EndianSwap(v.trailDef);

        // bytes: sortOrder, lightingFrac, useItemClip, unused - no swap
    }

    static inline void EndianSwap(T4Xenon::FxElemMarkVisuals& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.materials);
    }

    static inline void EndianSwap(T4Xenon::FxElemVisuals& v, [[maybe_unused]] const EndianOperation operation)
    {
        // Union of pointers - all members overlap, swap any one
        EndianSwap(v.anonymous);
    }

    static inline void EndianSwap(T4Xenon::FxElemDefVisuals& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::FxEffectDefRef& v, [[maybe_unused]] const EndianOperation operation)
    {
        assert(false);
    }

    static inline void EndianSwap(T4Xenon::FxTrailDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.scrollTimeMsec);
        EndianSwap(v.repeatDist);
        EndianSwap(v.splitDist);
        EndianSwap(v.vertCount);
        EndianSwap(v.verts);
        EndianSwap(v.indCount);
        EndianSwap(v.inds);
    }

    static inline void EndianSwap(T4Xenon::FxEffectDef& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.flags);
        EndianSwap(v.totalSize);
        EndianSwap(v.msecLoopingLife);
        EndianSwap(v.elemDefCountLooping);
        EndianSwap(v.elemDefCountOneShot);
        EndianSwap(v.elemDefCountEmission);
        // efPriority and padding are bytes - no swap
        EndianSwap(v.elemDefs);
    }

    // ---- FxImpactTable

    static inline void EndianSwap(T4Xenon::FxImpactEntry& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.nonflesh);
        EndianSwap(v.flesh);
    }

    static inline void EndianSwap(T4Xenon::FxImpactTable& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.table);
    }

    // ---- RawFile

    static inline void EndianSwap(T4Xenon::RawFile& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.len);
        EndianSwap(v.buffer);
    }

    // ---- StringTable

    static inline void EndianSwap(T4Xenon::StringTable& v, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(v.name);
        EndianSwap(v.columnCount);
        EndianSwap(v.rowCount);
        EndianSwap(v.values);
    }

} // namespace T4Xenon

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_clipMap_t final : public AssetLoader
    {
    public:
        Loader_clipMap_t(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<clipMap_t>* Load(clipMap_t** pAsset);
        
    private:
        void LoadArray_cStaticModel_s(bool atStreamStart, size_t count);
        void LoadArray_cbrushside_t(bool atStreamStart, size_t count);
        void LoadArray_cNode_t(bool atStreamStart, size_t count);
        void LoadArray_cLeafBrushNode_s(bool atStreamStart, size_t count);
        void LoadArray_CollisionPartition(bool atStreamStart, size_t count);
        void LoadArray_cbrush_t(bool atStreamStart, size_t count);
        void LoadArray_DynEntityDef(bool atStreamStart, size_t count);
        void LoadArray_XModelPiece(bool atStreamStart, size_t count);
        void LoadArray_PhysConstraint(bool atStreamStart, size_t count);
        void Load_cStaticModel_s(bool atStreamStart);
        void Load_cbrushside_t(bool atStreamStart);
        void Load_cNode_t(bool atStreamStart);
        void Load_cLeafBrushNode_s(bool atStreamStart);
        void Load_cLeafBrushNodeData_t(bool atStreamStart);
        void Load_cLeafBrushNodeLeaf_t(bool atStreamStart);
        void Load_CollisionPartition(bool atStreamStart);
        void Load_cbrush_t(bool atStreamStart);
        void Load_DynEntityDef(bool atStreamStart);
        void Load_XModelPieces(bool atStreamStart);
        void Load_XModelPiece(bool atStreamStart);
        void Load_PhysConstraint(bool atStreamStart);
        void Load_clipMap_t(bool atStreamStart);
        void LoadPtr_clipMap_t(bool atStreamStart);
        void LoadAsset_clipMap_t(clipMap_t** pAsset);
        
        XAssetInfo<clipMap_t>* m_asset_info;
        clipMap_t* varclipMap_t;
        clipMap_t** varclipMap_tPtr;
        
        cStaticModel_s* varcStaticModel_s;
        cbrushside_t* varcbrushside_t;
        cNode_t* varcNode_t;
        cLeafBrushNode_s* varcLeafBrushNode_s;
        cLeafBrushNodeData_t* varcLeafBrushNodeData_t;
        cLeafBrushNodeLeaf_t* varcLeafBrushNodeLeaf_t;
        CollisionPartition* varCollisionPartition;
        cbrush_t* varcbrush_t;
        DynEntityDef* varDynEntityDef;
        XModelPieces* varXModelPieces;
        XModelPiece* varXModelPiece;
        PhysConstraint* varPhysConstraint;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_ComWorld final : public AssetLoader
    {
    public:
        Loader_ComWorld(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<ComWorld>* Load(ComWorld** pAsset);
        
    private:
        void LoadArray_ComPrimaryLight(bool atStreamStart, size_t count);
        void LoadArray_ComBurnableCell(bool atStreamStart, size_t count);
        void Load_ComPrimaryLight(bool atStreamStart);
        void Load_ComBurnableCell(bool atStreamStart);
        void Load_ComWorld(bool atStreamStart);
        void LoadPtr_ComWorld(bool atStreamStart);
        void LoadAsset_ComWorld(ComWorld** pAsset);
        
        XAssetInfo<ComWorld>* m_asset_info;
        ComWorld* varComWorld;
        ComWorld** varComWorldPtr;
        
        ComPrimaryLight* varComPrimaryLight;
        ComBurnableCell* varComBurnableCell;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_DestructibleDef final : public AssetLoader
    {
    public:
        Loader_DestructibleDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<DestructibleDef>* Load(DestructibleDef** pAsset);
        
    private:
        void LoadPtrArray_XModel(bool atStreamStart, size_t count);
        void LoadArray_DestructiblePiece(bool atStreamStart, size_t count);
        void LoadArray_DestructibleModel(bool atStreamStart, size_t count);
        void Load_DestructiblePiece(bool atStreamStart);
        void Load_DestructibleModel(bool atStreamStart);
        void Load_snd_alias_list_name(bool atStreamStart);
        void Load_DestructibleDef(bool atStreamStart);
        void LoadPtr_DestructibleDef(bool atStreamStart);
        void LoadAsset_DestructibleDef(DestructibleDef** pAsset);
        
        XAssetInfo<DestructibleDef>* m_asset_info;
        DestructibleDef* varDestructibleDef;
        DestructibleDef** varDestructibleDefPtr;
        
        DestructiblePiece* varDestructiblePiece;
        DestructibleModel* varDestructibleModel;
        snd_alias_list_name* varsnd_alias_list_name;
        XModel** varXModelPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_Font_s final : public AssetLoader
    {
    public:
        Loader_Font_s(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<Font_s>* Load(Font_s** pAsset);
        
    private:
        void Load_Font_s(bool atStreamStart);
        void LoadPtr_Font_s(bool atStreamStart);
        void LoadAsset_Font_s(Font_s** pAsset);
        
        XAssetInfo<Font_s>* m_asset_info;
        Font_s* varFont_s;
        Font_s** varFont_sPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_FxEffectDef final : public AssetLoader
    {
    public:
        Loader_FxEffectDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<FxEffectDef>* Load(FxEffectDef** pAsset);
        
    private:
        void LoadPtrArray_Material(bool atStreamStart, size_t count);
        void LoadArray_FxElemDef(bool atStreamStart, size_t count);
        void LoadArray_FxElemMarkVisuals(bool atStreamStart, size_t count);
        void LoadArray_FxElemVisuals(bool atStreamStart, size_t count);
        void Load_FxElemDef(bool atStreamStart);
        void Load_FxElemDefVisuals(bool atStreamStart);
        void Load_FxElemMarkVisuals(bool atStreamStart);
        void Load_FxElemVisuals(bool atStreamStart);
        void Load_FxEffectDefRef(bool atStreamStart);
        void Load_FxTrailDef(bool atStreamStart);
        void Load_FxEffectDef(bool atStreamStart);
        void LoadPtr_FxEffectDef(bool atStreamStart);
        void LoadAsset_FxEffectDef(FxEffectDef** pAsset);
        
        XAssetInfo<FxEffectDef>* m_asset_info;
        FxEffectDef* varFxEffectDef;
        FxEffectDef** varFxEffectDefPtr;
        
        FxElemDef* varFxElemDef;
        FxElemDefVisuals* varFxElemDefVisuals;
        FxElemMarkVisuals* varFxElemMarkVisuals;
        FxElemVisuals* varFxElemVisuals;
        FxEffectDefRef* varFxEffectDefRef;
        FxTrailDef* varFxTrailDef;
        Material** varMaterialPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_FxImpactTable final : public AssetLoader
    {
    public:
        Loader_FxImpactTable(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<FxImpactTable>* Load(FxImpactTable** pAsset);
        
    private:
        void LoadPtrArray_FxEffectDef(bool atStreamStart, size_t count);
        void LoadArray_FxImpactEntry(bool atStreamStart, size_t count);
        void Load_FxImpactEntry(bool atStreamStart);
        void Load_FxImpactTable(bool atStreamStart);
        void LoadPtr_FxImpactTable(bool atStreamStart);
        void LoadAsset_FxImpactTable(FxImpactTable** pAsset);
        
        XAssetInfo<FxImpactTable>* m_asset_info;
        FxImpactTable* varFxImpactTable;
        FxImpactTable** varFxImpactTablePtr;
        
        FxImpactEntry* varFxImpactEntry;
        FxEffectDef** varFxEffectDefPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_GameWorldMp final : public AssetLoader
    {
    public:
        Loader_GameWorldMp(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GameWorldMp>* Load(GameWorldMp** pAsset);
        
    private:
        void LoadPtrArray_pathnode_tree_t(bool atStreamStart, size_t count);
        void LoadArray_pathnode_t(bool atStreamStart, size_t count);
        void LoadArray_pathnode_tree_t(bool atStreamStart, size_t count);
        void Load_PathData(bool atStreamStart);
        void Load_pathnode_t(bool atStreamStart);
        void Load_pathnode_constant_t(bool atStreamStart);
        void Load_pathnode_tree_t(bool atStreamStart);
        void Load_pathnode_tree_info_t(bool atStreamStart);
        void Load_pathnode_tree_nodes_t(bool atStreamStart);
        void Load_GameWorldMp(bool atStreamStart);
        void LoadPtr_GameWorldMp(bool atStreamStart);
        void LoadAsset_GameWorldMp(GameWorldMp** pAsset);
        
        XAssetInfo<GameWorldMp>* m_asset_info;
        GameWorldMp* varGameWorldMp;
        GameWorldMp** varGameWorldMpPtr;
        
        PathData* varPathData;
        pathnode_t* varpathnode_t;
        pathnode_constant_t* varpathnode_constant_t;
        pathnode_tree_t* varpathnode_tree_t;
        pathnode_tree_info_t* varpathnode_tree_info_t;
        pathnode_tree_nodes_t* varpathnode_tree_nodes_t;
        pathnode_tree_t** varpathnode_tree_tPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_GameWorldSp final : public AssetLoader
    {
    public:
        Loader_GameWorldSp(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GameWorldSp>* Load(GameWorldSp** pAsset);
        
    private:
        void LoadPtrArray_pathnode_tree_t(bool atStreamStart, size_t count);
        void LoadArray_pathnode_t(bool atStreamStart, size_t count);
        void LoadArray_pathnode_tree_t(bool atStreamStart, size_t count);
        void Load_PathData(bool atStreamStart);
        void Load_pathnode_t(bool atStreamStart);
        void Load_pathnode_constant_t(bool atStreamStart);
        void Load_pathnode_tree_t(bool atStreamStart);
        void Load_pathnode_tree_info_t(bool atStreamStart);
        void Load_pathnode_tree_nodes_t(bool atStreamStart);
        void Load_GameWorldSp(bool atStreamStart);
        void LoadPtr_GameWorldSp(bool atStreamStart);
        void LoadAsset_GameWorldSp(GameWorldSp** pAsset);
        
        XAssetInfo<GameWorldSp>* m_asset_info;
        GameWorldSp* varGameWorldSp;
        GameWorldSp** varGameWorldSpPtr;
        
        PathData* varPathData;
        pathnode_t* varpathnode_t;
        pathnode_constant_t* varpathnode_constant_t;
        pathnode_tree_t* varpathnode_tree_t;
        pathnode_tree_info_t* varpathnode_tree_info_t;
        pathnode_tree_nodes_t* varpathnode_tree_nodes_t;
        pathnode_tree_t** varpathnode_tree_tPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================









namespace T4Xenon
{
    class Loader_GfxImage final : public AssetLoader
    {
    public:
        Loader_GfxImage(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GfxImage>* Load(GfxImage** pAsset);
        
    private:
        void Load_GfxTextureLoad(bool atStreamStart);
        void Load_GfxImageLoadDef(bool atStreamStart);
        void Load_GfxTexture(bool atStreamStart);
        void Load_GfxImage(bool atStreamStart);
        void LoadPtr_GfxImage(bool atStreamStart);
        void LoadAsset_GfxImage(GfxImage** pAsset);
        
        XAssetInfo<GfxImage>* m_asset_info;
        
        GfxImage* varGfxImage;
        GfxImage** varGfxImagePtr;
        
        GfxTextureLoad* varGfxTextureLoad;
        GfxImageLoadDef* varGfxImageLoadDef;
        GfxTexture* varGfxTexture;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_GfxLightDef final : public AssetLoader
    {
    public:
        Loader_GfxLightDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GfxLightDef>* Load(GfxLightDef** pAsset);
        
    private:
        void Load_GfxLightImage(bool atStreamStart);
        void Load_GfxLightDef(bool atStreamStart);
        void LoadPtr_GfxLightDef(bool atStreamStart);
        void LoadAsset_GfxLightDef(GfxLightDef** pAsset);
        
        XAssetInfo<GfxLightDef>* m_asset_info;
        GfxLightDef* varGfxLightDef;
        GfxLightDef** varGfxLightDefPtr;
        
        GfxLightImage* varGfxLightImage;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_GfxWorld final : public AssetLoader
    {
    public:
        Loader_GfxWorld(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GfxWorld>* Load(GfxWorld** pAsset);
        
    private:
        void LoadArray_GfxReflectionProbe(bool atStreamStart, size_t count);
        void LoadArray_GfxCell(bool atStreamStart, size_t count);
        void LoadArray_GfxAabbTree(bool atStreamStart, size_t count);
        void LoadArray_GfxPortal(bool atStreamStart, size_t count);
        void LoadArray_GfxLightmapArray(bool atStreamStart, size_t count);
        void LoadArray_MaterialMemory(bool atStreamStart, size_t count);
        void LoadArray_GfxShadowGeometry(bool atStreamStart, size_t count);
        void LoadArray_GfxLightRegion(bool atStreamStart, size_t count);
        void LoadArray_GfxLightRegionHull(bool atStreamStart, size_t count);
        void LoadArray_GfxSurface(bool atStreamStart, size_t count);
        void LoadArray_GfxStaticModelDrawInst(bool atStreamStart, size_t count);
        void LoadArray_GfxWaterBuffer(bool atStreamStart, size_t count);
        void Load_GfxWorldStreamInfo(bool atStreamStart);
        void Load_GfxLight(bool atStreamStart);
        void Load_GfxReflectionProbe(bool atStreamStart);
        void Load_GfxWorldDpvsPlanes(bool atStreamStart);
        void Load_GfxCell(bool atStreamStart);
        void Load_GfxAabbTree(bool atStreamStart);
        void Load_GfxPortal(bool atStreamStart);
        void Load_GfxLightmapArray(bool atStreamStart);
        void Load_GfxLightGrid(bool atStreamStart);
        void Load_MaterialMemory(bool atStreamStart);
        void Load_GfxWorldVertexData(bool atStreamStart);
        void Load_GfxWorldVertexLayerData(bool atStreamStart);
        void Load_sunflare_t(bool atStreamStart);
        void Load_GfxShadowGeometry(bool atStreamStart);
        void Load_GfxLightRegion(bool atStreamStart);
        void Load_GfxLightRegionHull(bool atStreamStart);
        void Load_GfxWorldDpvsStatic(bool atStreamStart);
        void Load_GfxSurface(bool atStreamStart);
        void Load_GfxStaticModelDrawInst(bool atStreamStart);
        void Load_GfxWorldDpvsDynamic(bool atStreamStart);
        void Load_GfxWaterBuffer(bool atStreamStart);
        void Load_GfxWorld(bool atStreamStart);
        void LoadPtr_GfxWorld(bool atStreamStart);
        void LoadAsset_GfxWorld(GfxWorld** pAsset);
        
        XAssetInfo<GfxWorld>* m_asset_info;
        GfxWorld* varGfxWorld;
        GfxWorld** varGfxWorldPtr;
        
        GfxWorldStreamInfo* varGfxWorldStreamInfo;
        GfxLight* varGfxLight;
        GfxReflectionProbe* varGfxReflectionProbe;
        GfxTexture* varGfxTexture;
        GfxWorldDpvsPlanes* varGfxWorldDpvsPlanes;
        GfxCell* varGfxCell;
        GfxAabbTree* varGfxAabbTree;
        GfxPortal* varGfxPortal;
        GfxLightmapArray* varGfxLightmapArray;
        GfxLightGrid* varGfxLightGrid;
        MaterialMemory* varMaterialMemory;
        GfxWorldVertexData* varGfxWorldVertexData;
        GfxWorldVertexLayerData* varGfxWorldVertexLayerData;
        sunflare_t* varsunflare_t;
        GfxShadowGeometry* varGfxShadowGeometry;
        GfxLightRegion* varGfxLightRegion;
        GfxLightRegionHull* varGfxLightRegionHull;
        GfxWorldDpvsStatic* varGfxWorldDpvsStatic;
        GfxSurface* varGfxSurface;
        GfxStaticModelDrawInst* varGfxStaticModelDrawInst;
        GfxWorldDpvsDynamic* varGfxWorldDpvsDynamic;
        GfxWaterBuffer* varGfxWaterBuffer;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_LoadedSound final : public AssetLoader
    {
    public:
        Loader_LoadedSound(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<LoadedSound>* Load(LoadedSound** pAsset);
        
    private:
        void Load_XaSound(bool atStreamStart);
        void Load_XAUDIOPACKET_ALIGNED(bool atStreamStart);
        void Load_XaSeekTable(bool atStreamStart);
        void Load_LoadedSound(bool atStreamStart);
        void LoadPtr_LoadedSound(bool atStreamStart);
        void LoadAsset_LoadedSound(LoadedSound** pAsset);
        
        XAssetInfo<LoadedSound>* m_asset_info;
        LoadedSound* varLoadedSound;
        LoadedSound** varLoadedSoundPtr;
        
        XaSound* varXaSound;
        XAUDIOPACKET_ALIGNED* varXAUDIOPACKET_ALIGNED;
        XaSeekTable* varXaSeekTable;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_LocalizeEntry final : public AssetLoader
    {
    public:
        Loader_LocalizeEntry(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<LocalizeEntry>* Load(LocalizeEntry** pAsset);
        
    private:
        void Load_LocalizeEntry(bool atStreamStart);
        void LoadPtr_LocalizeEntry(bool atStreamStart);
        void LoadAsset_LocalizeEntry(LocalizeEntry** pAsset);
        
        XAssetInfo<LocalizeEntry>* m_asset_info;
        LocalizeEntry* varLocalizeEntry;
        LocalizeEntry** varLocalizeEntryPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_MapEnts final : public AssetLoader
    {
    public:
        Loader_MapEnts(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<MapEnts>* Load(MapEnts** pAsset);
        
    private:
        void Load_MapEnts(bool atStreamStart);
        void LoadPtr_MapEnts(bool atStreamStart);
        void LoadAsset_MapEnts(MapEnts** pAsset);
        
        XAssetInfo<MapEnts>* m_asset_info;
        MapEnts* varMapEnts;
        MapEnts** varMapEntsPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_Material final : public AssetLoader
    {
    public:
        Loader_Material(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<Material>* Load(Material** pAsset);
        
    private:
        void LoadArray_MaterialTextureDef(bool atStreamStart, size_t count);
        void Load_MaterialInfo(bool atStreamStart);
        void Load_MaterialTextureDef(bool atStreamStart);
        void Load_MaterialTextureDefInfo(bool atStreamStart);
        void Load_water_t(bool atStreamStart);
        void Load_Material(bool atStreamStart);
        void LoadPtr_Material(bool atStreamStart);
        void LoadAsset_Material(Material** pAsset);
        
        XAssetInfo<Material>* m_asset_info;
        Material* varMaterial;
        Material** varMaterialPtr;
        
        MaterialInfo* varMaterialInfo;
        MaterialTextureDef* varMaterialTextureDef;
        MaterialTextureDefInfo* varMaterialTextureDefInfo;
        water_t* varwater_t;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_MaterialPixelShader final : public AssetLoader
    {
    public:
        Loader_MaterialPixelShader(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<MaterialPixelShader>* Load(MaterialPixelShader** pAsset);
        
    private:
        void Load_MaterialPixelShaderProgram(bool atStreamStart);
        void Load_GfxPixelShaderLoadDef(bool atStreamStart);
        void Load_MaterialPixelShader(bool atStreamStart);
        void LoadPtr_MaterialPixelShader(bool atStreamStart);
        void LoadAsset_MaterialPixelShader(MaterialPixelShader** pAsset);
        
        XAssetInfo<MaterialPixelShader>* m_asset_info;
        MaterialPixelShader* varMaterialPixelShader;
        MaterialPixelShader** varMaterialPixelShaderPtr;
        
        MaterialPixelShaderProgram* varMaterialPixelShaderProgram;
        GfxPixelShaderLoadDef* varGfxPixelShaderLoadDef;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_MaterialTechniqueSet final : public AssetLoader
    {
    public:
        Loader_MaterialTechniqueSet(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<MaterialTechniqueSet>* Load(MaterialTechniqueSet** pAsset);
        
    private:
        void LoadPtrArray_MaterialTechnique(bool atStreamStart, size_t count);
        void LoadPtrArray_MaterialVertexShader(bool atStreamStart, size_t count);
        void LoadArray_MaterialPass(bool atStreamStart, size_t count);
        void LoadArray_MaterialShaderArgument(bool atStreamStart, size_t count);
        void Load_MaterialTechnique(bool atStreamStart);
        void Load_MaterialPass(bool atStreamStart);
        void Load_MaterialVertexShader(bool atStreamStart);
        void Load_MaterialVertexShaderProgram(bool atStreamStart);
        void Load_GfxVertexShaderLoadDef(bool atStreamStart);
        void Load_MaterialShaderArgument(bool atStreamStart);
        void Load_MaterialArgumentDef(bool atStreamStart);
        void Load_MaterialTechniqueSet(bool atStreamStart);
        void LoadPtr_MaterialTechniqueSet(bool atStreamStart);
        void LoadAsset_MaterialTechniqueSet(MaterialTechniqueSet** pAsset);
        
        XAssetInfo<MaterialTechniqueSet>* m_asset_info;
        MaterialTechniqueSet* varMaterialTechniqueSet;
        MaterialTechniqueSet** varMaterialTechniqueSetPtr;
        
        MaterialTechnique* varMaterialTechnique;
        MaterialPass* varMaterialPass;
        MaterialVertexShader* varMaterialVertexShader;
        MaterialVertexShaderProgram* varMaterialVertexShaderProgram;
        GfxVertexShaderLoadDef* varGfxVertexShaderLoadDef;
        MaterialShaderArgument* varMaterialShaderArgument;
        MaterialArgumentDef* varMaterialArgumentDef;
        MaterialTechnique** varMaterialTechniquePtr;
        MaterialVertexShader** varMaterialVertexShaderPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_menuDef_t final : public AssetLoader
    {
    public:
        Loader_menuDef_t(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<menuDef_t>* Load(menuDef_t** pAsset);
        
    private:
        void LoadPtrArray_expressionEntry(bool atStreamStart, size_t count);
        void LoadPtrArray_itemDef_s(bool atStreamStart, size_t count);
        void Load_windowDef_t(bool atStreamStart);
        void Load_ItemKeyHandler(bool atStreamStart);
        void Load_statement_s(bool atStreamStart);
        void Load_expressionEntry(bool atStreamStart);
        void Load_entryInternalData(bool atStreamStart);
        void Load_Operand(bool atStreamStart);
        void Load_operandInternalDataUnion(bool atStreamStart);
        void Load_itemDef_s(bool atStreamStart);
        void Load_itemDefData_t(bool atStreamStart);
        void Load_listBoxDef_s(bool atStreamStart);
        void Load_multiDef_s(bool atStreamStart);
        void Load_menuDef_t(bool atStreamStart);
        void LoadPtr_menuDef_t(bool atStreamStart);
        void LoadAsset_menuDef_t(menuDef_t** pAsset);
        
        XAssetInfo<menuDef_t>* m_asset_info;
        menuDef_t* varmenuDef_t;
        menuDef_t** varmenuDef_tPtr;
        
        windowDef_t* varwindowDef_t;
        ItemKeyHandler* varItemKeyHandler;
        statement_s* varstatement_s;
        expressionEntry* varexpressionEntry;
        entryInternalData* varentryInternalData;
        Operand* varOperand;
        operandInternalDataUnion* varoperandInternalDataUnion;
        itemDef_s* varitemDef_s;
        itemDefData_t* varitemDefData_t;
        listBoxDef_s* varlistBoxDef_s;
        multiDef_s* varmultiDef_s;
        expressionEntry** varexpressionEntryPtr;
        itemDef_s** varitemDef_sPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_MenuList final : public AssetLoader
    {
    public:
        Loader_MenuList(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<MenuList>* Load(MenuList** pAsset);
        
    private:
        void LoadPtrArray_menuDef_t(bool atStreamStart, size_t count);
        void Load_MenuList(bool atStreamStart);
        void LoadPtr_MenuList(bool atStreamStart);
        void LoadAsset_MenuList(MenuList** pAsset);
        
        XAssetInfo<MenuList>* m_asset_info;
        MenuList* varMenuList;
        MenuList** varMenuListPtr;
        
        menuDef_t** varmenuDef_tPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_PackIndex final : public AssetLoader
    {
    public:
        Loader_PackIndex(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<PackIndex>* Load(PackIndex** pAsset);
        
    private:
        void Load_PackIndex(bool atStreamStart);
        void LoadPtr_PackIndex(bool atStreamStart);
        void LoadAsset_PackIndex(PackIndex** pAsset);
        
        XAssetInfo<PackIndex>* m_asset_info;
        PackIndex* varPackIndex;
        PackIndex** varPackIndexPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_PhysConstraints final : public AssetLoader
    {
    public:
        Loader_PhysConstraints(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<PhysConstraints>* Load(PhysConstraints** pAsset);
        
    private:
        void LoadArray_PhysConstraint(bool atStreamStart, size_t count);
        void Load_PhysConstraint(bool atStreamStart);
        void Load_PhysConstraints(bool atStreamStart);
        void LoadPtr_PhysConstraints(bool atStreamStart);
        void LoadAsset_PhysConstraints(PhysConstraints** pAsset);
        
        XAssetInfo<PhysConstraints>* m_asset_info;
        PhysConstraints* varPhysConstraints;
        PhysConstraints** varPhysConstraintsPtr;
        
        PhysConstraint* varPhysConstraint;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_PhysPreset final : public AssetLoader
    {
    public:
        Loader_PhysPreset(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<PhysPreset>* Load(PhysPreset** pAsset);
        
    private:
        void Load_PhysPreset(bool atStreamStart);
        void LoadPtr_PhysPreset(bool atStreamStart);
        void LoadAsset_PhysPreset(PhysPreset** pAsset);
        
        XAssetInfo<PhysPreset>* m_asset_info;
        PhysPreset* varPhysPreset;
        PhysPreset** varPhysPresetPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_RawFile final : public AssetLoader
    {
    public:
        Loader_RawFile(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<RawFile>* Load(RawFile** pAsset);
        
    private:
        void Load_RawFile(bool atStreamStart);
        void LoadPtr_RawFile(bool atStreamStart);
        void LoadAsset_RawFile(RawFile** pAsset);
        
        XAssetInfo<RawFile>* m_asset_info;
        RawFile* varRawFile;
        RawFile** varRawFilePtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_snd_alias_list_t final : public AssetLoader
    {
    public:
        Loader_snd_alias_list_t(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<snd_alias_list_t>* Load(snd_alias_list_t** pAsset);
        
    private:
        void LoadArray_snd_alias_t(bool atStreamStart, size_t count);
        void Load_snd_alias_t(bool atStreamStart);
        void Load_SoundFile(bool atStreamStart);
        void Load_SoundFileRef(bool atStreamStart);
        void Load_StreamedSound(bool atStreamStart);
        void Load_StreamFileName(bool atStreamStart);
        void Load_PrimedSound(bool atStreamStart);
        void Load_snd_alias_list_t(bool atStreamStart);
        void LoadPtr_snd_alias_list_t(bool atStreamStart);
        void LoadAsset_snd_alias_list_t(snd_alias_list_t** pAsset);
        
        XAssetInfo<snd_alias_list_t>* m_asset_info;
        snd_alias_list_t* varsnd_alias_list_t;
        snd_alias_list_t** varsnd_alias_list_tPtr;
        
        snd_alias_t* varsnd_alias_t;
        SoundFile* varSoundFile;
        SoundFileRef* varSoundFileRef;
        StreamedSound* varStreamedSound;
        StreamFileName* varStreamFileName;
        PrimedSound* varPrimedSound;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_SndDriverGlobals final : public AssetLoader
    {
    public:
        Loader_SndDriverGlobals(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<SndDriverGlobals>* Load(SndDriverGlobals** pAsset);
        
    private:
        void Load_SndDriverGlobals(bool atStreamStart);
        void LoadPtr_SndDriverGlobals(bool atStreamStart);
        void LoadAsset_SndDriverGlobals(SndDriverGlobals** pAsset);
        
        XAssetInfo<SndDriverGlobals>* m_asset_info;
        SndDriverGlobals* varSndDriverGlobals;
        SndDriverGlobals** varSndDriverGlobalsPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_StringTable final : public AssetLoader
    {
    public:
        Loader_StringTable(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<StringTable>* Load(StringTable** pAsset);
        
    private:
        void Load_StringTable(bool atStreamStart);
        void LoadPtr_StringTable(bool atStreamStart);
        void LoadAsset_StringTable(StringTable** pAsset);
        
        XAssetInfo<StringTable>* m_asset_info;
        StringTable* varStringTable;
        StringTable** varStringTablePtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_WeaponDef final : public AssetLoader
    {
    public:
        Loader_WeaponDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<WeaponDef>* Load(WeaponDef** pAsset);
        
    private:
        void LoadPtrArray_XModel(bool atStreamStart, size_t count);
        void LoadArray_SndAliasCustom(bool atStreamStart, size_t count);
        void Load_SndAliasCustom(bool atStreamStart);
        void Load_snd_alias_list_name(bool atStreamStart);
        void Load_FlameTable(bool atStreamStart);
        void Load_WeaponDef(bool atStreamStart);
        void LoadPtr_WeaponDef(bool atStreamStart);
        void LoadAsset_WeaponDef(WeaponDef** pAsset);
        
        XAssetInfo<WeaponDef>* m_asset_info;
        WeaponDef* varWeaponDef;
        WeaponDef** varWeaponDefPtr;
        
        SndAliasCustom* varSndAliasCustom;
        snd_alias_list_name* varsnd_alias_list_name;
        FlameTable* varFlameTable;
        XModel** varXModelPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_XAnimParts final : public AssetLoader
    {
    public:
        Loader_XAnimParts(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<XAnimParts>* Load(XAnimParts** pAsset);
        
    private:
        void LoadArray_XAnimNotifyInfo(bool atStreamStart, size_t count);
        void Load_XAnimNotifyInfo(bool atStreamStart);
        void Load_XAnimDeltaPart(bool atStreamStart);
        void Load_XAnimPartTrans(bool atStreamStart);
        void Load_XAnimPartTransData(bool atStreamStart);
        void Load_XAnimPartTransFrames(bool atStreamStart);
        void Load_XAnimDynamicIndicesTrans(bool atStreamStart);
        void Load_XAnimDynamicFrames(bool atStreamStart);
        void Load_XAnimDeltaPartQuat(bool atStreamStart);
        void Load_XAnimDeltaPartQuatData(bool atStreamStart);
        void Load_XAnimDeltaPartQuatDataFrames(bool atStreamStart);
        void Load_XAnimDynamicIndicesQuat(bool atStreamStart);
        void Load_XAnimIndices(bool atStreamStart);
        void Load_XAnimParts(bool atStreamStart);
        void LoadPtr_XAnimParts(bool atStreamStart);
        void LoadAsset_XAnimParts(XAnimParts** pAsset);
        
        XAssetInfo<XAnimParts>* m_asset_info;
        XAnimParts* varXAnimParts;
        XAnimParts** varXAnimPartsPtr;
        
        XAnimNotifyInfo* varXAnimNotifyInfo;
        XAnimDeltaPart* varXAnimDeltaPart;
        XAnimPartTrans* varXAnimPartTrans;
        XAnimPartTransData* varXAnimPartTransData;
        XAnimPartTransFrames* varXAnimPartTransFrames;
        XAnimDynamicIndicesTrans* varXAnimDynamicIndicesTrans;
        XAnimDynamicFrames* varXAnimDynamicFrames;
        XAnimDeltaPartQuat* varXAnimDeltaPartQuat;
        XAnimDeltaPartQuatData* varXAnimDeltaPartQuatData;
        XAnimDeltaPartQuatDataFrames* varXAnimDeltaPartQuatDataFrames;
        XAnimDynamicIndicesQuat* varXAnimDynamicIndicesQuat;
        XAnimIndices* varXAnimIndices;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T4Xenon
{
    class Loader_XModel final : public AssetLoader
    {
    public:
        Loader_XModel(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<XModel>* Load(XModel** pAsset);
        
    private:
        void LoadPtrArray_Material(bool atStreamStart, size_t count);
        void LoadArray_XSurface(bool atStreamStart, size_t count);
        void LoadArray_XRigidVertList(bool atStreamStart, size_t count);
        void LoadArray_PhysGeomInfo(bool atStreamStart, size_t count);
        void LoadArray_cbrushside_t(bool atStreamStart, size_t count);
        void Load_XSurface(bool atStreamStart);
        void Load_XSurfaceVertexInfo(bool atStreamStart);
        void Load_XRigidVertList(bool atStreamStart);
        void Load_XSurfaceCollisionTree(bool atStreamStart);
        void Load_XModelStreamInfo(bool atStreamStart);
        void Load_PhysGeomList(bool atStreamStart);
        void Load_PhysGeomInfo(bool atStreamStart);
        void Load_BrushWrapper(bool atStreamStart);
        void Load_cbrushside_t(bool atStreamStart);
        void Load_XModel(bool atStreamStart);
        void LoadPtr_XModel(bool atStreamStart);
        void LoadAsset_XModel(XModel** pAsset);
        
        XAssetInfo<XModel>* m_asset_info;
        XModel* varXModel;
        XModel** varXModelPtr;
        
        XSurface* varXSurface;
        XSurfaceVertexInfo* varXSurfaceVertexInfo;
        XRigidVertList* varXRigidVertList;
        XSurfaceCollisionTree* varXSurfaceCollisionTree;
        XModelStreamInfo* varXModelStreamInfo;
        PhysGeomList* varPhysGeomList;
        PhysGeomInfo* varPhysGeomInfo;
        BrushWrapper* varBrushWrapper;
        cbrushside_t* varcbrushside_t;
        Material** varMaterialPtr;
    };
}

using namespace T4Xenon;
// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:










using namespace T4Xenon;

Loader_clipMap_t::Loader_clipMap_t(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetClipMapPvs::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varclipMap_t = nullptr;
    varclipMap_tPtr = nullptr;
    
    varcStaticModel_s = nullptr;
    varcbrushside_t = nullptr;
    varcNode_t = nullptr;
    varcLeafBrushNode_s = nullptr;
    varcLeafBrushNodeData_t = nullptr;
    varcLeafBrushNodeLeaf_t = nullptr;
    varCollisionPartition = nullptr;
    varcbrush_t = nullptr;
    varDynEntityDef = nullptr;
    varXModelPieces = nullptr;
    varXModelPiece = nullptr;
    varPhysConstraint = nullptr;
}

XAssetInfo<clipMap_t>* Loader_clipMap_t::Load(clipMap_t** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varclipMap_tPtr = pAsset;
    LoadPtr_clipMap_t(false);
    

    
    return m_asset_info;
}

void Loader_clipMap_t::LoadArray_cStaticModel_s(const bool atStreamStart, const size_t count)
{
    assert(varcStaticModel_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cStaticModel_s>(varcStaticModel_s, "cStaticModel_s", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varcStaticModel_s[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varcStaticModel_s;
    for (size_t index = 0; index < count; index++)
    {
        varcStaticModel_s = var;
        Load_cStaticModel_s(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_cbrushside_t(const bool atStreamStart, const size_t count)
{
    assert(varcbrushside_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cbrushside_t>(varcbrushside_t, "cbrushside_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varcbrushside_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varcbrushside_t;
    for (size_t index = 0; index < count; index++)
    {
        varcbrushside_t = var;
        Load_cbrushside_t(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_cNode_t(const bool atStreamStart, const size_t count)
{
    assert(varcNode_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cNode_t>(varcNode_t, "cNode_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varcNode_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varcNode_t;
    for (size_t index = 0; index < count; index++)
    {
        varcNode_t = var;
        Load_cNode_t(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_cLeafBrushNode_s(const bool atStreamStart, const size_t count)
{
    assert(varcLeafBrushNode_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cLeafBrushNode_s>(varcLeafBrushNode_s, "cLeafBrushNode_s", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varcLeafBrushNode_s[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varcLeafBrushNode_s;
    for (size_t index = 0; index < count; index++)
    {
        varcLeafBrushNode_s = var;
        Load_cLeafBrushNode_s(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_CollisionPartition(const bool atStreamStart, const size_t count)
{
    assert(varCollisionPartition != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<CollisionPartition>(varCollisionPartition, "CollisionPartition", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varCollisionPartition[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varCollisionPartition;
    for (size_t index = 0; index < count; index++)
    {
        varCollisionPartition = var;
        Load_CollisionPartition(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_cbrush_t(const bool atStreamStart, const size_t count)
{
    assert(varcbrush_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cbrush_t>(varcbrush_t, "cbrush_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varcbrush_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varcbrush_t;
    for (size_t index = 0; index < count; index++)
    {
        varcbrush_t = var;
        Load_cbrush_t(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_DynEntityDef(const bool atStreamStart, const size_t count)
{
    assert(varDynEntityDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DynEntityDef>(varDynEntityDef, "DynEntityDef", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varDynEntityDef[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varDynEntityDef;
    for (size_t index = 0; index < count; index++)
    {
        varDynEntityDef = var;
        Load_DynEntityDef(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_XModelPiece(const bool atStreamStart, const size_t count)
{
    assert(varXModelPiece != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelPiece>(varXModelPiece, "XModelPiece", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varXModelPiece[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varXModelPiece;
    for (size_t index = 0; index < count; index++)
    {
        varXModelPiece = var;
        Load_XModelPiece(false);
        var++;
    }
}

void Loader_clipMap_t::LoadArray_PhysConstraint(const bool atStreamStart, const size_t count)
{
    assert(varPhysConstraint != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysConstraint>(varPhysConstraint, "PhysConstraint", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varPhysConstraint[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varPhysConstraint;
    for (size_t index = 0; index < count; index++)
    {
        varPhysConstraint = var;
        Load_PhysConstraint(false);
        var++;
    }
}

void Loader_clipMap_t::Load_cStaticModel_s(const bool atStreamStart)
{
    assert(varcStaticModel_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cStaticModel_s>(varcStaticModel_s, "cStaticModel_s"); // Size: 80
        EndianSwap(*varcStaticModel_s, EndianOperation::Decode);
    }
    
    if (varcStaticModel_s->xmodel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varcStaticModel_s->xmodel);
    }
}

void Loader_clipMap_t::Load_cbrushside_t(const bool atStreamStart)
{
    assert(varcbrushside_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cbrushside_t>(varcbrushside_t, "cbrushside_t"); // Size: 12
        EndianSwap(*varcbrushside_t, EndianOperation::Decode);
    }
    
    if (varcbrushside_t->plane)
    {
        const auto zonePtrType = GetZonePointerType(varcbrushside_t->plane);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrushside_t->plane = m_stream.Alloc<cplane_s>(4, &(varcbrushside_t->plane), "cplane_s");
            m_stream.Load<cplane_s>(varcbrushside_t->plane, "cplane_s");
            EndianSwap(*varcbrushside_t->plane, EndianOperation::Decode);
        }
        else
        {
            varcbrushside_t->plane = m_stream.ConvertOffsetToPointerNative(varcbrushside_t->plane);
        }
    }
}

void Loader_clipMap_t::Load_cNode_t(const bool atStreamStart)
{
    assert(varcNode_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cNode_t>(varcNode_t, "cNode_t"); // Size: 8
        EndianSwap(*varcNode_t, EndianOperation::Decode);
    }
    
    if (varcNode_t->plane)
    {
        const auto zonePtrType = GetZonePointerType(varcNode_t->plane);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcNode_t->plane = m_stream.Alloc<cplane_s>(4, &(varcNode_t->plane), "cplane_s");
            m_stream.Load<cplane_s>(varcNode_t->plane, "cplane_s");
            EndianSwap(*varcNode_t->plane, EndianOperation::Decode);
        }
        else
        {
            varcNode_t->plane = m_stream.ConvertOffsetToPointerNative(varcNode_t->plane);
        }
    }
}

void Loader_clipMap_t::Load_cLeafBrushNode_s(const bool atStreamStart)
{
    assert(varcLeafBrushNode_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cLeafBrushNode_s>(varcLeafBrushNode_s, "cLeafBrushNode_s"); // Size: 20
        EndianSwap(*varcLeafBrushNode_s, EndianOperation::Decode);
    }
    
    varcLeafBrushNodeData_t = &varcLeafBrushNode_s->data;
    Load_cLeafBrushNodeData_t(false);
}

void Loader_clipMap_t::Load_cLeafBrushNodeData_t(const bool atStreamStart)
{
    assert(varcLeafBrushNodeData_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cLeafBrushNodeData_t>(varcLeafBrushNodeData_t, "cLeafBrushNodeData_t"); // Size: 12
        EndianSwap(*varcLeafBrushNodeData_t, EndianOperation::Decode);
    }
    
    if (varcLeafBrushNode_s->leafBrushCount > 0)
    {
        varcLeafBrushNodeLeaf_t = &varcLeafBrushNodeData_t->leaf;
        Load_cLeafBrushNodeLeaf_t(false);
    }
}

void Loader_clipMap_t::Load_cLeafBrushNodeLeaf_t(const bool atStreamStart)
{
    assert(varcLeafBrushNodeLeaf_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cLeafBrushNodeLeaf_t>(varcLeafBrushNodeLeaf_t, "cLeafBrushNodeLeaf_t"); // Size: 4
        EndianSwap(*varcLeafBrushNodeLeaf_t, EndianOperation::Decode);
    }
    
    if (varcLeafBrushNodeLeaf_t->brushes)
    {
        const auto zonePtrType = GetZonePointerType(varcLeafBrushNodeLeaf_t->brushes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcLeafBrushNodeLeaf_t->brushes = m_stream.Alloc<unsigned short>(2, &(varcLeafBrushNodeLeaf_t->brushes), "unsigned short");
            const auto arrayPointerCount = static_cast<size_t>(varcLeafBrushNode_s->leafBrushCount);
            m_stream.Load<unsigned short>(varcLeafBrushNodeLeaf_t->brushes, "unsigned short", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varcLeafBrushNodeLeaf_t->brushes[index]);
            }
        }
        else
        {
            varcLeafBrushNodeLeaf_t->brushes = m_stream.ConvertOffsetToPointerNative(varcLeafBrushNodeLeaf_t->brushes);
        }
    }
}

void Loader_clipMap_t::Load_CollisionPartition(const bool atStreamStart)
{
    assert(varCollisionPartition != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<CollisionPartition>(varCollisionPartition, "CollisionPartition"); // Size: 20
        EndianSwap(*varCollisionPartition, EndianOperation::Decode);
    }
    
    if (varCollisionPartition->borders)
    {
        const auto zonePtrType = GetZonePointerType(varCollisionPartition->borders);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varCollisionPartition->borders = m_stream.Alloc<CollisionBorder>(4, &(varCollisionPartition->borders), "CollisionBorder");
            m_stream.Load<CollisionBorder>(varCollisionPartition->borders, "CollisionBorder");
            EndianSwap(*varCollisionPartition->borders, EndianOperation::Decode);
        }
        else
        {
            varCollisionPartition->borders = m_stream.ConvertOffsetToPointerNative(varCollisionPartition->borders);
        }
    }
}

void Loader_clipMap_t::Load_cbrush_t(const bool atStreamStart)
{
    assert(varcbrush_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cbrush_t>(varcbrush_t, "cbrush_t"); // Size: 80
        EndianSwap(*varcbrush_t, EndianOperation::Decode);
    }
    
    if (varcbrush_t->sides)
    {
        const auto zonePtrType = GetZonePointerType(varcbrush_t->sides);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrush_t->sides = m_stream.Alloc<cbrushside_t>(4, &(varcbrush_t->sides), "cbrushside_t");
            varcbrushside_t = varcbrush_t->sides;
            Load_cbrushside_t(true);
        }
        else
        {
            varcbrush_t->sides = m_stream.ConvertOffsetToPointerNative(varcbrush_t->sides);
        }
    }
    
    if (varcbrush_t->baseAdjacentSide)
    {
        const auto zonePtrType = GetZonePointerType(varcbrush_t->baseAdjacentSide);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrush_t->baseAdjacentSide = m_stream.Alloc<unsigned char>(1, &(varcbrush_t->baseAdjacentSide), "unsigned char");
            m_stream.Load<unsigned char>(varcbrush_t->baseAdjacentSide, "unsigned char");
        }
        else
        {
            varcbrush_t->baseAdjacentSide = m_stream.ConvertOffsetToPointerNative(varcbrush_t->baseAdjacentSide);
        }
    }
    
    if (varcbrush_t->verts)
    {
        const auto zonePtrType = GetZonePointerType(varcbrush_t->verts);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrush_t->verts = m_stream.Alloc<float[3]>(4, &(varcbrush_t->verts), "float[3]");
            m_stream.Load<float[3]>(varcbrush_t->verts, "float[3]");
            EndianSwap(*varcbrush_t->verts);
        }
        else
        {
            varcbrush_t->verts = m_stream.ConvertOffsetToPointerNative(varcbrush_t->verts);
        }
    }
}

void Loader_clipMap_t::Load_DynEntityDef(const bool atStreamStart)
{
    assert(varDynEntityDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DynEntityDef>(varDynEntityDef, "DynEntityDef"); // Size: 84
        EndianSwap(*varDynEntityDef, EndianOperation::Decode);
    }
    
    if (varDynEntityDef->xModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varDynEntityDef->xModel);
    }
    
    if (varDynEntityDef->destroyFx)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varDynEntityDef->destroyFx);
    }
    
    if (varDynEntityDef->destroyPieces)
    {
        const auto zonePtrType = GetZonePointerType(varDynEntityDef->destroyPieces);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varDynEntityDef->destroyPieces = m_stream.Alloc<XModelPieces>(4, &(varDynEntityDef->destroyPieces), "XModelPieces");
            varXModelPieces = varDynEntityDef->destroyPieces;
            Load_XModelPieces(true);
        }
        else
        {
            varDynEntityDef->destroyPieces = m_stream.ConvertOffsetToPointerNative(varDynEntityDef->destroyPieces);
        }
    }
    
    if (varDynEntityDef->physPreset)
    {
        Loader_PhysPreset loader(m_zone, m_stream);
        loader.Load(&varDynEntityDef->physPreset);
    }
}

void Loader_clipMap_t::Load_XModelPieces(const bool atStreamStart)
{
    assert(varXModelPieces != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelPieces>(varXModelPieces, "XModelPieces"); // Size: 12
        EndianSwap(*varXModelPieces, EndianOperation::Decode);
    }
    
    varXString = &varXModelPieces->name;
    LoadXString(false);
    
    if (varXModelPieces->pieces)
    {
        varXModelPieces->pieces = m_stream.Alloc<XModelPiece>(4, &(varXModelPieces->pieces), "XModelPiece");
        const auto arrayPointerCount = static_cast<size_t>(varXModelPieces->numpieces);
        varXModelPiece = varXModelPieces->pieces;
        LoadArray_XModelPiece(true, arrayPointerCount);
    }
}

void Loader_clipMap_t::Load_XModelPiece(const bool atStreamStart)
{
    assert(varXModelPiece != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelPiece>(varXModelPiece, "XModelPiece"); // Size: 16
        EndianSwap(*varXModelPiece, EndianOperation::Decode);
    }
    
    if (varXModelPiece->model)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varXModelPiece->model);
    }
}

void Loader_clipMap_t::Load_PhysConstraint(const bool atStreamStart)
{
    assert(varPhysConstraint != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysConstraint>(varPhysConstraint, "PhysConstraint"); // Size: 152
        EndianSwap(*varPhysConstraint, EndianOperation::Decode);
    }
    
    varXString = &varPhysConstraint->target_bone1;
    LoadXString(false);
    
    varXString = &varPhysConstraint->target_bone2;
    LoadXString(false);
    
    if (varPhysConstraint->material)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varPhysConstraint->material);
    }
}

void Loader_clipMap_t::Load_clipMap_t(const bool atStreamStart)
{
    assert(varclipMap_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<clipMap_t>(varclipMap_t, "clipMap_t"); // Size: 332
        EndianSwap(*varclipMap_t, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varclipMap_t->name;
    LoadXString(false);
    
    if (varclipMap_t->planes)
    {
        const auto zonePtrType = GetZonePointerType(varclipMap_t->planes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varclipMap_t->planes = m_stream.Alloc<cplane_s>(4, &(varclipMap_t->planes), "cplane_s");
            const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->planeCount);
            m_stream.Load<cplane_s>(varclipMap_t->planes, "cplane_s", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varclipMap_t->planes[index], EndianOperation::Decode);
            }
        }
        else
        {
            varclipMap_t->planes = m_stream.ConvertOffsetToPointerNative(varclipMap_t->planes);
        }
    }
    
    if (varclipMap_t->staticModelList)
    {
        varclipMap_t->staticModelList = m_stream.Alloc<cStaticModel_s>(4, &(varclipMap_t->staticModelList), "cStaticModel_s");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numStaticModels);
        varcStaticModel_s = varclipMap_t->staticModelList;
        LoadArray_cStaticModel_s(true, arrayPointerCount);
    }
    
    if (varclipMap_t->materials)
    {
        varclipMap_t->materials = m_stream.Alloc<dmaterial_t>(4, &(varclipMap_t->materials), "dmaterial_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numMaterials);
        m_stream.Load<dmaterial_t>(varclipMap_t->materials, "dmaterial_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->materials[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->brushsides)
    {
        varclipMap_t->brushsides = m_stream.Alloc<cbrushside_t>(4, &(varclipMap_t->brushsides), "cbrushside_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numBrushSides);
        varcbrushside_t = varclipMap_t->brushsides;
        LoadArray_cbrushside_t(true, arrayPointerCount);
    }
    
    if (varclipMap_t->brushEdges)
    {
        const auto zonePtrType = GetZonePointerType(varclipMap_t->brushEdges);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varclipMap_t->brushEdges = m_stream.Alloc<unsigned char>(1, &(varclipMap_t->brushEdges), "unsigned char");
            const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numBrushEdges);
            m_stream.Load<unsigned char>(varclipMap_t->brushEdges, "unsigned char", arrayPointerCount);
        }
        else
        {
            varclipMap_t->brushEdges = m_stream.ConvertOffsetToPointerNative(varclipMap_t->brushEdges);
        }
    }
    
    if (varclipMap_t->nodes)
    {
        varclipMap_t->nodes = m_stream.Alloc<cNode_t>(4, &(varclipMap_t->nodes), "cNode_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numNodes);
        varcNode_t = varclipMap_t->nodes;
        LoadArray_cNode_t(true, arrayPointerCount);
    }
    
    if (varclipMap_t->leafs)
    {
        varclipMap_t->leafs = m_stream.Alloc<cLeaf_t>(4, &(varclipMap_t->leafs), "cLeaf_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numLeafs);
        m_stream.Load<cLeaf_t>(varclipMap_t->leafs, "cLeaf_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->leafs[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->leafbrushes)
    {
        varclipMap_t->leafbrushes = m_stream.Alloc<unsigned short>(2, &(varclipMap_t->leafbrushes), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numLeafBrushes);
        m_stream.Load<unsigned short>(varclipMap_t->leafbrushes, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->leafbrushes[index]);
        }
    }
    
    if (varclipMap_t->leafbrushNodes)
    {
        varclipMap_t->leafbrushNodes = m_stream.Alloc<cLeafBrushNode_s>(4, &(varclipMap_t->leafbrushNodes), "cLeafBrushNode_s");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->leafbrushNodesCount);
        varcLeafBrushNode_s = varclipMap_t->leafbrushNodes;
        LoadArray_cLeafBrushNode_s(true, arrayPointerCount);
    }
    
    if (varclipMap_t->leafsurfaces)
    {
        varclipMap_t->leafsurfaces = m_stream.Alloc<unsigned int>(4, &(varclipMap_t->leafsurfaces), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numLeafSurfaces);
        m_stream.Load<unsigned int>(varclipMap_t->leafsurfaces, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->leafsurfaces[index]);
        }
    }
    
    if (varclipMap_t->verts)
    {
        varclipMap_t->verts = m_stream.Alloc<float[3]>(4, &(varclipMap_t->verts), "float[3]");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->vertCount);
        m_stream.Load<float[3]>(varclipMap_t->verts, "float[3]", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->verts[index]);
        }
    }
    
    if (varclipMap_t->brushVerts)
    {
        varclipMap_t->brushVerts = m_stream.Alloc<float[3]>(4, &(varclipMap_t->brushVerts), "float[3]");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numBrushVerts);
        m_stream.Load<float[3]>(varclipMap_t->brushVerts, "float[3]", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->brushVerts[index]);
        }
    }
    
    if (varclipMap_t->uinds)
    {
        varclipMap_t->uinds = m_stream.Alloc<unsigned short>(2, &(varclipMap_t->uinds), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->nuinds);
        m_stream.Load<unsigned short>(varclipMap_t->uinds, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->uinds[index]);
        }
    }
    
    if (varclipMap_t->triIndices)
    {
        varclipMap_t->triIndices = m_stream.Alloc<unsigned short>(2, &(varclipMap_t->triIndices), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(3 * varclipMap_t->triCount);
        m_stream.Load<unsigned short>(varclipMap_t->triIndices, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->triIndices[index]);
        }
    }
    
    if (varclipMap_t->triEdgeIsWalkable)
    {
        varclipMap_t->triEdgeIsWalkable = m_stream.Alloc<unsigned char>(1, &(varclipMap_t->triEdgeIsWalkable), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>((3 * varclipMap_t->triCount + 31) / 32 * 4);
        m_stream.Load<unsigned char>(varclipMap_t->triEdgeIsWalkable, "unsigned char", arrayPointerCount);
    }
    
    if (varclipMap_t->borders)
    {
        varclipMap_t->borders = m_stream.Alloc<CollisionBorder>(4, &(varclipMap_t->borders), "CollisionBorder");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->borderCount);
        m_stream.Load<CollisionBorder>(varclipMap_t->borders, "CollisionBorder", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->borders[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->partitions)
    {
        varclipMap_t->partitions = m_stream.Alloc<CollisionPartition>(4, &(varclipMap_t->partitions), "CollisionPartition");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->partitionCount);
        varCollisionPartition = varclipMap_t->partitions;
        LoadArray_CollisionPartition(true, arrayPointerCount);
    }
    
    if (varclipMap_t->aabbTrees)
    {
        varclipMap_t->aabbTrees = m_stream.Alloc<CollisionAabbTree>(16, &(varclipMap_t->aabbTrees), "CollisionAabbTree");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->aabbTreeCount);
        m_stream.Load<CollisionAabbTree>(varclipMap_t->aabbTrees, "CollisionAabbTree", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->aabbTrees[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->cmodels)
    {
        varclipMap_t->cmodels = m_stream.Alloc<cmodel_t>(4, &(varclipMap_t->cmodels), "cmodel_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numSubModels);
        m_stream.Load<cmodel_t>(varclipMap_t->cmodels, "cmodel_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->cmodels[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->brushes)
    {
        varclipMap_t->brushes = m_stream.Alloc<cbrush_t>(16, &(varclipMap_t->brushes), "cbrush_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numBrushes);
        varcbrush_t = varclipMap_t->brushes;
        LoadArray_cbrush_t(true, arrayPointerCount);
    }
    
    if (varclipMap_t->visibility)
    {
        varclipMap_t->visibility = m_stream.Alloc<unsigned char>(1, &(varclipMap_t->visibility), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numClusters * varclipMap_t->clusterBytes);
        m_stream.Load<unsigned char>(varclipMap_t->visibility, "unsigned char", arrayPointerCount);
    }
    
    if (varclipMap_t->mapEnts)
    {
        Loader_MapEnts loader(m_zone, m_stream);
        loader.Load(&varclipMap_t->mapEnts);
    }
    
    if (varclipMap_t->box_brush)
    {
        const auto zonePtrType = GetZonePointerType(varclipMap_t->box_brush);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varclipMap_t->box_brush = m_stream.Alloc<cbrush_t>(16, &(varclipMap_t->box_brush), "cbrush_t");
            varcbrush_t = varclipMap_t->box_brush;
            Load_cbrush_t(true);
        }
        else
        {
            varclipMap_t->box_brush = m_stream.ConvertOffsetToPointerNative(varclipMap_t->box_brush);
        }
    }
    
    if (varclipMap_t->dynEntDefList[0])
    {
        varclipMap_t->dynEntDefList[0] = m_stream.Alloc<DynEntityDef>(4, &(varclipMap_t->dynEntDefList[0]), "DynEntityDef");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[0]);
        varDynEntityDef = varclipMap_t->dynEntDefList[0];
        LoadArray_DynEntityDef(true, arrayPointerCount);
    }
    
    if (varclipMap_t->dynEntDefList[1])
    {
        varclipMap_t->dynEntDefList[1] = m_stream.Alloc<DynEntityDef>(4, &(varclipMap_t->dynEntDefList[1]), "DynEntityDef");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        varDynEntityDef = varclipMap_t->dynEntDefList[1];
        LoadArray_DynEntityDef(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntPoseList[0])
    {
        varclipMap_t->dynEntPoseList[0] = m_stream.Alloc<DynEntityPose>(4, &(varclipMap_t->dynEntPoseList[0]), "DynEntityPose");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[0]);
        m_stream.Load<DynEntityPose>(varclipMap_t->dynEntPoseList[0], "DynEntityPose", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntPoseList[0][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntPoseList[1])
    {
        varclipMap_t->dynEntPoseList[1] = m_stream.Alloc<DynEntityPose>(4, &(varclipMap_t->dynEntPoseList[1]), "DynEntityPose");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        m_stream.Load<DynEntityPose>(varclipMap_t->dynEntPoseList[1], "DynEntityPose", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntPoseList[1][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntClientList[0])
    {
        varclipMap_t->dynEntClientList[0] = m_stream.Alloc<DynEntityClient>(4, &(varclipMap_t->dynEntClientList[0]), "DynEntityClient");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[0]);
        m_stream.Load<DynEntityClient>(varclipMap_t->dynEntClientList[0], "DynEntityClient", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntClientList[0][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntClientList[1])
    {
        varclipMap_t->dynEntClientList[1] = m_stream.Alloc<DynEntityClient>(4, &(varclipMap_t->dynEntClientList[1]), "DynEntityClient");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        m_stream.Load<DynEntityClient>(varclipMap_t->dynEntClientList[1], "DynEntityClient", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntClientList[1][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntServerList[0])
    {
        varclipMap_t->dynEntServerList[0] = m_stream.Alloc<DynEntityServer>(4, &(varclipMap_t->dynEntServerList[0]), "DynEntityServer");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[2]);
        m_stream.Load<DynEntityServer>(varclipMap_t->dynEntServerList[0], "DynEntityServer", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntServerList[0][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntServerList[1])
    {
        varclipMap_t->dynEntServerList[1] = m_stream.Alloc<DynEntityServer>(4, &(varclipMap_t->dynEntServerList[1]), "DynEntityServer");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[3]);
        m_stream.Load<DynEntityServer>(varclipMap_t->dynEntServerList[1], "DynEntityServer", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntServerList[1][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[0])
    {
        varclipMap_t->dynEntCollList[0] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[0]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[0]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[0], "DynEntityColl", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntCollList[0][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[1])
    {
        varclipMap_t->dynEntCollList[1] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[1]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[1], "DynEntityColl", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntCollList[1][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[2])
    {
        varclipMap_t->dynEntCollList[2] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[2]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[2]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[2], "DynEntityColl", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntCollList[2][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[3])
    {
        varclipMap_t->dynEntCollList[3] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[3]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[3]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[3], "DynEntityColl", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->dynEntCollList[3][index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varclipMap_t->constraints)
    {
        varclipMap_t->constraints = m_stream.Alloc<PhysConstraint>(4, &(varclipMap_t->constraints), "PhysConstraint");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->num_constraints);
        varPhysConstraint = varclipMap_t->constraints;
        LoadArray_PhysConstraint(true, arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_clipMap_t::LoadPtr_clipMap_t(const bool atStreamStart)
{
    assert(varclipMap_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<clipMap_t*>(varclipMap_tPtr, "clipMap_t*");
        EndianSwap(*varclipMap_tPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varclipMap_tPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varclipMap_tPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varclipMap_tPtr = m_stream.Alloc<clipMap_t>(4, &(*varclipMap_tPtr), "clipMap_t");
            
            clipMap_t** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<clipMap_t>();
            
            varclipMap_t = *varclipMap_tPtr;
            Load_clipMap_t(true);
            
            LoadAsset_clipMap_t(varclipMap_tPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varclipMap_tPtr;
        }
        else
        {
            *varclipMap_tPtr = m_stream.ConvertOffsetToAliasNative(*varclipMap_tPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_clipMap_t::LoadAsset_clipMap_t(clipMap_t** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetClipMapPvs>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_ComWorld::Loader_ComWorld(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetComWorld::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varComWorld = nullptr;
    varComWorldPtr = nullptr;
    
    varComPrimaryLight = nullptr;
    varComBurnableCell = nullptr;
}

XAssetInfo<ComWorld>* Loader_ComWorld::Load(ComWorld** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varComWorldPtr = pAsset;
    LoadPtr_ComWorld(false);
    

    
    return m_asset_info;
}

void Loader_ComWorld::LoadArray_ComPrimaryLight(const bool atStreamStart, const size_t count)
{
    assert(varComPrimaryLight != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ComPrimaryLight>(varComPrimaryLight, "ComPrimaryLight", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varComPrimaryLight[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varComPrimaryLight;
    for (size_t index = 0; index < count; index++)
    {
        varComPrimaryLight = var;
        Load_ComPrimaryLight(false);
        var++;
    }
}

void Loader_ComWorld::LoadArray_ComBurnableCell(const bool atStreamStart, const size_t count)
{
    assert(varComBurnableCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ComBurnableCell>(varComBurnableCell, "ComBurnableCell", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varComBurnableCell[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varComBurnableCell;
    for (size_t index = 0; index < count; index++)
    {
        varComBurnableCell = var;
        Load_ComBurnableCell(false);
        var++;
    }
}

void Loader_ComWorld::Load_ComPrimaryLight(const bool atStreamStart)
{
    assert(varComPrimaryLight != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ComPrimaryLight>(varComPrimaryLight, "ComPrimaryLight"); // Size: 72
        EndianSwap(*varComPrimaryLight, EndianOperation::Decode);
    }
    
    varXString = &varComPrimaryLight->defName;
    LoadXString(false);
}

void Loader_ComWorld::Load_ComBurnableCell(const bool atStreamStart)
{
    assert(varComBurnableCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ComBurnableCell>(varComBurnableCell, "ComBurnableCell"); // Size: 12
        EndianSwap(*varComBurnableCell, EndianOperation::Decode);
    }
    
    if (varComBurnableCell->data)
    {
        varComBurnableCell->data = m_stream.Alloc<ComBurnableSample>(1, &(varComBurnableCell->data), "ComBurnableSample");
        const auto arrayPointerCount = static_cast<size_t>(32);
        m_stream.Load<ComBurnableSample>(varComBurnableCell->data, "ComBurnableSample", arrayPointerCount);
    }
}

void Loader_ComWorld::Load_ComWorld(const bool atStreamStart)
{
    assert(varComWorld != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ComWorld>(varComWorld, "ComWorld"); // Size: 64
        EndianSwap(*varComWorld, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varComWorld->name;
    LoadXString(false);
    
    if (varComWorld->primaryLights)
    {
        varComWorld->primaryLights = m_stream.Alloc<ComPrimaryLight>(4, &(varComWorld->primaryLights), "ComPrimaryLight");
        const auto arrayPointerCount = static_cast<size_t>(varComWorld->primaryLightCount);
        varComPrimaryLight = varComWorld->primaryLights;
        LoadArray_ComPrimaryLight(true, arrayPointerCount);
    }
    
    if (varComWorld->waterCells)
    {
        varComWorld->waterCells = m_stream.Alloc<ComWaterCell>(4, &(varComWorld->waterCells), "ComWaterCell");
        const auto arrayPointerCount = static_cast<size_t>(varComWorld->numWaterCells);
        m_stream.Load<ComWaterCell>(varComWorld->waterCells, "ComWaterCell", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varComWorld->waterCells[index], EndianOperation::Decode);
        }
    }
    
    if (varComWorld->burnableCells)
    {
        varComWorld->burnableCells = m_stream.Alloc<ComBurnableCell>(4, &(varComWorld->burnableCells), "ComBurnableCell");
        const auto arrayPointerCount = static_cast<size_t>(varComWorld->numBurnableCells);
        varComBurnableCell = varComWorld->burnableCells;
        LoadArray_ComBurnableCell(true, arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_ComWorld::LoadPtr_ComWorld(const bool atStreamStart)
{
    assert(varComWorldPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ComWorld*>(varComWorldPtr, "ComWorld*");
        EndianSwap(*varComWorldPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varComWorldPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varComWorldPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varComWorldPtr = m_stream.Alloc<ComWorld>(4, &(*varComWorldPtr), "ComWorld");
            
            ComWorld** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<ComWorld>();
            
            varComWorld = *varComWorldPtr;
            Load_ComWorld(true);
            
            LoadAsset_ComWorld(varComWorldPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varComWorldPtr;
        }
        else
        {
            *varComWorldPtr = m_stream.ConvertOffsetToAliasNative(*varComWorldPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_ComWorld::LoadAsset_ComWorld(ComWorld** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetComWorld>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:








using namespace T4Xenon;

Loader_DestructibleDef::Loader_DestructibleDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetDestructibleDef::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varDestructibleDef = nullptr;
    varDestructibleDefPtr = nullptr;
    
    varDestructiblePiece = nullptr;
    varDestructibleModel = nullptr;
    varsnd_alias_list_name = nullptr;
    varXModelPtr = nullptr;
}

XAssetInfo<DestructibleDef>* Loader_DestructibleDef::Load(DestructibleDef** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varDestructibleDefPtr = pAsset;
    LoadPtr_DestructibleDef(false);
    

    
    return m_asset_info;
}

void Loader_DestructibleDef::LoadPtrArray_XModel(const bool atStreamStart, const size_t count)
{
    assert(varXModelPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModel*>(varXModelPtr, "XModel*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varXModelPtr[index]);
        }
    }
    
    XModel** var = varXModelPtr;
    for (size_t index = 0; index < count; index++)
    {
        varXModelPtr = var;
        if (*varXModelPtr)
        {
            Loader_XModel loader(m_zone, m_stream);
            loader.Load(varXModelPtr);
        }
        
        var++;
    }
}

void Loader_DestructibleDef::LoadArray_DestructiblePiece(const bool atStreamStart, const size_t count)
{
    assert(varDestructiblePiece != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructiblePiece>(varDestructiblePiece, "DestructiblePiece", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varDestructiblePiece[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varDestructiblePiece;
    for (size_t index = 0; index < count; index++)
    {
        varDestructiblePiece = var;
        Load_DestructiblePiece(false);
        var++;
    }
}

void Loader_DestructibleDef::LoadArray_DestructibleModel(const bool atStreamStart, const size_t count)
{
    assert(varDestructibleModel != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleModel>(varDestructibleModel, "DestructibleModel", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varDestructibleModel[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varDestructibleModel;
    for (size_t index = 0; index < count; index++)
    {
        varDestructibleModel = var;
        Load_DestructibleModel(false);
        var++;
    }
}

void Loader_DestructibleDef::Load_DestructiblePiece(const bool atStreamStart)
{
    assert(varDestructiblePiece != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructiblePiece>(varDestructiblePiece, "DestructiblePiece"); // Size: 248
        EndianSwap(*varDestructiblePiece, EndianOperation::Decode);
    }
    
    varDestructibleModel = varDestructiblePiece->dmodels;
    LoadArray_DestructibleModel(false, 5);
    
    varXString = &varDestructiblePiece->attachBone;
    LoadXString(false);
    
    if (varDestructiblePiece->physConstraints)
    {
        Loader_PhysConstraints loader(m_zone, m_stream);
        loader.Load(&varDestructiblePiece->physConstraints);
    }
    
    if (varDestructiblePiece->damageSound)
    {
        const auto zonePtrType = GetZonePointerType(varDestructiblePiece->damageSound);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varDestructiblePiece->damageSound = m_stream.Alloc<snd_alias_list_name>(4, &(varDestructiblePiece->damageSound), "snd_alias_list_name");
            varsnd_alias_list_name = varDestructiblePiece->damageSound;
            Load_snd_alias_list_name(true);
        }
        else
        {
            varDestructiblePiece->damageSound = m_stream.ConvertOffsetToPointerNative(varDestructiblePiece->damageSound);
        }
    }
    
    if (varDestructiblePiece->burnEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varDestructiblePiece->burnEffect);
    }
    
    if (varDestructiblePiece->burnSound)
    {
        const auto zonePtrType = GetZonePointerType(varDestructiblePiece->burnSound);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varDestructiblePiece->burnSound = m_stream.Alloc<snd_alias_list_name>(4, &(varDestructiblePiece->burnSound), "snd_alias_list_name");
            varsnd_alias_list_name = varDestructiblePiece->burnSound;
            Load_snd_alias_list_name(true);
        }
        else
        {
            varDestructiblePiece->burnSound = m_stream.ConvertOffsetToPointerNative(varDestructiblePiece->burnSound);
        }
    }
}

void Loader_DestructibleDef::Load_DestructibleModel(const bool atStreamStart)
{
    assert(varDestructibleModel != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleModel>(varDestructibleModel, "DestructibleModel"); // Size: 40
        EndianSwap(*varDestructibleModel, EndianOperation::Decode);
    }
    
    if (varDestructibleModel->model)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varDestructibleModel->model);
    }
    
    if (varDestructibleModel->breakEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varDestructibleModel->breakEffect);
    }
    
    if (varDestructibleModel->breakSound)
    {
        const auto zonePtrType = GetZonePointerType(varDestructibleModel->breakSound);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varDestructibleModel->breakSound = m_stream.Alloc<snd_alias_list_name>(4, &(varDestructibleModel->breakSound), "snd_alias_list_name");
            varsnd_alias_list_name = varDestructibleModel->breakSound;
            Load_snd_alias_list_name(true);
        }
        else
        {
            varDestructibleModel->breakSound = m_stream.ConvertOffsetToPointerNative(varDestructibleModel->breakSound);
        }
    }
    
    varXString = &varDestructibleModel->breakNotify;
    LoadXString(false);
    
    varXString = &varDestructibleModel->loopSound;
    LoadXString(false);
    
    varXModelPtr = varDestructibleModel->spawnModel;
    LoadPtrArray_XModel(false, 3);
}

void Loader_DestructibleDef::Load_snd_alias_list_name(const bool atStreamStart)
{
    assert(varsnd_alias_list_name != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_list_name>(varsnd_alias_list_name, "snd_alias_list_name"); // Size: 4
        EndianSwap(*varsnd_alias_list_name, EndianOperation::Decode);
    }
    
    varXString = &varsnd_alias_list_name->soundName;
    LoadXString(false);
}

void Loader_DestructibleDef::Load_DestructibleDef(const bool atStreamStart)
{
    assert(varDestructibleDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleDef>(varDestructibleDef, "DestructibleDef"); // Size: 20
        EndianSwap(*varDestructibleDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varDestructibleDef->name;
    LoadXString(false);
    
    if (varDestructibleDef->baseModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varDestructibleDef->baseModel);
    }
    
    if (varDestructibleDef->pieces)
    {
        varDestructibleDef->pieces = m_stream.Alloc<DestructiblePiece>(4, &(varDestructibleDef->pieces), "DestructiblePiece");
        const auto arrayPointerCount = static_cast<size_t>(varDestructibleDef->numPieces);
        varDestructiblePiece = varDestructibleDef->pieces;
        LoadArray_DestructiblePiece(true, arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_DestructibleDef::LoadPtr_DestructibleDef(const bool atStreamStart)
{
    assert(varDestructibleDefPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleDef*>(varDestructibleDefPtr, "DestructibleDef*");
        EndianSwap(*varDestructibleDefPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varDestructibleDefPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varDestructibleDefPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varDestructibleDefPtr = m_stream.Alloc<DestructibleDef>(4, &(*varDestructibleDefPtr), "DestructibleDef");
            
            DestructibleDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<DestructibleDef>();
            
            varDestructibleDef = *varDestructibleDefPtr;
            Load_DestructibleDef(true);
            
            LoadAsset_DestructibleDef(varDestructibleDefPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varDestructibleDefPtr;
        }
        else
        {
            *varDestructibleDefPtr = m_stream.ConvertOffsetToAliasNative(*varDestructibleDefPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_DestructibleDef::LoadAsset_DestructibleDef(DestructibleDef** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetDestructibleDef>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_Font_s::Loader_Font_s(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetFont::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varFont_s = nullptr;
    varFont_sPtr = nullptr;
    
}

XAssetInfo<Font_s>* Loader_Font_s::Load(Font_s** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varFont_sPtr = pAsset;
    LoadPtr_Font_s(false);
    

    
    return m_asset_info;
}

void Loader_Font_s::Load_Font_s(const bool atStreamStart)
{
    assert(varFont_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Font_s>(varFont_s, "Font_s"); // Size: 24
        EndianSwap(*varFont_s, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varFont_s->fontName;
    LoadXString(false);
    
    if (varFont_s->material)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFont_s->material);
    }
    
    if (varFont_s->glowMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFont_s->glowMaterial);
    }
    
    if (varFont_s->glyphs)
    {
        const auto zonePtrType = GetZonePointerType(varFont_s->glyphs);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varFont_s->glyphs = m_stream.Alloc<Glyph>(4, &(varFont_s->glyphs), "Glyph");
            const auto arrayPointerCount = static_cast<size_t>(varFont_s->glyphCount);
            m_stream.Load<Glyph>(varFont_s->glyphs, "Glyph", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varFont_s->glyphs[index], EndianOperation::Decode);
            }
        }
        else
        {
            varFont_s->glyphs = m_stream.ConvertOffsetToPointerNative(varFont_s->glyphs);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_Font_s::LoadPtr_Font_s(const bool atStreamStart)
{
    assert(varFont_sPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Font_s*>(varFont_sPtr, "Font_s*");
        EndianSwap(*varFont_sPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varFont_sPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varFont_sPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varFont_sPtr = m_stream.Alloc<Font_s>(4, &(*varFont_sPtr), "Font_s");
            
            Font_s** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<Font_s>();
            
            varFont_s = *varFont_sPtr;
            Load_Font_s(true);
            
            LoadAsset_Font_s(varFont_sPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varFont_sPtr;
        }
        else
        {
            *varFont_sPtr = m_stream.ConvertOffsetToAliasNative(*varFont_sPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_Font_s::LoadAsset_Font_s(Font_s** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetFont>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:







using namespace T4Xenon;

Loader_FxEffectDef::Loader_FxEffectDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetFx::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varFxEffectDef = nullptr;
    varFxEffectDefPtr = nullptr;
    
    varFxElemDef = nullptr;
    varFxElemDefVisuals = nullptr;
    varFxElemMarkVisuals = nullptr;
    varFxElemVisuals = nullptr;
    varFxEffectDefRef = nullptr;
    varFxTrailDef = nullptr;
    varMaterialPtr = nullptr;
}

XAssetInfo<FxEffectDef>* Loader_FxEffectDef::Load(FxEffectDef** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varFxEffectDefPtr = pAsset;
    LoadPtr_FxEffectDef(false);
    

    
    return m_asset_info;
}

void Loader_FxEffectDef::LoadPtrArray_Material(const bool atStreamStart, const size_t count)
{
    assert(varMaterialPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Material*>(varMaterialPtr, "Material*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialPtr[index]);
        }
    }
    
    Material** var = varMaterialPtr;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialPtr = var;
        if (*varMaterialPtr)
        {
            Loader_Material loader(m_zone, m_stream);
            loader.Load(varMaterialPtr);
        }
        
        var++;
    }
}

void Loader_FxEffectDef::LoadArray_FxElemDef(const bool atStreamStart, const size_t count)
{
    assert(varFxElemDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemDef>(varFxElemDef, "FxElemDef", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varFxElemDef[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varFxElemDef;
    for (size_t index = 0; index < count; index++)
    {
        varFxElemDef = var;
        Load_FxElemDef(false);
        var++;
    }
}

void Loader_FxEffectDef::LoadArray_FxElemMarkVisuals(const bool atStreamStart, const size_t count)
{
    assert(varFxElemMarkVisuals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemMarkVisuals>(varFxElemMarkVisuals, "FxElemMarkVisuals", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varFxElemMarkVisuals[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varFxElemMarkVisuals;
    for (size_t index = 0; index < count; index++)
    {
        varFxElemMarkVisuals = var;
        Load_FxElemMarkVisuals(false);
        var++;
    }
}

void Loader_FxEffectDef::LoadArray_FxElemVisuals(const bool atStreamStart, const size_t count)
{
    assert(varFxElemVisuals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemVisuals>(varFxElemVisuals, "FxElemVisuals", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varFxElemVisuals[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varFxElemVisuals;
    for (size_t index = 0; index < count; index++)
    {
        varFxElemVisuals = var;
        Load_FxElemVisuals(false);
        var++;
    }
}

void Loader_FxEffectDef::Load_FxElemDef(const bool atStreamStart)
{
    assert(varFxElemDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemDef>(varFxElemDef, "FxElemDef"); // Size: 256
        EndianSwap(*varFxElemDef, EndianOperation::Decode);
    }
    
    if (varFxElemDef->velSamples)
    {
        varFxElemDef->velSamples = m_stream.Alloc<FxElemVelStateSample>(4, &(varFxElemDef->velSamples), "FxElemVelStateSample");
        const auto arrayPointerCount = static_cast<size_t>(varFxElemDef->velIntervalCount + 1);
        m_stream.Load<FxElemVelStateSample>(varFxElemDef->velSamples, "FxElemVelStateSample", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varFxElemDef->velSamples[index], EndianOperation::Decode);
        }
    }
    
    if (varFxElemDef->visSamples)
    {
        varFxElemDef->visSamples = m_stream.Alloc<FxElemVisStateSample>(4, &(varFxElemDef->visSamples), "FxElemVisStateSample");
        const auto arrayPointerCount = static_cast<size_t>(varFxElemDef->visStateIntervalCount + 1);
        m_stream.Load<FxElemVisStateSample>(varFxElemDef->visSamples, "FxElemVisStateSample", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varFxElemDef->visSamples[index], EndianOperation::Decode);
        }
    }
    
    varFxElemDefVisuals = &varFxElemDef->visuals;
    Load_FxElemDefVisuals(false);
    
    varFxEffectDefRef = &varFxElemDef->effectOnImpact;
    Load_FxEffectDefRef(false);
    
    varFxEffectDefRef = &varFxElemDef->effectOnDeath;
    Load_FxEffectDefRef(false);
    
    varFxEffectDefRef = &varFxElemDef->effectEmitted;
    Load_FxEffectDefRef(false);
    
    if (varFxElemDef->trailDef)
    {
        varFxElemDef->trailDef = m_stream.Alloc<FxTrailDef>(4, &(varFxElemDef->trailDef), "FxTrailDef");
        varFxTrailDef = varFxElemDef->trailDef;
        Load_FxTrailDef(true);
    }
}

void Loader_FxEffectDef::Load_FxElemDefVisuals(const bool atStreamStart)
{
    assert(varFxElemDefVisuals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemDefVisuals>(varFxElemDefVisuals, "FxElemDefVisuals"); // Size: 4
        EndianSwap(*varFxElemDefVisuals, EndianOperation::Decode);
    }
    
    if (varFxElemDef->elemType == FX_ELEM_TYPE_DECAL)
    {
        if (varFxElemDefVisuals->markArray)
        {
            varFxElemDefVisuals->markArray = m_stream.Alloc<FxElemMarkVisuals>(4, &(varFxElemDefVisuals->markArray), "FxElemMarkVisuals");
            const auto arrayPointerCount = static_cast<size_t>(varFxElemDef->visualCount);
            varFxElemMarkVisuals = varFxElemDefVisuals->markArray;
            LoadArray_FxElemMarkVisuals(true, arrayPointerCount);
        }
    }
    else if (varFxElemDef->visualCount > 1)
    {
        if (varFxElemDefVisuals->array)
        {
            varFxElemDefVisuals->array = m_stream.Alloc<FxElemVisuals>(4, &(varFxElemDefVisuals->array), "FxElemVisuals");
            const auto arrayPointerCount = static_cast<size_t>(varFxElemDef->visualCount);
            varFxElemVisuals = varFxElemDefVisuals->array;
            LoadArray_FxElemVisuals(true, arrayPointerCount);
        }
    }
    else
    {
        varFxElemVisuals = &varFxElemDefVisuals->instance;
        Load_FxElemVisuals(false);
    }
}

void Loader_FxEffectDef::Load_FxElemMarkVisuals(const bool atStreamStart)
{
    assert(varFxElemMarkVisuals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemMarkVisuals>(varFxElemMarkVisuals, "FxElemMarkVisuals"); // Size: 8
        EndianSwap(*varFxElemMarkVisuals, EndianOperation::Decode);
    }
    
    varMaterialPtr = varFxElemMarkVisuals->materials;
    LoadPtrArray_Material(false, 2);
}

void Loader_FxEffectDef::Load_FxElemVisuals(const bool atStreamStart)
{
    assert(varFxElemVisuals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemVisuals>(varFxElemVisuals, "FxElemVisuals"); // Size: 4
        EndianSwap(*varFxElemVisuals, EndianOperation::Decode);
    }
    
    if (varFxElemDef->elemType == FX_ELEM_TYPE_SPRITE_BILLBOARD || varFxElemDef->elemType == FX_ELEM_TYPE_SPRITE_ORIENTED || varFxElemDef->elemType == FX_ELEM_TYPE_TAIL || varFxElemDef->elemType == FX_ELEM_TYPE_LINE || varFxElemDef->elemType == FX_ELEM_TYPE_TRAIL || varFxElemDef->elemType == FX_ELEM_TYPE_CLOUD)
    {
        if (varFxElemVisuals->material)
        {
            Loader_Material loader(m_zone, m_stream);
            loader.Load(&varFxElemVisuals->material);
        }
    }
    else if (varFxElemDef->elemType == FX_ELEM_TYPE_MODEL)
    {
        if (varFxElemVisuals->model)
        {
            Loader_XModel loader(m_zone, m_stream);
            loader.Load(&varFxElemVisuals->model);
        }
    }
    else if (varFxElemDef->elemType == FX_ELEM_TYPE_RUNNER)
    {
        varFxEffectDefRef = &varFxElemVisuals->effectDef;
        Load_FxEffectDefRef(false);
    }
    else if (varFxElemDef->elemType == FX_ELEM_TYPE_SOUND)
    {
        varXString = &varFxElemVisuals->soundName;
        LoadXString(false);
    }
}

void Loader_FxEffectDef::Load_FxEffectDefRef(const bool atStreamStart)
{
    assert(varFxEffectDefRef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxEffectDefRef>(varFxEffectDefRef, "FxEffectDefRef"); // Size: 4
        EndianSwap(*varFxEffectDefRef, EndianOperation::Decode);
    }
    
    varXString = &varFxEffectDefRef->name;
    LoadXString(false);
}

void Loader_FxEffectDef::Load_FxTrailDef(const bool atStreamStart)
{
    assert(varFxTrailDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxTrailDef>(varFxTrailDef, "FxTrailDef"); // Size: 28
        EndianSwap(*varFxTrailDef, EndianOperation::Decode);
    }
    
    if (varFxTrailDef->verts)
    {
        varFxTrailDef->verts = m_stream.Alloc<FxTrailVertex>(4, &(varFxTrailDef->verts), "FxTrailVertex");
        const auto arrayPointerCount = static_cast<size_t>(varFxTrailDef->vertCount);
        m_stream.Load<FxTrailVertex>(varFxTrailDef->verts, "FxTrailVertex", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varFxTrailDef->verts[index], EndianOperation::Decode);
        }
    }
    
    if (varFxTrailDef->inds)
    {
        varFxTrailDef->inds = m_stream.Alloc<unsigned short>(2, &(varFxTrailDef->inds), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varFxTrailDef->indCount);
        m_stream.Load<unsigned short>(varFxTrailDef->inds, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varFxTrailDef->inds[index]);
        }
    }
}

void Loader_FxEffectDef::Load_FxEffectDef(const bool atStreamStart)
{
    assert(varFxEffectDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxEffectDef>(varFxEffectDef, "FxEffectDef"); // Size: 36
        EndianSwap(*varFxEffectDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varFxEffectDef->name;
    LoadXString(false);
    
    if (varFxEffectDef->elemDefs)
    {
        varFxEffectDef->elemDefs = m_stream.Alloc<FxElemDef>(4, &(varFxEffectDef->elemDefs), "FxElemDef");
        const auto arrayPointerCount = static_cast<size_t>(varFxEffectDef->elemDefCountEmission + varFxEffectDef->elemDefCountLooping + varFxEffectDef->elemDefCountOneShot);
        varFxElemDef = varFxEffectDef->elemDefs;
        LoadArray_FxElemDef(true, arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_FxEffectDef::LoadPtr_FxEffectDef(const bool atStreamStart)
{
    assert(varFxEffectDefPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxEffectDef*>(varFxEffectDefPtr, "FxEffectDef*");
        EndianSwap(*varFxEffectDefPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varFxEffectDefPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varFxEffectDefPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varFxEffectDefPtr = m_stream.Alloc<FxEffectDef>(4, &(*varFxEffectDefPtr), "FxEffectDef");
            
            FxEffectDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<FxEffectDef>();
            
            varFxEffectDef = *varFxEffectDefPtr;
            Load_FxEffectDef(true);
            
            LoadAsset_FxEffectDef(varFxEffectDefPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varFxEffectDefPtr;
        }
        else
        {
            *varFxEffectDefPtr = m_stream.ConvertOffsetToAliasNative(*varFxEffectDefPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_FxEffectDef::LoadAsset_FxEffectDef(FxEffectDef** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetFx>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_FxImpactTable::Loader_FxImpactTable(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetImpactFx::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varFxImpactTable = nullptr;
    varFxImpactTablePtr = nullptr;
    
    varFxImpactEntry = nullptr;
    varFxEffectDefPtr = nullptr;
}

XAssetInfo<FxImpactTable>* Loader_FxImpactTable::Load(FxImpactTable** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varFxImpactTablePtr = pAsset;
    LoadPtr_FxImpactTable(false);
    

    
    return m_asset_info;
}

void Loader_FxImpactTable::LoadPtrArray_FxEffectDef(const bool atStreamStart, const size_t count)
{
    assert(varFxEffectDefPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxEffectDef*>(varFxEffectDefPtr, "FxEffectDef*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varFxEffectDefPtr[index]);
        }
    }
    
    FxEffectDef** var = varFxEffectDefPtr;
    for (size_t index = 0; index < count; index++)
    {
        varFxEffectDefPtr = var;
        if (*varFxEffectDefPtr)
        {
            Loader_FxEffectDef loader(m_zone, m_stream);
            loader.Load(varFxEffectDefPtr);
        }
        
        var++;
    }
}

void Loader_FxImpactTable::LoadArray_FxImpactEntry(const bool atStreamStart, const size_t count)
{
    assert(varFxImpactEntry != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxImpactEntry>(varFxImpactEntry, "FxImpactEntry", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varFxImpactEntry[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varFxImpactEntry;
    for (size_t index = 0; index < count; index++)
    {
        varFxImpactEntry = var;
        Load_FxImpactEntry(false);
        var++;
    }
}

void Loader_FxImpactTable::Load_FxImpactEntry(const bool atStreamStart)
{
    assert(varFxImpactEntry != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxImpactEntry>(varFxImpactEntry, "FxImpactEntry"); // Size: 140
        EndianSwap(*varFxImpactEntry, EndianOperation::Decode);
    }
    
    varFxEffectDefPtr = varFxImpactEntry->nonflesh;
    LoadPtrArray_FxEffectDef(false, 31);
    
    varFxEffectDefPtr = varFxImpactEntry->flesh;
    LoadPtrArray_FxEffectDef(false, 4);
}

void Loader_FxImpactTable::Load_FxImpactTable(const bool atStreamStart)
{
    assert(varFxImpactTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxImpactTable>(varFxImpactTable, "FxImpactTable"); // Size: 8
        EndianSwap(*varFxImpactTable, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varFxImpactTable->name;
    LoadXString(false);
    
    if (varFxImpactTable->table)
    {
        varFxImpactTable->table = m_stream.Alloc<FxImpactEntry>(4, &(varFxImpactTable->table), "FxImpactEntry");
        const auto arrayPointerCount = static_cast<size_t>(16);
        varFxImpactEntry = varFxImpactTable->table;
        LoadArray_FxImpactEntry(true, arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_FxImpactTable::LoadPtr_FxImpactTable(const bool atStreamStart)
{
    assert(varFxImpactTablePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxImpactTable*>(varFxImpactTablePtr, "FxImpactTable*");
        EndianSwap(*varFxImpactTablePtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varFxImpactTablePtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varFxImpactTablePtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varFxImpactTablePtr = m_stream.Alloc<FxImpactTable>(4, &(*varFxImpactTablePtr), "FxImpactTable");
            
            FxImpactTable** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<FxImpactTable>();
            
            varFxImpactTable = *varFxImpactTablePtr;
            Load_FxImpactTable(true);
            
            LoadAsset_FxImpactTable(varFxImpactTablePtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varFxImpactTablePtr;
        }
        else
        {
            *varFxImpactTablePtr = m_stream.ConvertOffsetToAliasNative(*varFxImpactTablePtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_FxImpactTable::LoadAsset_FxImpactTable(FxImpactTable** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetImpactFx>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_GameWorldMp::Loader_GameWorldMp(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetGameWorldMp::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGameWorldMp = nullptr;
    varGameWorldMpPtr = nullptr;
    
    varPathData = nullptr;
    varpathnode_t = nullptr;
    varpathnode_constant_t = nullptr;
    varpathnode_tree_t = nullptr;
    varpathnode_tree_info_t = nullptr;
    varpathnode_tree_nodes_t = nullptr;
    varpathnode_tree_tPtr = nullptr;
}

XAssetInfo<GameWorldMp>* Loader_GameWorldMp::Load(GameWorldMp** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varGameWorldMpPtr = pAsset;
    LoadPtr_GameWorldMp(false);
    

    
    return m_asset_info;
}

void Loader_GameWorldMp::LoadPtrArray_pathnode_tree_t(const bool atStreamStart, const size_t count)
{
    assert(varpathnode_tree_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t*>(varpathnode_tree_tPtr, "pathnode_tree_t*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varpathnode_tree_tPtr[index]);
        }
    }
    
    pathnode_tree_t** var = varpathnode_tree_tPtr;
    for (size_t index = 0; index < count; index++)
    {
        varpathnode_tree_tPtr = var;
        if (*varpathnode_tree_tPtr)
        {
            const auto zonePtrType = GetZonePointerType(*varpathnode_tree_tPtr);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                *varpathnode_tree_tPtr = m_stream.Alloc<pathnode_tree_t>(4, &(*varpathnode_tree_tPtr), "pathnode_tree_t");
                varpathnode_tree_t = *varpathnode_tree_tPtr;
                Load_pathnode_tree_t(true);
            }
            else
            {
                *varpathnode_tree_tPtr = m_stream.ConvertOffsetToPointerNative(*varpathnode_tree_tPtr);
            }
        }
        
        var++;
    }
}

void Loader_GameWorldMp::LoadArray_pathnode_t(const bool atStreamStart, const size_t count)
{
    assert(varpathnode_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_t>(varpathnode_t, "pathnode_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varpathnode_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varpathnode_t;
    for (size_t index = 0; index < count; index++)
    {
        varpathnode_t = var;
        Load_pathnode_t(false);
        var++;
    }
}

void Loader_GameWorldMp::LoadArray_pathnode_tree_t(const bool atStreamStart, const size_t count)
{
    assert(varpathnode_tree_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t>(varpathnode_tree_t, "pathnode_tree_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varpathnode_tree_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varpathnode_tree_t;
    for (size_t index = 0; index < count; index++)
    {
        varpathnode_tree_t = var;
        Load_pathnode_tree_t(false);
        var++;
    }
}

void Loader_GameWorldMp::Load_PathData(const bool atStreamStart)
{
    assert(varPathData != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PathData>(varPathData, "PathData"); // Size: 40
        EndianSwap(*varPathData, EndianOperation::Decode);
    }
    
    if (varPathData->nodes)
    {
        varPathData->nodes = m_stream.Alloc<pathnode_t>(4, &(varPathData->nodes), "pathnode_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        varpathnode_t = varPathData->nodes;
        LoadArray_pathnode_t(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varPathData->basenodes)
    {
        varPathData->basenodes = m_stream.Alloc<pathbasenode_t>(4, &(varPathData->basenodes), "pathbasenode_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<pathbasenode_t>(varPathData->basenodes, "pathbasenode_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->basenodes[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varPathData->chainNodeForNode)
    {
        varPathData->chainNodeForNode = m_stream.Alloc<unsigned short>(2, &(varPathData->chainNodeForNode), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<unsigned short>(varPathData->chainNodeForNode, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->chainNodeForNode[index]);
        }
    }
    
    if (varPathData->nodeForChainNode)
    {
        varPathData->nodeForChainNode = m_stream.Alloc<unsigned short>(2, &(varPathData->nodeForChainNode), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<unsigned short>(varPathData->nodeForChainNode, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->nodeForChainNode[index]);
        }
    }
    
    if (varPathData->pathVis)
    {
        varPathData->pathVis = m_stream.Alloc<unsigned char>(1, &(varPathData->pathVis), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->visBytes);
        m_stream.Load<unsigned char>(varPathData->pathVis, "unsigned char", arrayPointerCount);
    }
    
    if (varPathData->nodeTree)
    {
        varPathData->nodeTree = m_stream.Alloc<pathnode_tree_t>(4, &(varPathData->nodeTree), "pathnode_tree_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeTreeCount);
        varpathnode_tree_t = varPathData->nodeTree;
        LoadArray_pathnode_tree_t(true, arrayPointerCount);
    }
}

void Loader_GameWorldMp::Load_pathnode_t(const bool atStreamStart)
{
    assert(varpathnode_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_t>(varpathnode_t, "pathnode_t"); // Size: 128
        EndianSwap(*varpathnode_t, EndianOperation::Decode);
    }
    
    varpathnode_constant_t = &varpathnode_t->constant;
    Load_pathnode_constant_t(false);
}

void Loader_GameWorldMp::Load_pathnode_constant_t(const bool atStreamStart)
{
    assert(varpathnode_constant_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_constant_t>(varpathnode_constant_t, "pathnode_constant_t"); // Size: 68
        EndianSwap(*varpathnode_constant_t, EndianOperation::Decode);
    }
    
    if (varpathnode_constant_t->Links)
    {
        varpathnode_constant_t->Links = m_stream.Alloc<pathlink_s>(4, &(varpathnode_constant_t->Links), "pathlink_s");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_constant_t->totalLinkCount);
        m_stream.Load<pathlink_s>(varpathnode_constant_t->Links, "pathlink_s", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varpathnode_constant_t->Links[index], EndianOperation::Decode);
        }
    }
}

void Loader_GameWorldMp::Load_pathnode_tree_t(const bool atStreamStart)
{
    assert(varpathnode_tree_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t>(varpathnode_tree_t, "pathnode_tree_t"); // Size: 16
        EndianSwap(*varpathnode_tree_t, EndianOperation::Decode);
    }
    
    varpathnode_tree_info_t = &varpathnode_tree_t->u;
    Load_pathnode_tree_info_t(false);
}

void Loader_GameWorldMp::Load_pathnode_tree_info_t(const bool atStreamStart)
{
    assert(varpathnode_tree_info_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_info_t>(varpathnode_tree_info_t, "pathnode_tree_info_t"); // Size: 8
        EndianSwap(*varpathnode_tree_info_t, EndianOperation::Decode);
    }
    
    if (varpathnode_tree_t->axis >= 0)
    {
        varpathnode_tree_tPtr = varpathnode_tree_info_t->child;
        LoadPtrArray_pathnode_tree_t(false, 2);
    }
    else
    {
        varpathnode_tree_nodes_t = &varpathnode_tree_info_t->s;
        Load_pathnode_tree_nodes_t(false);
    }
}

void Loader_GameWorldMp::Load_pathnode_tree_nodes_t(const bool atStreamStart)
{
    assert(varpathnode_tree_nodes_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_nodes_t>(varpathnode_tree_nodes_t, "pathnode_tree_nodes_t"); // Size: 8
        EndianSwap(*varpathnode_tree_nodes_t, EndianOperation::Decode);
    }
    
    if (varpathnode_tree_nodes_t->nodes)
    {
        varpathnode_tree_nodes_t->nodes = m_stream.Alloc<unsigned short>(2, &(varpathnode_tree_nodes_t->nodes), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_tree_nodes_t->nodeCount);
        m_stream.Load<unsigned short>(varpathnode_tree_nodes_t->nodes, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varpathnode_tree_nodes_t->nodes[index]);
        }
    }
}

void Loader_GameWorldMp::Load_GameWorldMp(const bool atStreamStart)
{
    assert(varGameWorldMp != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GameWorldMp>(varGameWorldMp, "GameWorldMp"); // Size: 44
        EndianSwap(*varGameWorldMp, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGameWorldMp->name;
    LoadXString(false);
    
    varPathData = &varGameWorldMp->path;
    Load_PathData(false);
    
    m_stream.PopBlock();
}

void Loader_GameWorldMp::LoadPtr_GameWorldMp(const bool atStreamStart)
{
    assert(varGameWorldMpPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GameWorldMp*>(varGameWorldMpPtr, "GameWorldMp*");
        EndianSwap(*varGameWorldMpPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varGameWorldMpPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varGameWorldMpPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varGameWorldMpPtr = m_stream.Alloc<GameWorldMp>(4, &(*varGameWorldMpPtr), "GameWorldMp");
            
            GameWorldMp** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GameWorldMp>();
            
            varGameWorldMp = *varGameWorldMpPtr;
            Load_GameWorldMp(true);
            
            LoadAsset_GameWorldMp(varGameWorldMpPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varGameWorldMpPtr;
        }
        else
        {
            *varGameWorldMpPtr = m_stream.ConvertOffsetToAliasNative(*varGameWorldMpPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_GameWorldMp::LoadAsset_GameWorldMp(GameWorldMp** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetGameWorldMp>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_GameWorldSp::Loader_GameWorldSp(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetGameWorldSp::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGameWorldSp = nullptr;
    varGameWorldSpPtr = nullptr;
    
    varPathData = nullptr;
    varpathnode_t = nullptr;
    varpathnode_constant_t = nullptr;
    varpathnode_tree_t = nullptr;
    varpathnode_tree_info_t = nullptr;
    varpathnode_tree_nodes_t = nullptr;
    varpathnode_tree_tPtr = nullptr;
}

XAssetInfo<GameWorldSp>* Loader_GameWorldSp::Load(GameWorldSp** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varGameWorldSpPtr = pAsset;
    LoadPtr_GameWorldSp(false);
    

    
    return m_asset_info;
}

void Loader_GameWorldSp::LoadPtrArray_pathnode_tree_t(const bool atStreamStart, const size_t count)
{
    assert(varpathnode_tree_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t*>(varpathnode_tree_tPtr, "pathnode_tree_t*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varpathnode_tree_tPtr[index]);
        }
    }
    
    pathnode_tree_t** var = varpathnode_tree_tPtr;
    for (size_t index = 0; index < count; index++)
    {
        varpathnode_tree_tPtr = var;
        if (*varpathnode_tree_tPtr)
        {
            const auto zonePtrType = GetZonePointerType(*varpathnode_tree_tPtr);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                *varpathnode_tree_tPtr = m_stream.Alloc<pathnode_tree_t>(4, &(*varpathnode_tree_tPtr), "pathnode_tree_t");
                varpathnode_tree_t = *varpathnode_tree_tPtr;
                Load_pathnode_tree_t(true);
            }
            else
            {
                *varpathnode_tree_tPtr = m_stream.ConvertOffsetToPointerNative(*varpathnode_tree_tPtr);
            }
        }
        
        var++;
    }
}

void Loader_GameWorldSp::LoadArray_pathnode_t(const bool atStreamStart, const size_t count)
{
    assert(varpathnode_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_t>(varpathnode_t, "pathnode_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varpathnode_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varpathnode_t;
    for (size_t index = 0; index < count; index++)
    {
        varpathnode_t = var;
        Load_pathnode_t(false);
        var++;
    }
}

void Loader_GameWorldSp::LoadArray_pathnode_tree_t(const bool atStreamStart, const size_t count)
{
    assert(varpathnode_tree_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t>(varpathnode_tree_t, "pathnode_tree_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varpathnode_tree_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varpathnode_tree_t;
    for (size_t index = 0; index < count; index++)
    {
        varpathnode_tree_t = var;
        Load_pathnode_tree_t(false);
        var++;
    }
}

void Loader_GameWorldSp::Load_PathData(const bool atStreamStart)
{
    assert(varPathData != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PathData>(varPathData, "PathData"); // Size: 40
        EndianSwap(*varPathData, EndianOperation::Decode);
    }
    
    if (varPathData->nodes)
    {
        varPathData->nodes = m_stream.Alloc<pathnode_t>(4, &(varPathData->nodes), "pathnode_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        varpathnode_t = varPathData->nodes;
        LoadArray_pathnode_t(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varPathData->basenodes)
    {
        varPathData->basenodes = m_stream.Alloc<pathbasenode_t>(4, &(varPathData->basenodes), "pathbasenode_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<pathbasenode_t>(varPathData->basenodes, "pathbasenode_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->basenodes[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varPathData->chainNodeForNode)
    {
        varPathData->chainNodeForNode = m_stream.Alloc<unsigned short>(2, &(varPathData->chainNodeForNode), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<unsigned short>(varPathData->chainNodeForNode, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->chainNodeForNode[index]);
        }
    }
    
    if (varPathData->nodeForChainNode)
    {
        varPathData->nodeForChainNode = m_stream.Alloc<unsigned short>(2, &(varPathData->nodeForChainNode), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<unsigned short>(varPathData->nodeForChainNode, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->nodeForChainNode[index]);
        }
    }
    
    if (varPathData->pathVis)
    {
        varPathData->pathVis = m_stream.Alloc<unsigned char>(1, &(varPathData->pathVis), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->visBytes);
        m_stream.Load<unsigned char>(varPathData->pathVis, "unsigned char", arrayPointerCount);
    }
    
    if (varPathData->nodeTree)
    {
        varPathData->nodeTree = m_stream.Alloc<pathnode_tree_t>(4, &(varPathData->nodeTree), "pathnode_tree_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeTreeCount);
        varpathnode_tree_t = varPathData->nodeTree;
        LoadArray_pathnode_tree_t(true, arrayPointerCount);
    }
}

void Loader_GameWorldSp::Load_pathnode_t(const bool atStreamStart)
{
    assert(varpathnode_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_t>(varpathnode_t, "pathnode_t"); // Size: 128
        EndianSwap(*varpathnode_t, EndianOperation::Decode);
    }
    
    varpathnode_constant_t = &varpathnode_t->constant;
    Load_pathnode_constant_t(false);
}

void Loader_GameWorldSp::Load_pathnode_constant_t(const bool atStreamStart)
{
    assert(varpathnode_constant_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_constant_t>(varpathnode_constant_t, "pathnode_constant_t"); // Size: 68
        EndianSwap(*varpathnode_constant_t, EndianOperation::Decode);
    }
    
    if (varpathnode_constant_t->Links)
    {
        varpathnode_constant_t->Links = m_stream.Alloc<pathlink_s>(4, &(varpathnode_constant_t->Links), "pathlink_s");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_constant_t->totalLinkCount);
        m_stream.Load<pathlink_s>(varpathnode_constant_t->Links, "pathlink_s", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varpathnode_constant_t->Links[index], EndianOperation::Decode);
        }
    }
}

void Loader_GameWorldSp::Load_pathnode_tree_t(const bool atStreamStart)
{
    assert(varpathnode_tree_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t>(varpathnode_tree_t, "pathnode_tree_t"); // Size: 16
        EndianSwap(*varpathnode_tree_t, EndianOperation::Decode);
    }
    
    varpathnode_tree_info_t = &varpathnode_tree_t->u;
    Load_pathnode_tree_info_t(false);
}

void Loader_GameWorldSp::Load_pathnode_tree_info_t(const bool atStreamStart)
{
    assert(varpathnode_tree_info_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_info_t>(varpathnode_tree_info_t, "pathnode_tree_info_t"); // Size: 8
        EndianSwap(*varpathnode_tree_info_t, EndianOperation::Decode);
    }
    
    if (varpathnode_tree_t->axis >= 0)
    {
        varpathnode_tree_tPtr = varpathnode_tree_info_t->child;
        LoadPtrArray_pathnode_tree_t(false, 2);
    }
    else
    {
        varpathnode_tree_nodes_t = &varpathnode_tree_info_t->s;
        Load_pathnode_tree_nodes_t(false);
    }
}

void Loader_GameWorldSp::Load_pathnode_tree_nodes_t(const bool atStreamStart)
{
    assert(varpathnode_tree_nodes_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_nodes_t>(varpathnode_tree_nodes_t, "pathnode_tree_nodes_t"); // Size: 8
        EndianSwap(*varpathnode_tree_nodes_t, EndianOperation::Decode);
    }
    
    if (varpathnode_tree_nodes_t->nodes)
    {
        varpathnode_tree_nodes_t->nodes = m_stream.Alloc<unsigned short>(2, &(varpathnode_tree_nodes_t->nodes), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_tree_nodes_t->nodeCount);
        m_stream.Load<unsigned short>(varpathnode_tree_nodes_t->nodes, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varpathnode_tree_nodes_t->nodes[index]);
        }
    }
}

void Loader_GameWorldSp::Load_GameWorldSp(const bool atStreamStart)
{
    assert(varGameWorldSp != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GameWorldSp>(varGameWorldSp, "GameWorldSp"); // Size: 44
        EndianSwap(*varGameWorldSp, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGameWorldSp->name;
    LoadXString(false);
    
    varPathData = &varGameWorldSp->path;
    Load_PathData(false);
    
    m_stream.PopBlock();
}

void Loader_GameWorldSp::LoadPtr_GameWorldSp(const bool atStreamStart)
{
    assert(varGameWorldSpPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GameWorldSp*>(varGameWorldSpPtr, "GameWorldSp*");
        EndianSwap(*varGameWorldSpPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varGameWorldSpPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varGameWorldSpPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varGameWorldSpPtr = m_stream.Alloc<GameWorldSp>(4, &(*varGameWorldSpPtr), "GameWorldSp");
            
            GameWorldSp** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GameWorldSp>();
            
            varGameWorldSp = *varGameWorldSpPtr;
            Load_GameWorldSp(true);
            
            LoadAsset_GameWorldSp(varGameWorldSpPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varGameWorldSpPtr;
        }
        else
        {
            *varGameWorldSpPtr = m_stream.ConvertOffsetToAliasNative(*varGameWorldSpPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_GameWorldSp::LoadAsset_GameWorldSp(GameWorldSp** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetGameWorldSp>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_GfxImage::Loader_GfxImage(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetImage::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxImage = nullptr;
    varGfxImagePtr = nullptr;
    
    varGfxTextureLoad = nullptr;
    varGfxImageLoadDef = nullptr;
    varGfxTexture = nullptr;
}

XAssetInfo<GfxImage>* Loader_GfxImage::Load(GfxImage** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varGfxImagePtr = pAsset;
    LoadPtr_GfxImage(false);
    

    
    return m_asset_info;
}

void Loader_GfxImage::Load_GfxTextureLoad(const bool atStreamStart)
{
    assert(varGfxTextureLoad != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxTextureLoad>(varGfxTextureLoad, "GfxTextureLoad"); // Size: 4
        EndianSwap(*varGfxTextureLoad, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    if (varGfxTextureLoad->loadDef)
    {
        const auto zonePtrType = GetZonePointerType(varGfxTextureLoad->loadDef);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            varGfxTextureLoad->loadDef = m_stream.Alloc<GfxImageLoadDef>(4, &(varGfxTextureLoad->loadDef), "GfxImageLoadDef");
            
            GfxImageLoadDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GfxImageLoadDef>();
            
            varGfxImageLoadDef = varGfxTextureLoad->loadDef;
            Load_GfxImageLoadDef(true);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = varGfxTextureLoad->loadDef;
        }
        else
        {
            varGfxTextureLoad->loadDef = m_stream.ConvertOffsetToAliasNative(varGfxTextureLoad->loadDef);
        }
    }
    m_stream.PopBlock();
}

void Loader_GfxImage::Load_GfxImageLoadDef(const bool atStreamStart)
{
    assert(varGfxImageLoadDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImageLoadDef>(varGfxImageLoadDef, "GfxImageLoadDef"); // Size: 16
        EndianSwap(*varGfxImageLoadDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varGfxTexture = &varGfxImageLoadDef->texture;
    Load_GfxTexture(false);
    
    m_stream.PopBlock();
}

void Loader_GfxImage::Load_GfxTexture(const bool atStreamStart)
{
    assert(varGfxTexture != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxTexture>(varGfxTexture, "GfxTexture"); // Size: 4
        EndianSwap(*varGfxTexture, EndianOperation::Decode);
    }
    
    if (varGfxImageLoadDef->flags & 8)
    {
        if (varGfxTexture->volmap)
        {
            varGfxTexture->volmap = m_stream.Alloc<D3DVolumeTexture>(4, &(varGfxTexture->volmap), "D3DVolumeTexture");
            m_stream.Load<D3DVolumeTexture>(varGfxTexture->volmap, "D3DVolumeTexture");
            EndianSwap(*varGfxTexture->volmap, EndianOperation::Decode);
        }
    }
    else if (varGfxImageLoadDef->flags & 4)
    {
        if (varGfxTexture->cubemap)
        {
            varGfxTexture->cubemap = m_stream.Alloc<D3DCubeTexture>(4, &(varGfxTexture->cubemap), "D3DCubeTexture");
            m_stream.Load<D3DCubeTexture>(varGfxTexture->cubemap, "D3DCubeTexture");
            EndianSwap(*varGfxTexture->cubemap, EndianOperation::Decode);
        }
    }
    else
    {
        if (varGfxTexture->map)
        {
            varGfxTexture->map = m_stream.Alloc<D3DTexture>(4, &(varGfxTexture->map), "D3DTexture");
            m_stream.Load<D3DTexture>(varGfxTexture->map, "D3DTexture");
            EndianSwap(*varGfxTexture->map, EndianOperation::Decode);
        }
    }
}

void Loader_GfxImage::Load_GfxImage(const bool atStreamStart)
{
    assert(varGfxImage != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImage>(varGfxImage, "GfxImage"); // Size: 40
        EndianSwap(*varGfxImage, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGfxImage->name;
    LoadXString(false);
    
    if (varGfxImage->delayLoadPixels)
    {
        m_stream.PushBlock(XFILE_BLOCK_LARGE_RUNTIME);
    }
    else
    {
        m_stream.PushBlock(XFILE_BLOCK_LARGE);
    }
    
    if (varGfxImage->pixels)
    {
        varGfxImage->pixels = m_stream.Alloc<unsigned char>(4096, &(varGfxImage->pixels), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxImage->cardMemory.platform[0]);
        m_stream.Load<unsigned char>(varGfxImage->pixels, "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    varGfxTextureLoad = &varGfxImage->texture;
    Load_GfxTextureLoad(false);
    
 
    
    m_stream.PopBlock();
}

void Loader_GfxImage::LoadPtr_GfxImage(const bool atStreamStart)
{
    assert(varGfxImagePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImage*>(varGfxImagePtr, "GfxImage*");
        EndianSwap(*varGfxImagePtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varGfxImagePtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varGfxImagePtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varGfxImagePtr = m_stream.Alloc<GfxImage>(4, &(*varGfxImagePtr), "GfxImage");
            
            GfxImage** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GfxImage>();
            
            varGfxImage = *varGfxImagePtr;
            Load_GfxImage(true);
            
            LoadAsset_GfxImage(varGfxImagePtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varGfxImagePtr;
        }
        else
        {
            *varGfxImagePtr = m_stream.ConvertOffsetToAliasNative(*varGfxImagePtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_GfxImage::LoadAsset_GfxImage(GfxImage** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetImage>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_GfxLightDef::Loader_GfxLightDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetLightDef::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxLightDef = nullptr;
    varGfxLightDefPtr = nullptr;
    
    varGfxLightImage = nullptr;
}

XAssetInfo<GfxLightDef>* Loader_GfxLightDef::Load(GfxLightDef** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varGfxLightDefPtr = pAsset;
    LoadPtr_GfxLightDef(false);
    

    
    return m_asset_info;
}

void Loader_GfxLightDef::Load_GfxLightImage(const bool atStreamStart)
{
    assert(varGfxLightImage != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightImage>(varGfxLightImage, "GfxLightImage"); // Size: 8
        EndianSwap(*varGfxLightImage, EndianOperation::Decode);
    }
    
    if (varGfxLightImage->image)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxLightImage->image);
    }
}

void Loader_GfxLightDef::Load_GfxLightDef(const bool atStreamStart)
{
    assert(varGfxLightDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightDef>(varGfxLightDef, "GfxLightDef"); // Size: 16
        EndianSwap(*varGfxLightDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGfxLightDef->name;
    LoadXString(false);
    
    varGfxLightImage = &varGfxLightDef->attenuation;
    Load_GfxLightImage(false);
    
    m_stream.PopBlock();
}

void Loader_GfxLightDef::LoadPtr_GfxLightDef(const bool atStreamStart)
{
    assert(varGfxLightDefPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightDef*>(varGfxLightDefPtr, "GfxLightDef*");
        EndianSwap(*varGfxLightDefPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varGfxLightDefPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varGfxLightDefPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varGfxLightDefPtr = m_stream.Alloc<GfxLightDef>(4, &(*varGfxLightDefPtr), "GfxLightDef");
            
            GfxLightDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GfxLightDef>();
            
            varGfxLightDef = *varGfxLightDefPtr;
            Load_GfxLightDef(true);
            
            LoadAsset_GfxLightDef(varGfxLightDefPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varGfxLightDefPtr;
        }
        else
        {
            *varGfxLightDefPtr = m_stream.ConvertOffsetToAliasNative(*varGfxLightDefPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_GfxLightDef::LoadAsset_GfxLightDef(GfxLightDef** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetLightDef>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:









using namespace T4Xenon;

Loader_GfxWorld::Loader_GfxWorld(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetGfxWorld::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxWorld = nullptr;
    varGfxWorldPtr = nullptr;
    
    varGfxWorldStreamInfo = nullptr;
    varGfxLight = nullptr;
    varGfxReflectionProbe = nullptr;
    varGfxTexture = nullptr;
    varGfxWorldDpvsPlanes = nullptr;
    varGfxCell = nullptr;
    varGfxAabbTree = nullptr;
    varGfxPortal = nullptr;
    varGfxLightmapArray = nullptr;
    varGfxLightGrid = nullptr;
    varMaterialMemory = nullptr;
    varGfxWorldVertexData = nullptr;
    varGfxWorldVertexLayerData = nullptr;
    varsunflare_t = nullptr;
    varGfxShadowGeometry = nullptr;
    varGfxLightRegion = nullptr;
    varGfxLightRegionHull = nullptr;
    varGfxWorldDpvsStatic = nullptr;
    varGfxSurface = nullptr;
    varGfxStaticModelDrawInst = nullptr;
    varGfxWorldDpvsDynamic = nullptr;
    varGfxWaterBuffer = nullptr;
}

XAssetInfo<GfxWorld>* Loader_GfxWorld::Load(GfxWorld** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varGfxWorldPtr = pAsset;
    LoadPtr_GfxWorld(false);
    

    
    return m_asset_info;
}

void Loader_GfxWorld::LoadArray_GfxReflectionProbe(const bool atStreamStart, const size_t count)
{
    assert(varGfxReflectionProbe != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxReflectionProbe>(varGfxReflectionProbe, "GfxReflectionProbe", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxReflectionProbe[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxReflectionProbe;
    for (size_t index = 0; index < count; index++)
    {
        varGfxReflectionProbe = var;
        Load_GfxReflectionProbe(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxCell(const bool atStreamStart, const size_t count)
{
    assert(varGfxCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxCell>(varGfxCell, "GfxCell", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxCell[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxCell;
    for (size_t index = 0; index < count; index++)
    {
        varGfxCell = var;
        Load_GfxCell(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxAabbTree(const bool atStreamStart, const size_t count)
{
    assert(varGfxAabbTree != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxAabbTree>(varGfxAabbTree, "GfxAabbTree", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxAabbTree[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxAabbTree;
    for (size_t index = 0; index < count; index++)
    {
        varGfxAabbTree = var;
        Load_GfxAabbTree(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxPortal(const bool atStreamStart, const size_t count)
{
    assert(varGfxPortal != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxPortal>(varGfxPortal, "GfxPortal", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxPortal[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxPortal;
    for (size_t index = 0; index < count; index++)
    {
        varGfxPortal = var;
        Load_GfxPortal(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxLightmapArray(const bool atStreamStart, const size_t count)
{
    assert(varGfxLightmapArray != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightmapArray>(varGfxLightmapArray, "GfxLightmapArray", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxLightmapArray[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxLightmapArray;
    for (size_t index = 0; index < count; index++)
    {
        varGfxLightmapArray = var;
        Load_GfxLightmapArray(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_MaterialMemory(const bool atStreamStart, const size_t count)
{
    assert(varMaterialMemory != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialMemory>(varMaterialMemory, "MaterialMemory", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialMemory[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varMaterialMemory;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialMemory = var;
        Load_MaterialMemory(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxShadowGeometry(const bool atStreamStart, const size_t count)
{
    assert(varGfxShadowGeometry != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxShadowGeometry>(varGfxShadowGeometry, "GfxShadowGeometry", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxShadowGeometry[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxShadowGeometry;
    for (size_t index = 0; index < count; index++)
    {
        varGfxShadowGeometry = var;
        Load_GfxShadowGeometry(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxLightRegion(const bool atStreamStart, const size_t count)
{
    assert(varGfxLightRegion != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightRegion>(varGfxLightRegion, "GfxLightRegion", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxLightRegion[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxLightRegion;
    for (size_t index = 0; index < count; index++)
    {
        varGfxLightRegion = var;
        Load_GfxLightRegion(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxLightRegionHull(const bool atStreamStart, const size_t count)
{
    assert(varGfxLightRegionHull != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightRegionHull>(varGfxLightRegionHull, "GfxLightRegionHull", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxLightRegionHull[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxLightRegionHull;
    for (size_t index = 0; index < count; index++)
    {
        varGfxLightRegionHull = var;
        Load_GfxLightRegionHull(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxSurface(const bool atStreamStart, const size_t count)
{
    assert(varGfxSurface != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxSurface>(varGfxSurface, "GfxSurface", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxSurface[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxSurface;
    for (size_t index = 0; index < count; index++)
    {
        varGfxSurface = var;
        Load_GfxSurface(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxStaticModelDrawInst(const bool atStreamStart, const size_t count)
{
    assert(varGfxStaticModelDrawInst != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxStaticModelDrawInst>(varGfxStaticModelDrawInst, "GfxStaticModelDrawInst", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxStaticModelDrawInst[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxStaticModelDrawInst;
    for (size_t index = 0; index < count; index++)
    {
        varGfxStaticModelDrawInst = var;
        Load_GfxStaticModelDrawInst(false);
        var++;
    }
}

void Loader_GfxWorld::LoadArray_GfxWaterBuffer(const bool atStreamStart, const size_t count)
{
    assert(varGfxWaterBuffer != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWaterBuffer>(varGfxWaterBuffer, "GfxWaterBuffer", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxWaterBuffer[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGfxWaterBuffer;
    for (size_t index = 0; index < count; index++)
    {
        varGfxWaterBuffer = var;
        Load_GfxWaterBuffer(false);
        var++;
    }
}

void Loader_GfxWorld::Load_GfxWorldStreamInfo(const bool atStreamStart)
{
    assert(varGfxWorldStreamInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldStreamInfo>(varGfxWorldStreamInfo, "GfxWorldStreamInfo"); // Size: 16
        EndianSwap(*varGfxWorldStreamInfo, EndianOperation::Decode);
    }
    
    if (varGfxWorldStreamInfo->aabbTrees)
    {
        varGfxWorldStreamInfo->aabbTrees = m_stream.Alloc<GfxStreamingAabbTree>(4, &(varGfxWorldStreamInfo->aabbTrees), "GfxStreamingAabbTree");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldStreamInfo->aabbTreeCount);
        m_stream.Load<GfxStreamingAabbTree>(varGfxWorldStreamInfo->aabbTrees, "GfxStreamingAabbTree", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldStreamInfo->aabbTrees[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorldStreamInfo->leafRefs)
    {
        varGfxWorldStreamInfo->leafRefs = m_stream.Alloc<int>(4, &(varGfxWorldStreamInfo->leafRefs), "int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldStreamInfo->leafRefCount);
        m_stream.Load<int>(varGfxWorldStreamInfo->leafRefs, "int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldStreamInfo->leafRefs[index]);
        }
    }
}

void Loader_GfxWorld::Load_GfxLight(const bool atStreamStart)
{
    assert(varGfxLight != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLight>(varGfxLight, "GfxLight"); // Size: 64
        EndianSwap(*varGfxLight, EndianOperation::Decode);
    }
    
    if (varGfxLight->def)
    {
        Loader_GfxLightDef loader(m_zone, m_stream);
        loader.Load(&varGfxLight->def);
    }
}

void Loader_GfxWorld::Load_GfxReflectionProbe(const bool atStreamStart)
{
    assert(varGfxReflectionProbe != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxReflectionProbe>(varGfxReflectionProbe, "GfxReflectionProbe"); // Size: 16
        EndianSwap(*varGfxReflectionProbe, EndianOperation::Decode);
    }
    
    if (varGfxReflectionProbe->reflectionImage)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxReflectionProbe->reflectionImage);
    }
}

void Loader_GfxWorld::Load_GfxWorldDpvsPlanes(const bool atStreamStart)
{
    assert(varGfxWorldDpvsPlanes != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldDpvsPlanes>(varGfxWorldDpvsPlanes, "GfxWorldDpvsPlanes"); // Size: 16
        EndianSwap(*varGfxWorldDpvsPlanes, EndianOperation::Decode);
    }
    
    if (varGfxWorldDpvsPlanes->planes)
    {
        const auto zonePtrType = GetZonePointerType(varGfxWorldDpvsPlanes->planes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGfxWorldDpvsPlanes->planes = m_stream.Alloc<cplane_s>(4, &(varGfxWorldDpvsPlanes->planes), "cplane_s");
            const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->planeCount);
            m_stream.Load<cplane_s>(varGfxWorldDpvsPlanes->planes, "cplane_s", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varGfxWorldDpvsPlanes->planes[index], EndianOperation::Decode);
            }
        }
        else
        {
            varGfxWorldDpvsPlanes->planes = m_stream.ConvertOffsetToPointerNative(varGfxWorldDpvsPlanes->planes);
        }
    }
    
    if (varGfxWorldDpvsPlanes->nodes)
    {
        varGfxWorldDpvsPlanes->nodes = m_stream.Alloc<unsigned short>(2, &(varGfxWorldDpvsPlanes->nodes), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->nodeCount);
        m_stream.Load<unsigned short>(varGfxWorldDpvsPlanes->nodes, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsPlanes->nodes[index]);
        }
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsPlanes->sceneEntCellBits)
    {
        varGfxWorldDpvsPlanes->sceneEntCellBits = m_stream.Alloc<unsigned int>(4, &(varGfxWorldDpvsPlanes->sceneEntCellBits), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsPlanes->cellCount * 512);
        m_stream.Load<unsigned int>(varGfxWorldDpvsPlanes->sceneEntCellBits, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsPlanes->sceneEntCellBits[index]);
        }
    }
    m_stream.PopBlock();
}

void Loader_GfxWorld::Load_GfxCell(const bool atStreamStart)
{
    assert(varGfxCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxCell>(varGfxCell, "GfxCell"); // Size: 56
        EndianSwap(*varGfxCell, EndianOperation::Decode);
    }
    
    if (varGfxCell->aabbTree)
    {
        varGfxCell->aabbTree = m_stream.Alloc<GfxAabbTree>(4, &(varGfxCell->aabbTree), "GfxAabbTree");
        const auto arrayPointerCount = static_cast<size_t>(varGfxCell->aabbTreeCount);
        varGfxAabbTree = varGfxCell->aabbTree;
        LoadArray_GfxAabbTree(true, arrayPointerCount);
    }
    
    if (varGfxCell->portals)
    {
        varGfxCell->portals = m_stream.Alloc<GfxPortal>(4, &(varGfxCell->portals), "GfxPortal");
        const auto arrayPointerCount = static_cast<size_t>(varGfxCell->portalCount);
        varGfxPortal = varGfxCell->portals;
        LoadArray_GfxPortal(true, arrayPointerCount);
    }
    
    if (varGfxCell->cullGroups)
    {
        varGfxCell->cullGroups = m_stream.Alloc<int>(4, &(varGfxCell->cullGroups), "int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxCell->cullGroupCount);
        m_stream.Load<int>(varGfxCell->cullGroups, "int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxCell->cullGroups[index]);
        }
    }
    
    if (varGfxCell->reflectionProbes)
    {
        varGfxCell->reflectionProbes = m_stream.Alloc<unsigned char>(1, &(varGfxCell->reflectionProbes), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxCell->reflectionProbeCount);
        m_stream.Load<unsigned char>(varGfxCell->reflectionProbes, "unsigned char", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxAabbTree(const bool atStreamStart)
{
    assert(varGfxAabbTree != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxAabbTree>(varGfxAabbTree, "GfxAabbTree"); // Size: 40
        EndianSwap(*varGfxAabbTree, EndianOperation::Decode);
    }
    
    if (varGfxAabbTree->smodelIndexes)
    {
        const auto zonePtrType = GetZonePointerType(varGfxAabbTree->smodelIndexes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGfxAabbTree->smodelIndexes = m_stream.Alloc<unsigned short>(2, &(varGfxAabbTree->smodelIndexes), "unsigned short");
            const auto arrayPointerCount = static_cast<size_t>(varGfxAabbTree->smodelIndexCount);
            m_stream.Load<unsigned short>(varGfxAabbTree->smodelIndexes, "unsigned short", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varGfxAabbTree->smodelIndexes[index]);
            }
        }
        else
        {
            varGfxAabbTree->smodelIndexes = m_stream.ConvertOffsetToPointerNative(varGfxAabbTree->smodelIndexes);
        }
    }
}

void Loader_GfxWorld::Load_GfxPortal(const bool atStreamStart)
{
    assert(varGfxPortal != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxPortal>(varGfxPortal, "GfxPortal"); // Size: 68
        EndianSwap(*varGfxPortal, EndianOperation::Decode);
    }
    
    if (varGfxPortal->cell)
    {
        const auto zonePtrType = GetZonePointerType(varGfxPortal->cell);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGfxPortal->cell = m_stream.Alloc<GfxCell>(4, &(varGfxPortal->cell), "GfxCell");
            varGfxCell = varGfxPortal->cell;
            Load_GfxCell(true);
        }
        else
        {
            varGfxPortal->cell = m_stream.ConvertOffsetToPointerNative(varGfxPortal->cell);
        }
    }
    
    if (varGfxPortal->vertices)
    {
        varGfxPortal->vertices = m_stream.Alloc<float[3]>(4, &(varGfxPortal->vertices), "float[3]");
        const auto arrayPointerCount = static_cast<size_t>(varGfxPortal->vertexCount);
        m_stream.Load<float[3]>(varGfxPortal->vertices, "float[3]", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxPortal->vertices[index]);
        }
    }
}

void Loader_GfxWorld::Load_GfxLightmapArray(const bool atStreamStart)
{
    assert(varGfxLightmapArray != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightmapArray>(varGfxLightmapArray, "GfxLightmapArray"); // Size: 8
        EndianSwap(*varGfxLightmapArray, EndianOperation::Decode);
    }
    
    if (varGfxLightmapArray->primary)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxLightmapArray->primary);
    }
    
    if (varGfxLightmapArray->secondary)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxLightmapArray->secondary);
    }
}

void Loader_GfxWorld::Load_GfxLightGrid(const bool atStreamStart)
{
    assert(varGfxLightGrid != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightGrid>(varGfxLightGrid, "GfxLightGrid"); // Size: 56
        EndianSwap(*varGfxLightGrid, EndianOperation::Decode);
    }
    
    if (varGfxLightGrid->rowDataStart)
    {
        varGfxLightGrid->rowDataStart = m_stream.Alloc<unsigned short>(2, &(varGfxLightGrid->rowDataStart), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->maxs[varGfxLightGrid->rowAxis] - varGfxLightGrid->mins[varGfxLightGrid->rowAxis] + 1);
        m_stream.Load<unsigned short>(varGfxLightGrid->rowDataStart, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxLightGrid->rowDataStart[index]);
        }
    }
    
    if (varGfxLightGrid->rawRowData)
    {
        varGfxLightGrid->rawRowData = m_stream.Alloc<unsigned char>(1, &(varGfxLightGrid->rawRowData), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->rawRowDataSize);
        m_stream.Load<unsigned char>(varGfxLightGrid->rawRowData, "unsigned char", arrayPointerCount);
    }
    
    if (varGfxLightGrid->entries)
    {
        varGfxLightGrid->entries = m_stream.Alloc<GfxLightGridEntry>(4, &(varGfxLightGrid->entries), "GfxLightGridEntry");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->entryCount);
        m_stream.Load<GfxLightGridEntry>(varGfxLightGrid->entries, "GfxLightGridEntry", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxLightGrid->entries[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxLightGrid->colors)
    {
        varGfxLightGrid->colors = m_stream.Alloc<GfxLightGridColors>(4, &(varGfxLightGrid->colors), "GfxLightGridColors");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->colorCount);
        m_stream.Load<GfxLightGridColors>(varGfxLightGrid->colors, "GfxLightGridColors", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxLightGrid->colors[index], EndianOperation::Decode);
        }
    }
}

void Loader_GfxWorld::Load_MaterialMemory(const bool atStreamStart)
{
    assert(varMaterialMemory != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialMemory>(varMaterialMemory, "MaterialMemory"); // Size: 8
        EndianSwap(*varMaterialMemory, EndianOperation::Decode);
    }
    
    if (varMaterialMemory->material)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varMaterialMemory->material);
    }
}

void Loader_GfxWorld::Load_GfxWorldVertexData(const bool atStreamStart)
{
    assert(varGfxWorldVertexData != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldVertexData>(varGfxWorldVertexData, "GfxWorldVertexData"); // Size: 36
        EndianSwap(*varGfxWorldVertexData, EndianOperation::Decode);
    }
    
    if (varGfxWorldVertexData->vertices)
    {
        varGfxWorldVertexData->vertices = m_stream.Alloc<GfxWorldVertex>(4, &(varGfxWorldVertexData->vertices), "GfxWorldVertex");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->vertexCount);
        m_stream.Load<GfxWorldVertex>(varGfxWorldVertexData->vertices, "GfxWorldVertex", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldVertexData->vertices[index], EndianOperation::Decode);
        }
    }
}

void Loader_GfxWorld::Load_GfxWorldVertexLayerData(const bool atStreamStart)
{
    assert(varGfxWorldVertexLayerData != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldVertexLayerData>(varGfxWorldVertexLayerData, "GfxWorldVertexLayerData"); // Size: 36
        EndianSwap(*varGfxWorldVertexLayerData, EndianOperation::Decode);
    }
    
    if (varGfxWorldVertexLayerData->data)
    {
        varGfxWorldVertexLayerData->data = m_stream.Alloc<unsigned char>(1, &(varGfxWorldVertexLayerData->data), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->vertexLayerDataSize);
        m_stream.Load<unsigned char>(varGfxWorldVertexLayerData->data, "unsigned char", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_sunflare_t(const bool atStreamStart)
{
    assert(varsunflare_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<sunflare_t>(varsunflare_t, "sunflare_t"); // Size: 96
        EndianSwap(*varsunflare_t, EndianOperation::Decode);
    }
    
    if (varsunflare_t->spriteMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varsunflare_t->spriteMaterial);
    }
    
    if (varsunflare_t->flareMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varsunflare_t->flareMaterial);
    }
}

void Loader_GfxWorld::Load_GfxShadowGeometry(const bool atStreamStart)
{
    assert(varGfxShadowGeometry != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxShadowGeometry>(varGfxShadowGeometry, "GfxShadowGeometry"); // Size: 12
        EndianSwap(*varGfxShadowGeometry, EndianOperation::Decode);
    }
    
    if (varGfxShadowGeometry->sortedSurfIndex)
    {
        varGfxShadowGeometry->sortedSurfIndex = m_stream.Alloc<unsigned short>(2, &(varGfxShadowGeometry->sortedSurfIndex), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varGfxShadowGeometry->surfaceCount);
        m_stream.Load<unsigned short>(varGfxShadowGeometry->sortedSurfIndex, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxShadowGeometry->sortedSurfIndex[index]);
        }
    }
    
    if (varGfxShadowGeometry->smodelIndex)
    {
        varGfxShadowGeometry->smodelIndex = m_stream.Alloc<unsigned short>(2, &(varGfxShadowGeometry->smodelIndex), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varGfxShadowGeometry->smodelCount);
        m_stream.Load<unsigned short>(varGfxShadowGeometry->smodelIndex, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxShadowGeometry->smodelIndex[index]);
        }
    }
}

void Loader_GfxWorld::Load_GfxLightRegion(const bool atStreamStart)
{
    assert(varGfxLightRegion != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightRegion>(varGfxLightRegion, "GfxLightRegion"); // Size: 8
        EndianSwap(*varGfxLightRegion, EndianOperation::Decode);
    }
    
    if (varGfxLightRegion->hulls)
    {
        varGfxLightRegion->hulls = m_stream.Alloc<GfxLightRegionHull>(4, &(varGfxLightRegion->hulls), "GfxLightRegionHull");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightRegion->hullCount);
        varGfxLightRegionHull = varGfxLightRegion->hulls;
        LoadArray_GfxLightRegionHull(true, arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxLightRegionHull(const bool atStreamStart)
{
    assert(varGfxLightRegionHull != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightRegionHull>(varGfxLightRegionHull, "GfxLightRegionHull"); // Size: 80
        EndianSwap(*varGfxLightRegionHull, EndianOperation::Decode);
    }
    
    if (varGfxLightRegionHull->axis)
    {
        varGfxLightRegionHull->axis = m_stream.Alloc<GfxLightRegionAxis>(4, &(varGfxLightRegionHull->axis), "GfxLightRegionAxis");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightRegionHull->axisCount);
        m_stream.Load<GfxLightRegionAxis>(varGfxLightRegionHull->axis, "GfxLightRegionAxis", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxLightRegionHull->axis[index], EndianOperation::Decode);
        }
    }
}

void Loader_GfxWorld::Load_GfxWorldDpvsStatic(const bool atStreamStart)
{
    assert(varGfxWorldDpvsStatic != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldDpvsStatic>(varGfxWorldDpvsStatic, "GfxWorldDpvsStatic"); // Size: 100
        EndianSwap(*varGfxWorldDpvsStatic, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[0])
    {
        varGfxWorldDpvsStatic->smodelVisData[0] = m_stream.Alloc<unsigned char>(128, &(varGfxWorldDpvsStatic->smodelVisData[0]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(4 * varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<unsigned char>(varGfxWorldDpvsStatic->smodelVisData[0], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[1])
    {
        varGfxWorldDpvsStatic->smodelVisData[1] = m_stream.Alloc<unsigned char>(128, &(varGfxWorldDpvsStatic->smodelVisData[1]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(4 * varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<unsigned char>(varGfxWorldDpvsStatic->smodelVisData[1], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[2])
    {
        varGfxWorldDpvsStatic->smodelVisData[2] = m_stream.Alloc<unsigned char>(128, &(varGfxWorldDpvsStatic->smodelVisData[2]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(4 * varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<unsigned char>(varGfxWorldDpvsStatic->smodelVisData[2], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[0])
    {
        varGfxWorldDpvsStatic->surfaceVisData[0] = m_stream.Alloc<unsigned char>(128, &(varGfxWorldDpvsStatic->surfaceVisData[0]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(4 * varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<unsigned char>(varGfxWorldDpvsStatic->surfaceVisData[0], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[1])
    {
        varGfxWorldDpvsStatic->surfaceVisData[1] = m_stream.Alloc<unsigned char>(128, &(varGfxWorldDpvsStatic->surfaceVisData[1]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(4 * varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<unsigned char>(varGfxWorldDpvsStatic->surfaceVisData[1], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[2])
    {
        varGfxWorldDpvsStatic->surfaceVisData[2] = m_stream.Alloc<unsigned char>(128, &(varGfxWorldDpvsStatic->surfaceVisData[2]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(4 * varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<unsigned char>(varGfxWorldDpvsStatic->surfaceVisData[2], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->lodData)
    {
        varGfxWorldDpvsStatic->lodData = m_stream.Alloc<unsigned int>(128, &(varGfxWorldDpvsStatic->lodData), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(2 * varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<unsigned int>(varGfxWorldDpvsStatic->lodData, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->lodData[index]);
        }
    }
    m_stream.PopBlock();
    
    if (varGfxWorldDpvsStatic->sortedSurfIndex)
    {
        varGfxWorldDpvsStatic->sortedSurfIndex = m_stream.Alloc<unsigned short>(2, &(varGfxWorldDpvsStatic->sortedSurfIndex), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<unsigned short>(varGfxWorldDpvsStatic->sortedSurfIndex, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->sortedSurfIndex[index]);
        }
    }
    
    if (varGfxWorldDpvsStatic->smodelInsts)
    {
        varGfxWorldDpvsStatic->smodelInsts = m_stream.Alloc<GfxStaticModelInst>(4, &(varGfxWorldDpvsStatic->smodelInsts), "GfxStaticModelInst");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        m_stream.Load<GfxStaticModelInst>(varGfxWorldDpvsStatic->smodelInsts, "GfxStaticModelInst", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->smodelInsts[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorldDpvsStatic->surfaces)
    {
        varGfxWorldDpvsStatic->surfaces = m_stream.Alloc<GfxSurface>(4, &(varGfxWorldDpvsStatic->surfaces), "GfxSurface");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->surfaceCount);
        varGfxSurface = varGfxWorldDpvsStatic->surfaces;
        LoadArray_GfxSurface(true, arrayPointerCount);
    }
    
    if (varGfxWorldDpvsStatic->cullGroups)
    {
        varGfxWorldDpvsStatic->cullGroups = m_stream.Alloc<GfxCullGroup>(4, &(varGfxWorldDpvsStatic->cullGroups), "GfxCullGroup");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->cullGroupCount);
        m_stream.Load<GfxCullGroup>(varGfxWorldDpvsStatic->cullGroups, "GfxCullGroup", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->cullGroups[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorldDpvsStatic->smodelDrawInsts)
    {
        varGfxWorldDpvsStatic->smodelDrawInsts = m_stream.Alloc<GfxStaticModelDrawInst>(4, &(varGfxWorldDpvsStatic->smodelDrawInsts), "GfxStaticModelDrawInst");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        varGfxStaticModelDrawInst = varGfxWorldDpvsStatic->smodelDrawInsts;
        LoadArray_GfxStaticModelDrawInst(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceMaterials)
    {
        varGfxWorldDpvsStatic->surfaceMaterials = m_stream.Alloc<GfxDrawSurf>(4, &(varGfxWorldDpvsStatic->surfaceMaterials), "GfxDrawSurf");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<GfxDrawSurf>(varGfxWorldDpvsStatic->surfaceMaterials, "GfxDrawSurf", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->surfaceMaterials[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceCastsSunShadow)
    {
        varGfxWorldDpvsStatic->surfaceCastsSunShadow = m_stream.Alloc<unsigned int>(128, &(varGfxWorldDpvsStatic->surfaceCastsSunShadow), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<unsigned int>(varGfxWorldDpvsStatic->surfaceCastsSunShadow, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->surfaceCastsSunShadow[index]);
        }
    }
    m_stream.PopBlock();
}

void Loader_GfxWorld::Load_GfxSurface(const bool atStreamStart)
{
    assert(varGfxSurface != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxSurface>(varGfxSurface, "GfxSurface"); // Size: 76
        EndianSwap(*varGfxSurface, EndianOperation::Decode);
    }
    
    if (varGfxSurface->material)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGfxSurface->material);
    }
}

void Loader_GfxWorld::Load_GfxStaticModelDrawInst(const bool atStreamStart)
{
    assert(varGfxStaticModelDrawInst != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxStaticModelDrawInst>(varGfxStaticModelDrawInst, "GfxStaticModelDrawInst"); // Size: 60
        EndianSwap(*varGfxStaticModelDrawInst, EndianOperation::Decode);
    }
    
    if (varGfxStaticModelDrawInst->model)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varGfxStaticModelDrawInst->model);
    }
}

void Loader_GfxWorld::Load_GfxWorldDpvsDynamic(const bool atStreamStart)
{
    assert(varGfxWorldDpvsDynamic != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldDpvsDynamic>(varGfxWorldDpvsDynamic, "GfxWorldDpvsDynamic"); // Size: 48
        EndianSwap(*varGfxWorldDpvsDynamic, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntCellBits[0])
    {
        varGfxWorldDpvsDynamic->dynEntCellBits[0] = m_stream.Alloc<unsigned int>(4, &(varGfxWorldDpvsDynamic->dynEntCellBits[0]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsDynamic->dynEntClientWordCount[0] * varGfxWorld->dpvsPlanes.cellCount);
        m_stream.Load<unsigned int>(varGfxWorldDpvsDynamic->dynEntCellBits[0], "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsDynamic->dynEntCellBits[0][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntCellBits[1])
    {
        varGfxWorldDpvsDynamic->dynEntCellBits[1] = m_stream.Alloc<unsigned int>(4, &(varGfxWorldDpvsDynamic->dynEntCellBits[1]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsDynamic->dynEntClientWordCount[1] * varGfxWorld->dpvsPlanes.cellCount);
        m_stream.Load<unsigned int>(varGfxWorldDpvsDynamic->dynEntCellBits[1], "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsDynamic->dynEntCellBits[1][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][0])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][0] = m_stream.Alloc<unsigned char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][0]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<unsigned char>(varGfxWorldDpvsDynamic->dynEntVisData[0][0], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][1])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][1] = m_stream.Alloc<unsigned char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][1]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<unsigned char>(varGfxWorldDpvsDynamic->dynEntVisData[0][1], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][2])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][2] = m_stream.Alloc<unsigned char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][2]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<unsigned char>(varGfxWorldDpvsDynamic->dynEntVisData[0][2], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][0])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][0] = m_stream.Alloc<unsigned char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][0]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<unsigned char>(varGfxWorldDpvsDynamic->dynEntVisData[1][0], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][1])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][1] = m_stream.Alloc<unsigned char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][1]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<unsigned char>(varGfxWorldDpvsDynamic->dynEntVisData[1][1], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][2])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][2] = m_stream.Alloc<unsigned char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][2]), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<unsigned char>(varGfxWorldDpvsDynamic->dynEntVisData[1][2], "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_GfxWorld::Load_GfxWaterBuffer(const bool atStreamStart)
{
    assert(varGfxWaterBuffer != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWaterBuffer>(varGfxWaterBuffer, "GfxWaterBuffer"); // Size: 8
        EndianSwap(*varGfxWaterBuffer, EndianOperation::Decode);
    }
    
    if (varGfxWaterBuffer->buffer)
    {
        varGfxWaterBuffer->buffer = m_stream.Alloc<float[4]>(4, &(varGfxWaterBuffer->buffer), "float[4]");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWaterBuffer->bufferSize / 16);
        m_stream.Load<float[4]>(varGfxWaterBuffer->buffer, "float[4]", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWaterBuffer->buffer[index]);
        }
    }
}

void Loader_GfxWorld::Load_GfxWorld(const bool atStreamStart)
{
    assert(varGfxWorld != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorld>(varGfxWorld, "GfxWorld"); // Size: 900
        EndianSwap(*varGfxWorld, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGfxWorld->name;
    LoadXString(false);
    
    varXString = &varGfxWorld->baseName;
    LoadXString(false);
    
    if (varGfxWorld->indices)
    {
        varGfxWorld->indices = m_stream.Alloc<unsigned short>(2, &(varGfxWorld->indices), "unsigned short");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->indexCount);
        m_stream.Load<unsigned short>(varGfxWorld->indices, "unsigned short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->indices[index]);
        }
    }
    
    varGfxWorldStreamInfo = &varGfxWorld->streamInfo;
    Load_GfxWorldStreamInfo(false);
    
    if (varGfxWorld->skyStartSurfs)
    {
        varGfxWorld->skyStartSurfs = m_stream.Alloc<int>(4, &(varGfxWorld->skyStartSurfs), "int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->skySurfCount);
        m_stream.Load<int>(varGfxWorld->skyStartSurfs, "int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->skyStartSurfs[index]);
        }
    }
    
    if (varGfxWorld->skyImage)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxWorld->skyImage);
    }
    
    varXString = &varGfxWorld->skyBoxModel;
    LoadXString(false);
    
    if (varGfxWorld->sunLight)
    {
        const auto zonePtrType = GetZonePointerType(varGfxWorld->sunLight);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGfxWorld->sunLight = m_stream.Alloc<GfxLight>(4, &(varGfxWorld->sunLight), "GfxLight");
            varGfxLight = varGfxWorld->sunLight;
            Load_GfxLight(true);
        }
        else
        {
            varGfxWorld->sunLight = m_stream.ConvertOffsetToPointerNative(varGfxWorld->sunLight);
        }
    }
    
    if (varGfxWorld->reflectionProbes)
    {
        varGfxWorld->reflectionProbes = m_stream.Alloc<GfxReflectionProbe>(4, &(varGfxWorld->reflectionProbes), "GfxReflectionProbe");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->reflectionProbeCount);
        varGfxReflectionProbe = varGfxWorld->reflectionProbes;
        LoadArray_GfxReflectionProbe(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->reflectionProbeTextures)
    {
        varGfxWorld->reflectionProbeTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorld->reflectionProbeTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->reflectionProbeCount);
        m_stream.Load<GfxTexture>(varGfxWorld->reflectionProbeTextures, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->reflectionProbeTextures[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varGfxWorld->coronas)
    {
        varGfxWorld->coronas = m_stream.Alloc<GfxLightCorona>(4, &(varGfxWorld->coronas), "GfxLightCorona");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->coronaCount);
        m_stream.Load<GfxLightCorona>(varGfxWorld->coronas, "GfxLightCorona", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->coronas[index], EndianOperation::Decode);
        }
    }
    
    varGfxWorldDpvsPlanes = &varGfxWorld->dpvsPlanes;
    Load_GfxWorldDpvsPlanes(false);
    
    if (varGfxWorld->cells)
    {
        varGfxWorld->cells = m_stream.Alloc<GfxCell>(4, &(varGfxWorld->cells), "GfxCell");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsPlanes.cellCount);
        varGfxCell = varGfxWorld->cells;
        LoadArray_GfxCell(true, arrayPointerCount);
    }
    
    if (varGfxWorld->lightmaps)
    {
        varGfxWorld->lightmaps = m_stream.Alloc<GfxLightmapArray>(4, &(varGfxWorld->lightmaps), "GfxLightmapArray");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->lightmapCount);
        varGfxLightmapArray = varGfxWorld->lightmaps;
        LoadArray_GfxLightmapArray(true, arrayPointerCount);
    }
    
    varGfxLightGrid = &varGfxWorld->lightGrid;
    Load_GfxLightGrid(false);
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->lightmapPrimaryTextures)
    {
        varGfxWorld->lightmapPrimaryTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorld->lightmapPrimaryTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorld->lightmapPrimaryTextures, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->lightmapPrimaryTextures[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->lightmapSecondaryTextures)
    {
        varGfxWorld->lightmapSecondaryTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorld->lightmapSecondaryTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorld->lightmapSecondaryTextures, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->lightmapSecondaryTextures[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varGfxWorld->models)
    {
        varGfxWorld->models = m_stream.Alloc<GfxBrushModel>(4, &(varGfxWorld->models), "GfxBrushModel");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->modelCount);
        m_stream.Load<GfxBrushModel>(varGfxWorld->models, "GfxBrushModel", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->models[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->materialMemory)
    {
        varGfxWorld->materialMemory = m_stream.Alloc<MaterialMemory>(4, &(varGfxWorld->materialMemory), "MaterialMemory");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->materialMemoryCount);
        varMaterialMemory = varGfxWorld->materialMemory;
        LoadArray_MaterialMemory(true, arrayPointerCount);
    }
    
    varGfxWorldVertexData = &varGfxWorld->vd;
    Load_GfxWorldVertexData(false);
    
    varGfxWorldVertexLayerData = &varGfxWorld->vld;
    Load_GfxWorldVertexLayerData(false);
    
    varsunflare_t = &varGfxWorld->sun;
    Load_sunflare_t(false);
    
    if (varGfxWorld->outdoorImage)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxWorld->outdoorImage);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->cellCasterBits)
    {
        varGfxWorld->cellCasterBits = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->cellCasterBits), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsPlanes.cellCount * ((varGfxWorld->dpvsPlanes.cellCount + 31) / 32));
        m_stream.Load<unsigned int>(varGfxWorld->cellCasterBits, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->cellCasterBits[index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->sceneDynModel)
    {
        varGfxWorld->sceneDynModel = m_stream.Alloc<GfxSceneDynModel>(4, &(varGfxWorld->sceneDynModel), "GfxSceneDynModel");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[0]);
        m_stream.Load<GfxSceneDynModel>(varGfxWorld->sceneDynModel, "GfxSceneDynModel", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->sceneDynModel[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->sceneDynBrush)
    {
        varGfxWorld->sceneDynBrush = m_stream.Alloc<GfxSceneDynBrush>(4, &(varGfxWorld->sceneDynBrush), "GfxSceneDynBrush");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[1]);
        m_stream.Load<GfxSceneDynBrush>(varGfxWorld->sceneDynBrush, "GfxSceneDynBrush", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->sceneDynBrush[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->primaryLightEntityShadowVis)
    {
        varGfxWorld->primaryLightEntityShadowVis = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->primaryLightEntityShadowVis), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>((varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * 8192);
        m_stream.Load<unsigned int>(varGfxWorld->primaryLightEntityShadowVis, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->primaryLightEntityShadowVis[index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->primaryLightDynEntShadowVis[0])
    {
        varGfxWorld->primaryLightDynEntShadowVis[0] = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->primaryLightDynEntShadowVis[0]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[0] * (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1));
        m_stream.Load<unsigned int>(varGfxWorld->primaryLightDynEntShadowVis[0], "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->primaryLightDynEntShadowVis[0][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->primaryLightDynEntShadowVis[1])
    {
        varGfxWorld->primaryLightDynEntShadowVis[1] = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->primaryLightDynEntShadowVis[1]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[1] * (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1));
        m_stream.Load<unsigned int>(varGfxWorld->primaryLightDynEntShadowVis[1], "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->primaryLightDynEntShadowVis[1][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->nonSunPrimaryLightForModelDynEnt)
    {
        varGfxWorld->nonSunPrimaryLightForModelDynEnt = m_stream.Alloc<unsigned char>(1, &(varGfxWorld->nonSunPrimaryLightForModelDynEnt), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[0]);
        m_stream.Load<unsigned char>(varGfxWorld->nonSunPrimaryLightForModelDynEnt, "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    if (varGfxWorld->shadowGeom)
    {
        varGfxWorld->shadowGeom = m_stream.Alloc<GfxShadowGeometry>(4, &(varGfxWorld->shadowGeom), "GfxShadowGeometry");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->primaryLightCount);
        varGfxShadowGeometry = varGfxWorld->shadowGeom;
        LoadArray_GfxShadowGeometry(true, arrayPointerCount);
    }
    
    if (varGfxWorld->lightRegion)
    {
        varGfxWorld->lightRegion = m_stream.Alloc<GfxLightRegion>(4, &(varGfxWorld->lightRegion), "GfxLightRegion");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->primaryLightCount);
        varGfxLightRegion = varGfxWorld->lightRegion;
        LoadArray_GfxLightRegion(true, arrayPointerCount);
    }
    
    varGfxWorldDpvsStatic = &varGfxWorld->dpvs;
    Load_GfxWorldDpvsStatic(false);
    
    varGfxWorldDpvsDynamic = &varGfxWorld->dpvsDyn;
    Load_GfxWorldDpvsDynamic(false);
    
    if (varGfxWorld->worldLodChains)
    {
        varGfxWorld->worldLodChains = m_stream.Alloc<GfxWorldLodChain>(4, &(varGfxWorld->worldLodChains), "GfxWorldLodChain");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->worldLodChainCount);
        m_stream.Load<GfxWorldLodChain>(varGfxWorld->worldLodChains, "GfxWorldLodChain", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->worldLodChains[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->worldLodInfos)
    {
        varGfxWorld->worldLodInfos = m_stream.Alloc<GfxWorldLodInfo>(4, &(varGfxWorld->worldLodInfos), "GfxWorldLodInfo");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->worldLodInfoCount);
        m_stream.Load<GfxWorldLodInfo>(varGfxWorld->worldLodInfos, "GfxWorldLodInfo", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->worldLodInfos[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->worldLodSurfaces)
    {
        varGfxWorld->worldLodSurfaces = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->worldLodSurfaces), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->worldLodSurfaceCount);
        m_stream.Load<unsigned int>(varGfxWorld->worldLodSurfaces, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->worldLodSurfaces[index]);
        }
    }
    
    varGfxWaterBuffer = varGfxWorld->waterBuffers;
    LoadArray_GfxWaterBuffer(false, 2);
    
    if (varGfxWorld->waterMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGfxWorld->waterMaterial);
    }
    
    m_stream.PopBlock();
}

void Loader_GfxWorld::LoadPtr_GfxWorld(const bool atStreamStart)
{
    assert(varGfxWorldPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorld*>(varGfxWorldPtr, "GfxWorld*");
        EndianSwap(*varGfxWorldPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varGfxWorldPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varGfxWorldPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varGfxWorldPtr = m_stream.Alloc<GfxWorld>(4, &(*varGfxWorldPtr), "GfxWorld");
            
            GfxWorld** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GfxWorld>();
            
            varGfxWorld = *varGfxWorldPtr;
            Load_GfxWorld(true);
            
            LoadAsset_GfxWorld(varGfxWorldPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varGfxWorldPtr;
        }
        else
        {
            *varGfxWorldPtr = m_stream.ConvertOffsetToAliasNative(*varGfxWorldPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_GfxWorld::LoadAsset_GfxWorld(GfxWorld** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetGfxWorld>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_LoadedSound::Loader_LoadedSound(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetLoadedSound::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varLoadedSound = nullptr;
    varLoadedSoundPtr = nullptr;
    
    varXaSound = nullptr;
    varXAUDIOPACKET_ALIGNED = nullptr;
    varXaSeekTable = nullptr;
}

XAssetInfo<LoadedSound>* Loader_LoadedSound::Load(LoadedSound** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varLoadedSoundPtr = pAsset;
    LoadPtr_LoadedSound(false);
    

    
    return m_asset_info;
}

void Loader_LoadedSound::Load_XaSound(const bool atStreamStart)
{
    assert(varXaSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XaSound>(varXaSound, "XaSound"); // Size: 156
        EndianSwap(*varXaSound, EndianOperation::Decode);
    }
    
    varXAUDIOPACKET_ALIGNED = &varXaSound->packet;
    Load_XAUDIOPACKET_ALIGNED(false);
    
    varXaSeekTable = &varXaSound->seekTable;
    Load_XaSeekTable(false);
}

void Loader_LoadedSound::Load_XAUDIOPACKET_ALIGNED(const bool atStreamStart)
{
    assert(varXAUDIOPACKET_ALIGNED != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAUDIOPACKET_ALIGNED>(varXAUDIOPACKET_ALIGNED, "XAUDIOPACKET_ALIGNED"); // Size: 88
        EndianSwap(*varXAUDIOPACKET_ALIGNED, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_LARGE);
    if (varXAUDIOPACKET_ALIGNED->pBuffer)
    {
        const auto zonePtrType = GetZonePointerType(varXAUDIOPACKET_ALIGNED->pBuffer);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXAUDIOPACKET_ALIGNED->pBuffer = m_stream.Alloc<char>(2048, &(varXAUDIOPACKET_ALIGNED->pBuffer), "char");
            const auto arrayPointerCount = static_cast<size_t>(varXaSound->packet.BufferSize);
            m_stream.Load<char>(varXAUDIOPACKET_ALIGNED->pBuffer, "char", arrayPointerCount);
        }
        else
        {
            varXAUDIOPACKET_ALIGNED->pBuffer = m_stream.ConvertOffsetToPointerNative(varXAUDIOPACKET_ALIGNED->pBuffer);
        }
    }
    m_stream.PopBlock();
    
    if (varXAUDIOPACKET_ALIGNED->pContext)
    {
        const auto zonePtrType = GetZonePointerType(varXAUDIOPACKET_ALIGNED->pContext);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXAUDIOPACKET_ALIGNED->pContext = m_stream.Alloc<char>(1, &(varXAUDIOPACKET_ALIGNED->pContext), "char");
            m_stream.Load<char>(varXAUDIOPACKET_ALIGNED->pContext, "char");
        }
        else
        {
            varXAUDIOPACKET_ALIGNED->pContext = m_stream.ConvertOffsetToPointerNative(varXAUDIOPACKET_ALIGNED->pContext);
        }
    }
}

void Loader_LoadedSound::Load_XaSeekTable(const bool atStreamStart)
{
    assert(varXaSeekTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XaSeekTable>(varXaSeekTable, "XaSeekTable"); // Size: 8
        EndianSwap(*varXaSeekTable, EndianOperation::Decode);
    }
    
    if (varXaSeekTable->data)
    {
        const auto zonePtrType = GetZonePointerType(varXaSeekTable->data);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXaSeekTable->data = m_stream.Alloc<unsigned int>(4, &(varXaSeekTable->data), "unsigned int");
            const auto arrayPointerCount = static_cast<size_t>(varXaSound->seekTable.size);
            m_stream.Load<unsigned int>(varXaSeekTable->data, "unsigned int", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXaSeekTable->data[index]);
            }
        }
        else
        {
            varXaSeekTable->data = m_stream.ConvertOffsetToPointerNative(varXaSeekTable->data);
        }
    }
}

void Loader_LoadedSound::Load_LoadedSound(const bool atStreamStart)
{
    assert(varLoadedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<LoadedSound>(varLoadedSound, "LoadedSound"); // Size: 160
        EndianSwap(*varLoadedSound, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varLoadedSound->name;
    LoadXString(false);
    
    varXaSound = &varLoadedSound->sound;
    Load_XaSound(false);
    
    m_stream.PopBlock();
}

void Loader_LoadedSound::LoadPtr_LoadedSound(const bool atStreamStart)
{
    assert(varLoadedSoundPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<LoadedSound*>(varLoadedSoundPtr, "LoadedSound*");
        EndianSwap(*varLoadedSoundPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varLoadedSoundPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varLoadedSoundPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varLoadedSoundPtr = m_stream.Alloc<LoadedSound>(4, &(*varLoadedSoundPtr), "LoadedSound");
            
            LoadedSound** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<LoadedSound>();
            
            varLoadedSound = *varLoadedSoundPtr;
            Load_LoadedSound(true);
            
            LoadAsset_LoadedSound(varLoadedSoundPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varLoadedSoundPtr;
        }
        else
        {
            *varLoadedSoundPtr = m_stream.ConvertOffsetToAliasNative(*varLoadedSoundPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_LoadedSound::LoadAsset_LoadedSound(LoadedSound** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetLoadedSound>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_LocalizeEntry::Loader_LocalizeEntry(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetLocalize::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varLocalizeEntry = nullptr;
    varLocalizeEntryPtr = nullptr;
    
}

XAssetInfo<LocalizeEntry>* Loader_LocalizeEntry::Load(LocalizeEntry** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varLocalizeEntryPtr = pAsset;
    LoadPtr_LocalizeEntry(false);
    

    
    return m_asset_info;
}

void Loader_LocalizeEntry::Load_LocalizeEntry(const bool atStreamStart)
{
    assert(varLocalizeEntry != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<LocalizeEntry>(varLocalizeEntry, "LocalizeEntry"); // Size: 8
        EndianSwap(*varLocalizeEntry, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varLocalizeEntry->value;
    LoadXString(false);
    
    varXString = &varLocalizeEntry->name;
    LoadXString(false);
    
    m_stream.PopBlock();
}

void Loader_LocalizeEntry::LoadPtr_LocalizeEntry(const bool atStreamStart)
{
    assert(varLocalizeEntryPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<LocalizeEntry*>(varLocalizeEntryPtr, "LocalizeEntry*");
        EndianSwap(*varLocalizeEntryPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varLocalizeEntryPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varLocalizeEntryPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varLocalizeEntryPtr = m_stream.Alloc<LocalizeEntry>(4, &(*varLocalizeEntryPtr), "LocalizeEntry");
            
            LocalizeEntry** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<LocalizeEntry>();
            
            varLocalizeEntry = *varLocalizeEntryPtr;
            Load_LocalizeEntry(true);
            
            LoadAsset_LocalizeEntry(varLocalizeEntryPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varLocalizeEntryPtr;
        }
        else
        {
            *varLocalizeEntryPtr = m_stream.ConvertOffsetToAliasNative(*varLocalizeEntryPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_LocalizeEntry::LoadAsset_LocalizeEntry(LocalizeEntry** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetLocalize>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_MapEnts::Loader_MapEnts(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetMapEnts::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varMapEnts = nullptr;
    varMapEntsPtr = nullptr;
    
}

XAssetInfo<MapEnts>* Loader_MapEnts::Load(MapEnts** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varMapEntsPtr = pAsset;
    LoadPtr_MapEnts(false);
    

    
    return m_asset_info;
}

void Loader_MapEnts::Load_MapEnts(const bool atStreamStart)
{
    assert(varMapEnts != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MapEnts>(varMapEnts, "MapEnts"); // Size: 12
        EndianSwap(*varMapEnts, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varMapEnts->name;
    LoadXString(false);
    
    if (varMapEnts->entityString)
    {
        varMapEnts->entityString = m_stream.Alloc<char>(1, &(varMapEnts->entityString), "char");
        const auto arrayPointerCount = static_cast<size_t>(varMapEnts->numEntityChars);
        m_stream.Load<char>(varMapEnts->entityString, "char", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_MapEnts::LoadPtr_MapEnts(const bool atStreamStart)
{
    assert(varMapEntsPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MapEnts*>(varMapEntsPtr, "MapEnts*");
        EndianSwap(*varMapEntsPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varMapEntsPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varMapEntsPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varMapEntsPtr = m_stream.Alloc<MapEnts>(4, &(*varMapEntsPtr), "MapEnts");
            
            MapEnts** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<MapEnts>();
            
            varMapEnts = *varMapEntsPtr;
            Load_MapEnts(true);
            
            LoadAsset_MapEnts(varMapEntsPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varMapEntsPtr;
        }
        else
        {
            *varMapEntsPtr = m_stream.ConvertOffsetToAliasNative(*varMapEntsPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_MapEnts::LoadAsset_MapEnts(MapEnts** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetMapEnts>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:







using namespace T4Xenon;

Loader_Material::Loader_Material(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetMaterial::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varMaterial = nullptr;
    varMaterialPtr = nullptr;
    
    varMaterialInfo = nullptr;
    varMaterialTextureDef = nullptr;
    varMaterialTextureDefInfo = nullptr;
    varwater_t = nullptr;
}

XAssetInfo<Material>* Loader_Material::Load(Material** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varMaterialPtr = pAsset;
    LoadPtr_Material(false);
    

    
    return m_asset_info;
}

void Loader_Material::LoadArray_MaterialTextureDef(const bool atStreamStart, const size_t count)
{
    assert(varMaterialTextureDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTextureDef>(varMaterialTextureDef, "MaterialTextureDef", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialTextureDef[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varMaterialTextureDef;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialTextureDef = var;
        Load_MaterialTextureDef(false);
        var++;
    }
}

void Loader_Material::Load_MaterialInfo(const bool atStreamStart)
{
    assert(varMaterialInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialInfo>(varMaterialInfo, "MaterialInfo"); // Size: 24
        EndianSwap(*varMaterialInfo, EndianOperation::Decode);
    }
    
    varXString = &varMaterialInfo->name;
    LoadXString(false);
}

void Loader_Material::Load_MaterialTextureDef(const bool atStreamStart)
{
    assert(varMaterialTextureDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTextureDef>(varMaterialTextureDef, "MaterialTextureDef"); // Size: 16
        EndianSwap(*varMaterialTextureDef, EndianOperation::Decode);
    }
    
    varMaterialTextureDefInfo = &varMaterialTextureDef->u;
    Load_MaterialTextureDefInfo(false);
}

void Loader_Material::Load_MaterialTextureDefInfo(const bool atStreamStart)
{
    assert(varMaterialTextureDefInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTextureDefInfo>(varMaterialTextureDefInfo, "MaterialTextureDefInfo"); // Size: 4
        EndianSwap(*varMaterialTextureDefInfo, EndianOperation::Decode);
    }
    
    if (varMaterialTextureDef->semantic == TS_WATER_MAP)
    {
        if (varMaterialTextureDefInfo->water)
        {
            const auto zonePtrType = GetZonePointerType(varMaterialTextureDefInfo->water);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varMaterialTextureDefInfo->water = m_stream.Alloc<water_t>(4, &(varMaterialTextureDefInfo->water), "water_t");
                varwater_t = varMaterialTextureDefInfo->water;
                Load_water_t(true);
            }
            else
            {
                varMaterialTextureDefInfo->water = m_stream.ConvertOffsetToPointerNative(varMaterialTextureDefInfo->water);
            }
        }
    }
    else
    {
        if (varMaterialTextureDefInfo->image)
        {
            Loader_GfxImage loader(m_zone, m_stream);
            loader.Load(&varMaterialTextureDefInfo->image);
        }
    }
}

void Loader_Material::Load_water_t(const bool atStreamStart)
{
    assert(varwater_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<water_t>(varwater_t, "water_t"); // Size: 72
        EndianSwap(*varwater_t, EndianOperation::Decode);
    }
    
    if (varwater_t->H0X)
    {
        varwater_t->H0X = m_stream.Alloc<float>(4, &(varwater_t->H0X), "float");
        const auto arrayPointerCount = static_cast<size_t>(varwater_t->N * varwater_t->M);
        m_stream.Load<float>(varwater_t->H0X, "float", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varwater_t->H0X[index]);
        }
    }
    
    if (varwater_t->H0Y)
    {
        varwater_t->H0Y = m_stream.Alloc<float>(4, &(varwater_t->H0Y), "float");
        const auto arrayPointerCount = static_cast<size_t>(varwater_t->N * varwater_t->M);
        m_stream.Load<float>(varwater_t->H0Y, "float", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varwater_t->H0Y[index]);
        }
    }
    
    if (varwater_t->wTerm)
    {
        varwater_t->wTerm = m_stream.Alloc<float>(4, &(varwater_t->wTerm), "float");
        const auto arrayPointerCount = static_cast<size_t>(varwater_t->N * varwater_t->M);
        m_stream.Load<float>(varwater_t->wTerm, "float", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varwater_t->wTerm[index]);
        }
    }
    
    if (varwater_t->image)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varwater_t->image);
    }
}

void Loader_Material::Load_Material(const bool atStreamStart)
{
    assert(varMaterial != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Material>(varMaterial, "Material"); // Size: 96
        EndianSwap(*varMaterial, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varMaterialInfo = &varMaterial->info;
    Load_MaterialInfo(false);
    
    if (varMaterial->techniqueSet)
    {
        Loader_MaterialTechniqueSet loader(m_zone, m_stream);
        loader.Load(&varMaterial->techniqueSet);
    }
    
    if (varMaterial->textureTable)
    {
        const auto zonePtrType = GetZonePointerType(varMaterial->textureTable);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterial->textureTable = m_stream.Alloc<MaterialTextureDef>(4, &(varMaterial->textureTable), "MaterialTextureDef");
            const auto arrayPointerCount = static_cast<size_t>(varMaterial->textureCount);
            varMaterialTextureDef = varMaterial->textureTable;
            LoadArray_MaterialTextureDef(true, arrayPointerCount);
        }
        else
        {
            varMaterial->textureTable = m_stream.ConvertOffsetToPointerNative(varMaterial->textureTable);
        }
    }
    
    if (varMaterial->constantTable)
    {
        const auto zonePtrType = GetZonePointerType(varMaterial->constantTable);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterial->constantTable = m_stream.Alloc<MaterialConstantDef>(16, &(varMaterial->constantTable), "MaterialConstantDef");
            const auto arrayPointerCount = static_cast<size_t>(varMaterial->constantCount);
            m_stream.Load<MaterialConstantDef>(varMaterial->constantTable, "MaterialConstantDef", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varMaterial->constantTable[index], EndianOperation::Decode);
            }
        }
        else
        {
            varMaterial->constantTable = m_stream.ConvertOffsetToPointerNative(varMaterial->constantTable);
        }
    }
    
    if (varMaterial->stateBitsTable)
    {
        const auto zonePtrType = GetZonePointerType(varMaterial->stateBitsTable);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterial->stateBitsTable = m_stream.Alloc<GfxStateBits>(4, &(varMaterial->stateBitsTable), "GfxStateBits");
            const auto arrayPointerCount = static_cast<size_t>(varMaterial->stateBitsCount);
            m_stream.Load<GfxStateBits>(varMaterial->stateBitsTable, "GfxStateBits", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varMaterial->stateBitsTable[index], EndianOperation::Decode);
            }
        }
        else
        {
            varMaterial->stateBitsTable = m_stream.ConvertOffsetToPointerNative(varMaterial->stateBitsTable);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_Material::LoadPtr_Material(const bool atStreamStart)
{
    assert(varMaterialPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Material*>(varMaterialPtr, "Material*");
        EndianSwap(*varMaterialPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varMaterialPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varMaterialPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varMaterialPtr = m_stream.Alloc<Material>(4, &(*varMaterialPtr), "Material");
            
            Material** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<Material>();
            
            varMaterial = *varMaterialPtr;
            Load_Material(true);
            
            LoadAsset_Material(varMaterialPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varMaterialPtr;
        }
        else
        {
            *varMaterialPtr = m_stream.ConvertOffsetToAliasNative(*varMaterialPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_Material::LoadAsset_Material(Material** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetMaterial>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_MaterialPixelShader::Loader_MaterialPixelShader(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetPixelShader::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varMaterialPixelShader = nullptr;
    varMaterialPixelShaderPtr = nullptr;
    
    varMaterialPixelShaderProgram = nullptr;
    varGfxPixelShaderLoadDef = nullptr;
}

XAssetInfo<MaterialPixelShader>* Loader_MaterialPixelShader::Load(MaterialPixelShader** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varMaterialPixelShaderPtr = pAsset;
    LoadPtr_MaterialPixelShader(false);
    

    
    return m_asset_info;
}

void Loader_MaterialPixelShader::Load_MaterialPixelShaderProgram(const bool atStreamStart)
{
    assert(varMaterialPixelShaderProgram != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPixelShaderProgram>(varMaterialPixelShaderProgram, "MaterialPixelShaderProgram"); // Size: 12
        EndianSwap(*varMaterialPixelShaderProgram, EndianOperation::Decode);
    }
    
    varGfxPixelShaderLoadDef = &varMaterialPixelShaderProgram->loadDef;
    Load_GfxPixelShaderLoadDef(false);
}

void Loader_MaterialPixelShader::Load_GfxPixelShaderLoadDef(const bool atStreamStart)
{
    assert(varGfxPixelShaderLoadDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxPixelShaderLoadDef>(varGfxPixelShaderLoadDef, "GfxPixelShaderLoadDef"); // Size: 12
        EndianSwap(*varGfxPixelShaderLoadDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_PHYSICAL);
    if (varGfxPixelShaderLoadDef->physicalPart)
    {
        varGfxPixelShaderLoadDef->physicalPart = m_stream.Alloc<unsigned char>(32, &(varGfxPixelShaderLoadDef->physicalPart), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxPixelShaderLoadDef->physicalPartSize);
        m_stream.Load<unsigned char>(varGfxPixelShaderLoadDef->physicalPart, "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    if (varGfxPixelShaderLoadDef->cachedPart)
    {
        varGfxPixelShaderLoadDef->cachedPart = m_stream.Alloc<unsigned char>(4, &(varGfxPixelShaderLoadDef->cachedPart), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxPixelShaderLoadDef->cachedPartSize);
        m_stream.Load<unsigned char>(varGfxPixelShaderLoadDef->cachedPart, "unsigned char", arrayPointerCount);
    }
}

void Loader_MaterialPixelShader::Load_MaterialPixelShader(const bool atStreamStart)
{
    assert(varMaterialPixelShader != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPixelShader>(varMaterialPixelShader, "MaterialPixelShader"); // Size: 16
        EndianSwap(*varMaterialPixelShader, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varMaterialPixelShader->name;
    LoadXString(false);
    
    varMaterialPixelShaderProgram = &varMaterialPixelShader->prog;
    Load_MaterialPixelShaderProgram(false);
    
    m_stream.PopBlock();
}

void Loader_MaterialPixelShader::LoadPtr_MaterialPixelShader(const bool atStreamStart)
{
    assert(varMaterialPixelShaderPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPixelShader*>(varMaterialPixelShaderPtr, "MaterialPixelShader*");
        EndianSwap(*varMaterialPixelShaderPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varMaterialPixelShaderPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varMaterialPixelShaderPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varMaterialPixelShaderPtr = m_stream.Alloc<MaterialPixelShader>(4, &(*varMaterialPixelShaderPtr), "MaterialPixelShader");
            
            MaterialPixelShader** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<MaterialPixelShader>();
            
            varMaterialPixelShader = *varMaterialPixelShaderPtr;
            Load_MaterialPixelShader(true);
            
            LoadAsset_MaterialPixelShader(varMaterialPixelShaderPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varMaterialPixelShaderPtr;
        }
        else
        {
            *varMaterialPixelShaderPtr = m_stream.ConvertOffsetToAliasNative(*varMaterialPixelShaderPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_MaterialPixelShader::LoadAsset_MaterialPixelShader(MaterialPixelShader** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetPixelShader>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_MaterialTechniqueSet::Loader_MaterialTechniqueSet(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetTechniqueSet::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varMaterialTechniqueSet = nullptr;
    varMaterialTechniqueSetPtr = nullptr;
    
    varMaterialTechnique = nullptr;
    varMaterialPass = nullptr;
    varMaterialVertexShader = nullptr;
    varMaterialVertexShaderProgram = nullptr;
    varGfxVertexShaderLoadDef = nullptr;
    varMaterialShaderArgument = nullptr;
    varMaterialArgumentDef = nullptr;
    varMaterialTechniquePtr = nullptr;
    varMaterialVertexShaderPtr = nullptr;
}

XAssetInfo<MaterialTechniqueSet>* Loader_MaterialTechniqueSet::Load(MaterialTechniqueSet** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varMaterialTechniqueSetPtr = pAsset;
    LoadPtr_MaterialTechniqueSet(false);
    

    
    return m_asset_info;
}

void Loader_MaterialTechniqueSet::LoadPtrArray_MaterialTechnique(const bool atStreamStart, const size_t count)
{
    assert(varMaterialTechniquePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTechnique*>(varMaterialTechniquePtr, "MaterialTechnique*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialTechniquePtr[index]);
        }
    }
    
    MaterialTechnique** var = varMaterialTechniquePtr;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialTechniquePtr = var;
        if (*varMaterialTechniquePtr)
        {
            const auto zonePtrType = GetZonePointerType(*varMaterialTechniquePtr);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                *varMaterialTechniquePtr = m_stream.Alloc<MaterialTechnique>(4, &(*varMaterialTechniquePtr), "MaterialTechnique");
                varMaterialTechnique = *varMaterialTechniquePtr;
                Load_MaterialTechnique(true);
            }
            else
            {
                *varMaterialTechniquePtr = m_stream.ConvertOffsetToPointerNative(*varMaterialTechniquePtr);
            }
        }
        
        var++;
    }
}

void Loader_MaterialTechniqueSet::LoadPtrArray_MaterialVertexShader(const bool atStreamStart, const size_t count)
{
    assert(varMaterialVertexShaderPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialVertexShader*>(varMaterialVertexShaderPtr, "MaterialVertexShader*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialVertexShaderPtr[index]);
        }
    }
    
    MaterialVertexShader** var = varMaterialVertexShaderPtr;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialVertexShaderPtr = var;
        if (*varMaterialVertexShaderPtr)
        {
            const auto zonePtrType = GetZonePointerType(*varMaterialVertexShaderPtr);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                *varMaterialVertexShaderPtr = m_stream.Alloc<MaterialVertexShader>(4, &(*varMaterialVertexShaderPtr), "MaterialVertexShader");
                varMaterialVertexShader = *varMaterialVertexShaderPtr;
                Load_MaterialVertexShader(true);
            }
            else
            {
                *varMaterialVertexShaderPtr = m_stream.ConvertOffsetToPointerNative(*varMaterialVertexShaderPtr);
            }
        }
        
        var++;
    }
}

void Loader_MaterialTechniqueSet::LoadArray_MaterialPass(const bool atStreamStart, const size_t count)
{
    assert(varMaterialPass != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPass>(varMaterialPass, "MaterialPass", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialPass[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varMaterialPass;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialPass = var;
        Load_MaterialPass(false);
        var++;
    }
}

void Loader_MaterialTechniqueSet::LoadArray_MaterialShaderArgument(const bool atStreamStart, const size_t count)
{
    assert(varMaterialShaderArgument != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialShaderArgument>(varMaterialShaderArgument, "MaterialShaderArgument", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialShaderArgument[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varMaterialShaderArgument;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialShaderArgument = var;
        Load_MaterialShaderArgument(false);
        var++;
    }
}

void Loader_MaterialTechniqueSet::Load_MaterialTechnique(const bool atStreamStart)
{
    assert(varMaterialTechnique != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<MaterialTechnique>(varMaterialTechnique, "MaterialTechnique", offsetof(MaterialTechnique, passArray));
        EndianSwapPartial(*varMaterialTechnique, offsetof(MaterialTechnique, passArray), EndianOperation::Decode);
    }
    
    varMaterialPass = varMaterialTechnique->passArray;
    LoadArray_MaterialPass(true, varMaterialTechnique->passCount);
    
    varXString = &varMaterialTechnique->name;
    LoadXString(false);
}

void Loader_MaterialTechniqueSet::Load_MaterialPass(const bool atStreamStart)
{
    assert(varMaterialPass != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPass>(varMaterialPass, "MaterialPass"); // Size: 88
        EndianSwap(*varMaterialPass, EndianOperation::Decode);
    }
    
    if (varMaterialPass->vertexDecl)
    {
        const auto zonePtrType = GetZonePointerType(varMaterialPass->vertexDecl);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterialPass->vertexDecl = m_stream.Alloc<MaterialVertexDeclaration>(4, &(varMaterialPass->vertexDecl), "MaterialVertexDeclaration");
            m_stream.Load<MaterialVertexDeclaration>(varMaterialPass->vertexDecl, "MaterialVertexDeclaration");
            EndianSwap(*varMaterialPass->vertexDecl, EndianOperation::Decode);
        }
        else
        {
            varMaterialPass->vertexDecl = m_stream.ConvertOffsetToPointerNative(varMaterialPass->vertexDecl);
        }
    }
    
    varMaterialVertexShaderPtr = varMaterialPass->vertexShaderArray;
    LoadPtrArray_MaterialVertexShader(false, 16);
    
    if (varMaterialPass->vertexShader)
    {
        const auto zonePtrType = GetZonePointerType(varMaterialPass->vertexShader);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterialPass->vertexShader = m_stream.Alloc<MaterialVertexShader>(4, &(varMaterialPass->vertexShader), "MaterialVertexShader");
            varMaterialVertexShader = varMaterialPass->vertexShader;
            Load_MaterialVertexShader(true);
        }
        else
        {
            varMaterialPass->vertexShader = m_stream.ConvertOffsetToPointerNative(varMaterialPass->vertexShader);
        }
    }
    
    if (varMaterialPass->pixelShader)
    {
        Loader_MaterialPixelShader loader(m_zone, m_stream);
        loader.Load(&varMaterialPass->pixelShader);
    }
    
    if (varMaterialPass->args)
    {
        varMaterialPass->args = m_stream.Alloc<MaterialShaderArgument>(4, &(varMaterialPass->args), "MaterialShaderArgument");
        const auto arrayPointerCount = static_cast<size_t>(varMaterialPass->perPrimArgCount + varMaterialPass->perObjArgCount + varMaterialPass->stableArgCount);
        varMaterialShaderArgument = varMaterialPass->args;
        LoadArray_MaterialShaderArgument(true, arrayPointerCount);
    }
}

void Loader_MaterialTechniqueSet::Load_MaterialVertexShader(const bool atStreamStart)
{
    assert(varMaterialVertexShader != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialVertexShader>(varMaterialVertexShader, "MaterialVertexShader"); // Size: 16
        EndianSwap(*varMaterialVertexShader, EndianOperation::Decode);
    }
    
    varXString = &varMaterialVertexShader->name;
    LoadXString(false);
    
    varMaterialVertexShaderProgram = &varMaterialVertexShader->prog;
    Load_MaterialVertexShaderProgram(false);
}

void Loader_MaterialTechniqueSet::Load_MaterialVertexShaderProgram(const bool atStreamStart)
{
    assert(varMaterialVertexShaderProgram != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialVertexShaderProgram>(varMaterialVertexShaderProgram, "MaterialVertexShaderProgram"); // Size: 12
        EndianSwap(*varMaterialVertexShaderProgram, EndianOperation::Decode);
    }
    
    varGfxVertexShaderLoadDef = &varMaterialVertexShaderProgram->loadDef;
    Load_GfxVertexShaderLoadDef(false);
}

void Loader_MaterialTechniqueSet::Load_GfxVertexShaderLoadDef(const bool atStreamStart)
{
    assert(varGfxVertexShaderLoadDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxVertexShaderLoadDef>(varGfxVertexShaderLoadDef, "GfxVertexShaderLoadDef"); // Size: 12
        EndianSwap(*varGfxVertexShaderLoadDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_PHYSICAL);
    if (varGfxVertexShaderLoadDef->physicalPart)
    {
        varGfxVertexShaderLoadDef->physicalPart = m_stream.Alloc<unsigned char>(32, &(varGfxVertexShaderLoadDef->physicalPart), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxVertexShaderLoadDef->physicalPartSize);
        m_stream.Load<unsigned char>(varGfxVertexShaderLoadDef->physicalPart, "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    if (varGfxVertexShaderLoadDef->cachedPart)
    {
        varGfxVertexShaderLoadDef->cachedPart = m_stream.Alloc<unsigned char>(4, &(varGfxVertexShaderLoadDef->cachedPart), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxVertexShaderLoadDef->cachedPartSize);
        m_stream.Load<unsigned char>(varGfxVertexShaderLoadDef->cachedPart, "unsigned char", arrayPointerCount);
    }
}

void Loader_MaterialTechniqueSet::Load_MaterialShaderArgument(const bool atStreamStart)
{
    assert(varMaterialShaderArgument != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialShaderArgument>(varMaterialShaderArgument, "MaterialShaderArgument"); // Size: 8
        EndianSwap(*varMaterialShaderArgument, EndianOperation::Decode);
    }
    
    varMaterialArgumentDef = &varMaterialShaderArgument->u;
    Load_MaterialArgumentDef(false);
}

void Loader_MaterialTechniqueSet::Load_MaterialArgumentDef(const bool atStreamStart)
{
    assert(varMaterialArgumentDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialArgumentDef>(varMaterialArgumentDef, "MaterialArgumentDef"); // Size: 4
        EndianSwap(*varMaterialArgumentDef, EndianOperation::Decode);
    }
    
    if (varMaterialShaderArgument->type == MTL_ARG_LITERAL_VERTEX_CONST || varMaterialShaderArgument->type == MTL_ARG_LITERAL_PIXEL_CONST)
    {
        if (varMaterialArgumentDef->literalConst)
        {
            const auto zonePtrType = GetZonePointerType(varMaterialArgumentDef->literalConst);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varMaterialArgumentDef->literalConst = m_stream.Alloc<float[4]>(4, &(varMaterialArgumentDef->literalConst), "float[4]");
                m_stream.Load<float[4]>(varMaterialArgumentDef->literalConst, "float[4]");
                EndianSwap(*varMaterialArgumentDef->literalConst);
            }
            else
            {
                varMaterialArgumentDef->literalConst = m_stream.ConvertOffsetToPointerNative(varMaterialArgumentDef->literalConst);
            }
        }
    }
}

void Loader_MaterialTechniqueSet::Load_MaterialTechniqueSet(const bool atStreamStart)
{
    assert(varMaterialTechniqueSet != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTechniqueSet>(varMaterialTechniqueSet, "MaterialTechniqueSet"); // Size: 216
        EndianSwap(*varMaterialTechniqueSet, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varMaterialTechniqueSet->name;
    LoadXString(false);
    
    varMaterialTechniquePtr = varMaterialTechniqueSet->techniques;
    LoadPtrArray_MaterialTechnique(false, 51);
    
    m_stream.PopBlock();
}

void Loader_MaterialTechniqueSet::LoadPtr_MaterialTechniqueSet(const bool atStreamStart)
{
    assert(varMaterialTechniqueSetPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTechniqueSet*>(varMaterialTechniqueSetPtr, "MaterialTechniqueSet*");
        EndianSwap(*varMaterialTechniqueSetPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varMaterialTechniqueSetPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varMaterialTechniqueSetPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varMaterialTechniqueSetPtr = m_stream.Alloc<MaterialTechniqueSet>(4, &(*varMaterialTechniqueSetPtr), "MaterialTechniqueSet");
            
            MaterialTechniqueSet** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<MaterialTechniqueSet>();
            
            varMaterialTechniqueSet = *varMaterialTechniqueSetPtr;
            Load_MaterialTechniqueSet(true);
            
            LoadAsset_MaterialTechniqueSet(varMaterialTechniqueSetPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varMaterialTechniqueSetPtr;
        }
        else
        {
            *varMaterialTechniqueSetPtr = m_stream.ConvertOffsetToAliasNative(*varMaterialTechniqueSetPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_MaterialTechniqueSet::LoadAsset_MaterialTechniqueSet(MaterialTechniqueSet** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetTechniqueSet>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:







using namespace T4Xenon;

Loader_menuDef_t::Loader_menuDef_t(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetMenu::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varmenuDef_t = nullptr;
    varmenuDef_tPtr = nullptr;
    
    varwindowDef_t = nullptr;
    varItemKeyHandler = nullptr;
    varstatement_s = nullptr;
    varexpressionEntry = nullptr;
    varentryInternalData = nullptr;
    varOperand = nullptr;
    varoperandInternalDataUnion = nullptr;
    varitemDef_s = nullptr;
    varitemDefData_t = nullptr;
    varlistBoxDef_s = nullptr;
    varmultiDef_s = nullptr;
    varexpressionEntryPtr = nullptr;
    varitemDef_sPtr = nullptr;
}

XAssetInfo<menuDef_t>* Loader_menuDef_t::Load(menuDef_t** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varmenuDef_tPtr = pAsset;
    LoadPtr_menuDef_t(false);
    

    
    return m_asset_info;
}

void Loader_menuDef_t::LoadPtrArray_expressionEntry(const bool atStreamStart, const size_t count)
{
    assert(varexpressionEntryPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<expressionEntry*>(varexpressionEntryPtr, "expressionEntry*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varexpressionEntryPtr[index]);
        }
    }
    
    expressionEntry** var = varexpressionEntryPtr;
    for (size_t index = 0; index < count; index++)
    {
        varexpressionEntryPtr = var;
        if (*varexpressionEntryPtr)
        {
            *varexpressionEntryPtr = m_stream.Alloc<expressionEntry>(4, &(*varexpressionEntryPtr), "expressionEntry");
            varexpressionEntry = *varexpressionEntryPtr;
            Load_expressionEntry(true);
        }
        
        var++;
    }
}

void Loader_menuDef_t::LoadPtrArray_itemDef_s(const bool atStreamStart, const size_t count)
{
    assert(varitemDef_sPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<itemDef_s*>(varitemDef_sPtr, "itemDef_s*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varitemDef_sPtr[index]);
        }
    }
    
    itemDef_s** var = varitemDef_sPtr;
    for (size_t index = 0; index < count; index++)
    {
        varitemDef_sPtr = var;
        if (*varitemDef_sPtr)
        {
            *varitemDef_sPtr = m_stream.Alloc<itemDef_s>(4, &(*varitemDef_sPtr), "itemDef_s");
            varitemDef_s = *varitemDef_sPtr;
            Load_itemDef_s(true);
        }
        
        var++;
    }
}

void Loader_menuDef_t::Load_windowDef_t(const bool atStreamStart)
{
    assert(varwindowDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<windowDef_t>(varwindowDef_t, "windowDef_t"); // Size: 168
        EndianSwap(*varwindowDef_t, EndianOperation::Decode);
    }
    
    varXString = &varwindowDef_t->name;
    LoadXString(false);
    
    varXString = &varwindowDef_t->group;
    LoadXString(false);
    
    if (varwindowDef_t->background)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varwindowDef_t->background);
    }
}

void Loader_menuDef_t::Load_ItemKeyHandler(const bool atStreamStart)
{
    assert(varItemKeyHandler != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ItemKeyHandler>(varItemKeyHandler, "ItemKeyHandler"); // Size: 12
        EndianSwap(*varItemKeyHandler, EndianOperation::Decode);
    }
    
    varXString = &varItemKeyHandler->action;
    LoadXString(false);
    
    if (varItemKeyHandler->next)
    {
        varItemKeyHandler->next = m_stream.Alloc<ItemKeyHandler>(4, &(varItemKeyHandler->next), "ItemKeyHandler");
        varItemKeyHandler = varItemKeyHandler->next;
        Load_ItemKeyHandler(true);
    }
}

void Loader_menuDef_t::Load_statement_s(const bool atStreamStart)
{
    assert(varstatement_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<statement_s>(varstatement_s, "statement_s"); // Size: 8
        EndianSwap(*varstatement_s, EndianOperation::Decode);
    }
    
    if (varstatement_s->entries)
    {
        varstatement_s->entries = m_stream.Alloc<expressionEntry*>(4, &(varstatement_s->entries), "expressionEntry*");
        varexpressionEntryPtr = varstatement_s->entries;
        LoadPtrArray_expressionEntry(true, varstatement_s->numEntries);
    }
}

void Loader_menuDef_t::Load_expressionEntry(const bool atStreamStart)
{
    assert(varexpressionEntry != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<expressionEntry>(varexpressionEntry, "expressionEntry"); // Size: 12
        EndianSwap(*varexpressionEntry, EndianOperation::Decode);
    }
    
    varentryInternalData = &varexpressionEntry->data;
    Load_entryInternalData(false);
}

void Loader_menuDef_t::Load_entryInternalData(const bool atStreamStart)
{
    assert(varentryInternalData != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<entryInternalData>(varentryInternalData, "entryInternalData"); // Size: 8
        EndianSwap(*varentryInternalData, EndianOperation::Decode);
    }
    
    if (varexpressionEntry->type == EET_OPERAND)
    {
        varOperand = &varentryInternalData->operand;
        Load_Operand(false);
    }
}

void Loader_menuDef_t::Load_Operand(const bool atStreamStart)
{
    assert(varOperand != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Operand>(varOperand, "Operand"); // Size: 8
        EndianSwap(*varOperand, EndianOperation::Decode);
    }
    
    varoperandInternalDataUnion = &varOperand->internals;
    Load_operandInternalDataUnion(false);
}

void Loader_menuDef_t::Load_operandInternalDataUnion(const bool atStreamStart)
{
    assert(varoperandInternalDataUnion != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<operandInternalDataUnion>(varoperandInternalDataUnion, "operandInternalDataUnion"); // Size: 4
        EndianSwap(*varoperandInternalDataUnion, EndianOperation::Decode);
    }
    
    if (varOperand->dataType == VAL_STRING)
    {
        varXString = &varoperandInternalDataUnion->stringVal;
        LoadXString(false);
    }
}

void Loader_menuDef_t::Load_itemDef_s(const bool atStreamStart)
{
    assert(varitemDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<itemDef_s>(varitemDef_s, "itemDef_s"); // Size: 472
        EndianSwap(*varitemDef_s, EndianOperation::Decode);
    }
    
    varwindowDef_t = &varitemDef_s->window;
    Load_windowDef_t(false);
    
    varXString = &varitemDef_s->text;
    LoadXString(false);
    
    varXString = &varitemDef_s->mouseEnterText;
    LoadXString(false);
    
    varXString = &varitemDef_s->mouseExitText;
    LoadXString(false);
    
    varXString = &varitemDef_s->mouseEnter;
    LoadXString(false);
    
    varXString = &varitemDef_s->mouseExit;
    LoadXString(false);
    
    varXString = &varitemDef_s->action;
    LoadXString(false);
    
    varXString = &varitemDef_s->onAccept;
    LoadXString(false);
    
    varXString = &varitemDef_s->onFocus;
    LoadXString(false);
    
    varXString = &varitemDef_s->leaveFocus;
    LoadXString(false);
    
    varXString = &varitemDef_s->dvar;
    LoadXString(false);
    
    varXString = &varitemDef_s->dvarTest;
    LoadXString(false);
    
    varXString = &varitemDef_s->onListboxSelectionChange;
    LoadXString(false);
    
    if (varitemDef_s->onKey)
    {
        varitemDef_s->onKey = m_stream.Alloc<ItemKeyHandler>(4, &(varitemDef_s->onKey), "ItemKeyHandler");
        varItemKeyHandler = varitemDef_s->onKey;
        Load_ItemKeyHandler(true);
    }
    
    varXString = &varitemDef_s->enableDvar;
    LoadXString(false);
    
    if (varitemDef_s->focusSound)
    {
        Loader_snd_alias_list_t loader(m_zone, m_stream);
        loader.Load(&varitemDef_s->focusSound);
    }
    
    varitemDefData_t = &varitemDef_s->typeData;
    Load_itemDefData_t(false);
    
    varstatement_s = &varitemDef_s->visibleExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->textExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->materialExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->rectXExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->rectYExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->rectWExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->rectHExp;
    Load_statement_s(false);
    
    varstatement_s = &varitemDef_s->forecolorAExp;
    Load_statement_s(false);
}

void Loader_menuDef_t::Load_itemDefData_t(const bool atStreamStart)
{
    assert(varitemDefData_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<itemDefData_t>(varitemDefData_t, "itemDefData_t"); // Size: 4
        EndianSwap(*varitemDefData_t, EndianOperation::Decode);
    }
    
    if (varitemDef_s->type == ITEM_TYPE_LISTBOX)
    {
        if (varitemDefData_t->listBox)
        {
            varitemDefData_t->listBox = m_stream.Alloc<listBoxDef_s>(4, &(varitemDefData_t->listBox), "listBoxDef_s");
            varlistBoxDef_s = varitemDefData_t->listBox;
            Load_listBoxDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_TEXT || varitemDef_s->type == ITEM_TYPE_EDITFIELD || varitemDef_s->type == ITEM_TYPE_NUMERICFIELD || varitemDef_s->type == ITEM_TYPE_SLIDER || varitemDef_s->type == ITEM_TYPE_YESNO || varitemDef_s->type == ITEM_TYPE_BIND || varitemDef_s->type == ITEM_TYPE_VALIDFILEFIELD || varitemDef_s->type == ITEM_TYPE_DECIMALFIELD || varitemDef_s->type == ITEM_TYPE_UPREDITFIELD)
    {
        if (varitemDefData_t->editField)
        {
            varitemDefData_t->editField = m_stream.Alloc<editFieldDef_s>(4, &(varitemDefData_t->editField), "editFieldDef_s");
            m_stream.Load<editFieldDef_s>(varitemDefData_t->editField, "editFieldDef_s");
            EndianSwap(*varitemDefData_t->editField, EndianOperation::Decode);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_MULTI)
    {
        if (varitemDefData_t->multi)
        {
            varitemDefData_t->multi = m_stream.Alloc<multiDef_s>(4, &(varitemDefData_t->multi), "multiDef_s");
            varmultiDef_s = varitemDefData_t->multi;
            Load_multiDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_DVARENUM)
    {
        varXString = &varitemDefData_t->enumDvarName;
        LoadXString(false);
    }
}

void Loader_menuDef_t::Load_listBoxDef_s(const bool atStreamStart)
{
    assert(varlistBoxDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<listBoxDef_s>(varlistBoxDef_s, "listBoxDef_s"); // Size: 384
        EndianSwap(*varlistBoxDef_s, EndianOperation::Decode);
    }
    
    varXString = &varlistBoxDef_s->onDoubleClick;
    LoadXString(false);
    
    if (varlistBoxDef_s->selectIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varlistBoxDef_s->selectIcon);
    }
    
    if (varlistBoxDef_s->backgroundItemListbox)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varlistBoxDef_s->backgroundItemListbox);
    }
    
    if (varlistBoxDef_s->highlightTexture)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varlistBoxDef_s->highlightTexture);
    }
}

void Loader_menuDef_t::Load_multiDef_s(const bool atStreamStart)
{
    assert(varmultiDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<multiDef_s>(varmultiDef_s, "multiDef_s"); // Size: 392
        EndianSwap(*varmultiDef_s, EndianOperation::Decode);
    }
    
    varXString = varmultiDef_s->dvarList;
    LoadXStringArray(false, 32);
    
    varXString = varmultiDef_s->dvarStr;
    LoadXStringArray(false, 32);
}

void Loader_menuDef_t::Load_menuDef_t(const bool atStreamStart)
{
    assert(varmenuDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<menuDef_t>(varmenuDef_t, "menuDef_t"); // Size: 312
        EndianSwap(*varmenuDef_t, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varwindowDef_t = &varmenuDef_t->window;
    Load_windowDef_t(false);
    
    varXString = &varmenuDef_t->font;
    LoadXString(false);
    
    varXString = &varmenuDef_t->onOpen;
    LoadXString(false);
    
    varXString = &varmenuDef_t->onFocus;
    LoadXString(false);
    
    varXString = &varmenuDef_t->onClose;
    LoadXString(false);
    
    varXString = &varmenuDef_t->onESC;
    LoadXString(false);
    
    if (varmenuDef_t->onKey)
    {
        varmenuDef_t->onKey = m_stream.Alloc<ItemKeyHandler>(4, &(varmenuDef_t->onKey), "ItemKeyHandler");
        varItemKeyHandler = varmenuDef_t->onKey;
        Load_ItemKeyHandler(true);
    }
    
    varstatement_s = &varmenuDef_t->visibleExp;
    Load_statement_s(false);
    
    varXString = &varmenuDef_t->allowedBinding;
    LoadXString(false);
    
    varXString = &varmenuDef_t->soundName;
    LoadXString(false);
    
    varstatement_s = &varmenuDef_t->rectXExp;
    Load_statement_s(false);
    
    varstatement_s = &varmenuDef_t->rectYExp;
    Load_statement_s(false);
    
    if (varmenuDef_t->items)
    {
        varmenuDef_t->items = m_stream.Alloc<itemDef_s*>(4, &(varmenuDef_t->items), "itemDef_s*");
        varitemDef_sPtr = varmenuDef_t->items;
        LoadPtrArray_itemDef_s(true, varmenuDef_t->itemCount);
    }
    
    m_stream.PopBlock();
}

void Loader_menuDef_t::LoadPtr_menuDef_t(const bool atStreamStart)
{
    assert(varmenuDef_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<menuDef_t*>(varmenuDef_tPtr, "menuDef_t*");
        EndianSwap(*varmenuDef_tPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varmenuDef_tPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varmenuDef_tPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varmenuDef_tPtr = m_stream.Alloc<menuDef_t>(4, &(*varmenuDef_tPtr), "menuDef_t");
            
            menuDef_t** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<menuDef_t>();
            
            varmenuDef_t = *varmenuDef_tPtr;
            Load_menuDef_t(true);
            
            LoadAsset_menuDef_t(varmenuDef_tPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varmenuDef_tPtr;
        }
        else
        {
            *varmenuDef_tPtr = m_stream.ConvertOffsetToAliasNative(*varmenuDef_tPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_menuDef_t::LoadAsset_menuDef_t(menuDef_t** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetMenu>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_MenuList::Loader_MenuList(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetMenuList::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varMenuList = nullptr;
    varMenuListPtr = nullptr;
    
    varmenuDef_tPtr = nullptr;
}

XAssetInfo<MenuList>* Loader_MenuList::Load(MenuList** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varMenuListPtr = pAsset;
    LoadPtr_MenuList(false);
    

    
    return m_asset_info;
}

void Loader_MenuList::LoadPtrArray_menuDef_t(const bool atStreamStart, const size_t count)
{
    assert(varmenuDef_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<menuDef_t*>(varmenuDef_tPtr, "menuDef_t*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varmenuDef_tPtr[index]);
        }
    }
    
    menuDef_t** var = varmenuDef_tPtr;
    for (size_t index = 0; index < count; index++)
    {
        varmenuDef_tPtr = var;
        if (*varmenuDef_tPtr)
        {
            Loader_menuDef_t loader(m_zone, m_stream);
            loader.Load(varmenuDef_tPtr);
        }
        
        var++;
    }
}

void Loader_MenuList::Load_MenuList(const bool atStreamStart)
{
    assert(varMenuList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MenuList>(varMenuList, "MenuList"); // Size: 12
        EndianSwap(*varMenuList, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varMenuList->name;
    LoadXString(false);
    
    if (varMenuList->menus)
    {
        varMenuList->menus = m_stream.Alloc<menuDef_t*>(4, &(varMenuList->menus), "menuDef_t*");
        varmenuDef_tPtr = varMenuList->menus;
        LoadPtrArray_menuDef_t(true, varMenuList->menuCount);
    }
    
    m_stream.PopBlock();
}

void Loader_MenuList::LoadPtr_MenuList(const bool atStreamStart)
{
    assert(varMenuListPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MenuList*>(varMenuListPtr, "MenuList*");
        EndianSwap(*varMenuListPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varMenuListPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varMenuListPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varMenuListPtr = m_stream.Alloc<MenuList>(4, &(*varMenuListPtr), "MenuList");
            
            MenuList** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<MenuList>();
            
            varMenuList = *varMenuListPtr;
            Load_MenuList(true);
            
            LoadAsset_MenuList(varMenuListPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varMenuListPtr;
        }
        else
        {
            *varMenuListPtr = m_stream.ConvertOffsetToAliasNative(*varMenuListPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_MenuList::LoadAsset_MenuList(MenuList** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetMenuList>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_PackIndex::Loader_PackIndex(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetPackIndex::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varPackIndex = nullptr;
    varPackIndexPtr = nullptr;
    
}

XAssetInfo<PackIndex>* Loader_PackIndex::Load(PackIndex** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varPackIndexPtr = pAsset;
    LoadPtr_PackIndex(false);
    

    
    return m_asset_info;
}

void Loader_PackIndex::Load_PackIndex(const bool atStreamStart)
{
    assert(varPackIndex != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PackIndex>(varPackIndex, "PackIndex"); // Size: 28
        EndianSwap(*varPackIndex, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varPackIndex->name;
    LoadXString(false);
    
    if (varPackIndex->entries)
    {
        varPackIndex->entries = m_stream.Alloc<PackIndexEntry>(4, &(varPackIndex->entries), "PackIndexEntry");
        const auto arrayPointerCount = static_cast<size_t>(varPackIndex->header.count);
        m_stream.Load<PackIndexEntry>(varPackIndex->entries, "PackIndexEntry", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPackIndex->entries[index], EndianOperation::Decode);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_PackIndex::LoadPtr_PackIndex(const bool atStreamStart)
{
    assert(varPackIndexPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PackIndex*>(varPackIndexPtr, "PackIndex*");
        EndianSwap(*varPackIndexPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varPackIndexPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varPackIndexPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varPackIndexPtr = m_stream.Alloc<PackIndex>(4, &(*varPackIndexPtr), "PackIndex");
            
            PackIndex** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<PackIndex>();
            
            varPackIndex = *varPackIndexPtr;
            Load_PackIndex(true);
            
            LoadAsset_PackIndex(varPackIndexPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varPackIndexPtr;
        }
        else
        {
            *varPackIndexPtr = m_stream.ConvertOffsetToAliasNative(*varPackIndexPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_PackIndex::LoadAsset_PackIndex(PackIndex** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetPackIndex>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_PhysConstraints::Loader_PhysConstraints(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetPhysConstraints::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varPhysConstraints = nullptr;
    varPhysConstraintsPtr = nullptr;
    
    varPhysConstraint = nullptr;
}

XAssetInfo<PhysConstraints>* Loader_PhysConstraints::Load(PhysConstraints** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varPhysConstraintsPtr = pAsset;
    LoadPtr_PhysConstraints(false);
    

    
    return m_asset_info;
}

void Loader_PhysConstraints::LoadArray_PhysConstraint(const bool atStreamStart, const size_t count)
{
    assert(varPhysConstraint != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysConstraint>(varPhysConstraint, "PhysConstraint", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varPhysConstraint[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varPhysConstraint;
    for (size_t index = 0; index < count; index++)
    {
        varPhysConstraint = var;
        Load_PhysConstraint(false);
        var++;
    }
}

void Loader_PhysConstraints::Load_PhysConstraint(const bool atStreamStart)
{
    assert(varPhysConstraint != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysConstraint>(varPhysConstraint, "PhysConstraint"); // Size: 152
        EndianSwap(*varPhysConstraint, EndianOperation::Decode);
    }
    
    varXString = &varPhysConstraint->target_bone1;
    LoadXString(false);
    
    varXString = &varPhysConstraint->target_bone2;
    LoadXString(false);
    
    if (varPhysConstraint->material)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varPhysConstraint->material);
    }
}

void Loader_PhysConstraints::Load_PhysConstraints(const bool atStreamStart)
{
    assert(varPhysConstraints != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysConstraints>(varPhysConstraints, "PhysConstraints"); // Size: 2440
        EndianSwap(*varPhysConstraints, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varPhysConstraints->name;
    LoadXString(false);
    
    varPhysConstraint = varPhysConstraints->data;
    LoadArray_PhysConstraint(false, 16);
    
    m_stream.PopBlock();
}

void Loader_PhysConstraints::LoadPtr_PhysConstraints(const bool atStreamStart)
{
    assert(varPhysConstraintsPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysConstraints*>(varPhysConstraintsPtr, "PhysConstraints*");
        EndianSwap(*varPhysConstraintsPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varPhysConstraintsPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varPhysConstraintsPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varPhysConstraintsPtr = m_stream.Alloc<PhysConstraints>(4, &(*varPhysConstraintsPtr), "PhysConstraints");
            
            PhysConstraints** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<PhysConstraints>();
            
            varPhysConstraints = *varPhysConstraintsPtr;
            Load_PhysConstraints(true);
            
            LoadAsset_PhysConstraints(varPhysConstraintsPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varPhysConstraintsPtr;
        }
        else
        {
            *varPhysConstraintsPtr = m_stream.ConvertOffsetToAliasNative(*varPhysConstraintsPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_PhysConstraints::LoadAsset_PhysConstraints(PhysConstraints** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetPhysConstraints>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_PhysPreset::Loader_PhysPreset(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetPhysPreset::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varPhysPreset = nullptr;
    varPhysPresetPtr = nullptr;
    
}

XAssetInfo<PhysPreset>* Loader_PhysPreset::Load(PhysPreset** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varPhysPresetPtr = pAsset;
    LoadPtr_PhysPreset(false);
    

    
    return m_asset_info;
}

void Loader_PhysPreset::Load_PhysPreset(const bool atStreamStart)
{
    assert(varPhysPreset != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysPreset>(varPhysPreset, "PhysPreset"); // Size: 48
        EndianSwap(*varPhysPreset, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varPhysPreset->name;
    LoadXString(false);
    
    varXString = &varPhysPreset->sndAliasPrefix;
    LoadXString(false);
    
    m_stream.PopBlock();
}

void Loader_PhysPreset::LoadPtr_PhysPreset(const bool atStreamStart)
{
    assert(varPhysPresetPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysPreset*>(varPhysPresetPtr, "PhysPreset*");
        EndianSwap(*varPhysPresetPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varPhysPresetPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varPhysPresetPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varPhysPresetPtr = m_stream.Alloc<PhysPreset>(4, &(*varPhysPresetPtr), "PhysPreset");
            
            PhysPreset** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<PhysPreset>();
            
            varPhysPreset = *varPhysPresetPtr;
            Load_PhysPreset(true);
            
            LoadAsset_PhysPreset(varPhysPresetPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varPhysPresetPtr;
        }
        else
        {
            *varPhysPresetPtr = m_stream.ConvertOffsetToAliasNative(*varPhysPresetPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_PhysPreset::LoadAsset_PhysPreset(PhysPreset** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetPhysPreset>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_RawFile::Loader_RawFile(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetRawFile::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varRawFile = nullptr;
    varRawFilePtr = nullptr;
    
}

XAssetInfo<RawFile>* Loader_RawFile::Load(RawFile** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varRawFilePtr = pAsset;
    LoadPtr_RawFile(false);
    

    
    return m_asset_info;
}

void Loader_RawFile::Load_RawFile(const bool atStreamStart)
{
    assert(varRawFile != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<RawFile>(varRawFile, "RawFile"); // Size: 12
        EndianSwap(*varRawFile, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varRawFile->name;
    LoadXString(false);
    
    if (varRawFile->buffer)
    {
        varRawFile->buffer = m_stream.Alloc<const char>(1, &(varRawFile->buffer), "const char");
        const auto arrayPointerCount = static_cast<size_t>(varRawFile->len + 1);
        m_stream.Load<const char>(varRawFile->buffer, "const char", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_RawFile::LoadPtr_RawFile(const bool atStreamStart)
{
    assert(varRawFilePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<RawFile*>(varRawFilePtr, "RawFile*");
        EndianSwap(*varRawFilePtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varRawFilePtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varRawFilePtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varRawFilePtr = m_stream.Alloc<RawFile>(4, &(*varRawFilePtr), "RawFile");
            
            RawFile** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<RawFile>();
            
            varRawFile = *varRawFilePtr;
            Load_RawFile(true);
            
            LoadAsset_RawFile(varRawFilePtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varRawFilePtr;
        }
        else
        {
            *varRawFilePtr = m_stream.ConvertOffsetToAliasNative(*varRawFilePtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_RawFile::LoadAsset_RawFile(RawFile** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetRawFile>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T4Xenon;

Loader_snd_alias_list_t::Loader_snd_alias_list_t(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetSound::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varsnd_alias_list_t = nullptr;
    varsnd_alias_list_tPtr = nullptr;
    
    varsnd_alias_t = nullptr;
    varSoundFile = nullptr;
    varSoundFileRef = nullptr;
    varStreamedSound = nullptr;
    varStreamFileName = nullptr;
    varPrimedSound = nullptr;
}

XAssetInfo<snd_alias_list_t>* Loader_snd_alias_list_t::Load(snd_alias_list_t** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varsnd_alias_list_tPtr = pAsset;
    LoadPtr_snd_alias_list_t(false);
    

    
    return m_asset_info;
}

void Loader_snd_alias_list_t::LoadArray_snd_alias_t(const bool atStreamStart, const size_t count)
{
    assert(varsnd_alias_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_t>(varsnd_alias_t, "snd_alias_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varsnd_alias_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varsnd_alias_t;
    for (size_t index = 0; index < count; index++)
    {
        varsnd_alias_t = var;
        Load_snd_alias_t(false);
        var++;
    }
}

void Loader_snd_alias_list_t::Load_snd_alias_t(const bool atStreamStart)
{
    assert(varsnd_alias_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_t>(varsnd_alias_t, "snd_alias_t"); // Size: 184
        EndianSwap(*varsnd_alias_t, EndianOperation::Decode);
    }
    
    varXString = &varsnd_alias_t->aliasName;
    LoadXString(false);
    
    varXString = &varsnd_alias_t->subtitle;
    LoadXString(false);
    
    varXString = &varsnd_alias_t->secondaryAliasName;
    LoadXString(false);
    
    varXString = &varsnd_alias_t->chainAliasName;
    LoadXString(false);
    
    if (varsnd_alias_t->soundFile)
    {
        const auto zonePtrType = GetZonePointerType(varsnd_alias_t->soundFile);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varsnd_alias_t->soundFile = m_stream.Alloc<SoundFile>(4, &(varsnd_alias_t->soundFile), "SoundFile");
            varSoundFile = varsnd_alias_t->soundFile;
            Load_SoundFile(true);
        }
        else
        {
            varsnd_alias_t->soundFile = m_stream.ConvertOffsetToPointerNative(varsnd_alias_t->soundFile);
        }
    }
}

void Loader_snd_alias_list_t::Load_SoundFile(const bool atStreamStart)
{
    assert(varSoundFile != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFile>(varSoundFile, "SoundFile"); // Size: 20
        EndianSwap(*varSoundFile, EndianOperation::Decode);
    }
    
    varSoundFileRef = &varSoundFile->u;
    Load_SoundFileRef(false);
}

void Loader_snd_alias_list_t::Load_SoundFileRef(const bool atStreamStart)
{
    assert(varSoundFileRef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFileRef>(varSoundFileRef, "SoundFileRef"); // Size: 16
        EndianSwap(*varSoundFileRef, EndianOperation::Decode);
    }
    
    if (varSoundFile->type == SAT_LOADED)
    {
        if (varSoundFileRef->loadSnd)
        {
            Loader_LoadedSound loader(m_zone, m_stream);
            loader.Load(&varSoundFileRef->loadSnd);
        }
    }
    else
    {
        varStreamedSound = &varSoundFileRef->streamSnd;
        Load_StreamedSound(false);
    }
}

void Loader_snd_alias_list_t::Load_StreamedSound(const bool atStreamStart)
{
    assert(varStreamedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StreamedSound>(varStreamedSound, "StreamedSound"); // Size: 16
        EndianSwap(*varStreamedSound, EndianOperation::Decode);
    }
    
    varStreamFileName = &varStreamedSound->filename;
    Load_StreamFileName(false);
    
    if (varStreamedSound->primeSnd)
    {
        const auto zonePtrType = GetZonePointerType(varStreamedSound->primeSnd);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varStreamedSound->primeSnd = m_stream.Alloc<PrimedSound>(4, &(varStreamedSound->primeSnd), "PrimedSound");
            varPrimedSound = varStreamedSound->primeSnd;
            Load_PrimedSound(true);
        }
        else
        {
            varStreamedSound->primeSnd = m_stream.ConvertOffsetToPointerNative(varStreamedSound->primeSnd);
        }
    }
}

void Loader_snd_alias_list_t::Load_StreamFileName(const bool atStreamStart)
{
    assert(varStreamFileName != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StreamFileName>(varStreamFileName, "StreamFileName"); // Size: 12
        EndianSwap(*varStreamFileName, EndianOperation::Decode);
    }
    
    varXString = &varStreamFileName->dir;
    LoadXString(false);
    
    varXString = &varStreamFileName->name;
    LoadXString(false);
}

void Loader_snd_alias_list_t::Load_PrimedSound(const bool atStreamStart)
{
    assert(varPrimedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PrimedSound>(varPrimedSound, "PrimedSound"); // Size: 12
        EndianSwap(*varPrimedSound, EndianOperation::Decode);
    }
    
    varXString = &varPrimedSound->name;
    LoadXString(false);
    
    m_stream.PushBlock(XFILE_BLOCK_LARGE);
    if (varPrimedSound->buffer)
    {
        const auto zonePtrType = GetZonePointerType(varPrimedSound->buffer);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varPrimedSound->buffer = m_stream.Alloc<unsigned char>(2048, &(varPrimedSound->buffer), "unsigned char");
            const auto arrayPointerCount = static_cast<size_t>(varPrimedSound->size);
            m_stream.Load<unsigned char>(varPrimedSound->buffer, "unsigned char", arrayPointerCount);
        }
        else
        {
            varPrimedSound->buffer = m_stream.ConvertOffsetToPointerNative(varPrimedSound->buffer);
        }
    }
    m_stream.PopBlock();
}

void Loader_snd_alias_list_t::Load_snd_alias_list_t(const bool atStreamStart)
{
    assert(varsnd_alias_list_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_list_t>(varsnd_alias_list_t, "snd_alias_list_t"); // Size: 12
        EndianSwap(*varsnd_alias_list_t, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varsnd_alias_list_t->aliasName;
    LoadXString(false);
    
    if (varsnd_alias_list_t->head)
    {
        const auto zonePtrType = GetZonePointerType(varsnd_alias_list_t->head);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varsnd_alias_list_t->head = m_stream.Alloc<snd_alias_t>(4, &(varsnd_alias_list_t->head), "snd_alias_t");
            const auto arrayPointerCount = static_cast<size_t>(varsnd_alias_list_t->count);
            varsnd_alias_t = varsnd_alias_list_t->head;
            LoadArray_snd_alias_t(true, arrayPointerCount);
        }
        else
        {
            varsnd_alias_list_t->head = m_stream.ConvertOffsetToPointerNative(varsnd_alias_list_t->head);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_snd_alias_list_t::LoadPtr_snd_alias_list_t(const bool atStreamStart)
{
    assert(varsnd_alias_list_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_list_t*>(varsnd_alias_list_tPtr, "snd_alias_list_t*");
        EndianSwap(*varsnd_alias_list_tPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varsnd_alias_list_tPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varsnd_alias_list_tPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varsnd_alias_list_tPtr = m_stream.Alloc<snd_alias_list_t>(4, &(*varsnd_alias_list_tPtr), "snd_alias_list_t");
            
            snd_alias_list_t** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<snd_alias_list_t>();
            
            varsnd_alias_list_t = *varsnd_alias_list_tPtr;
            Load_snd_alias_list_t(true);
            
            LoadAsset_snd_alias_list_t(varsnd_alias_list_tPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varsnd_alias_list_tPtr;
        }
        else
        {
            *varsnd_alias_list_tPtr = m_stream.ConvertOffsetToAliasNative(*varsnd_alias_list_tPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_snd_alias_list_t::LoadAsset_snd_alias_list_t(snd_alias_list_t** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetSound>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_SndDriverGlobals::Loader_SndDriverGlobals(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetSndDriverGlobals::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varSndDriverGlobals = nullptr;
    varSndDriverGlobalsPtr = nullptr;
    
}

XAssetInfo<SndDriverGlobals>* Loader_SndDriverGlobals::Load(SndDriverGlobals** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varSndDriverGlobalsPtr = pAsset;
    LoadPtr_SndDriverGlobals(false);
    

    
    return m_asset_info;
}

void Loader_SndDriverGlobals::Load_SndDriverGlobals(const bool atStreamStart)
{
    assert(varSndDriverGlobals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndDriverGlobals>(varSndDriverGlobals, "SndDriverGlobals"); // Size: 23556
        EndianSwap(*varSndDriverGlobals, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varSndDriverGlobals->name;
    LoadXString(false);
    
    m_stream.PopBlock();
}

void Loader_SndDriverGlobals::LoadPtr_SndDriverGlobals(const bool atStreamStart)
{
    assert(varSndDriverGlobalsPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndDriverGlobals*>(varSndDriverGlobalsPtr, "SndDriverGlobals*");
        EndianSwap(*varSndDriverGlobalsPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varSndDriverGlobalsPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varSndDriverGlobalsPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varSndDriverGlobalsPtr = m_stream.Alloc<SndDriverGlobals>(4, &(*varSndDriverGlobalsPtr), "SndDriverGlobals");
            
            SndDriverGlobals** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<SndDriverGlobals>();
            
            varSndDriverGlobals = *varSndDriverGlobalsPtr;
            Load_SndDriverGlobals(true);
            
            LoadAsset_SndDriverGlobals(varSndDriverGlobalsPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varSndDriverGlobalsPtr;
        }
        else
        {
            *varSndDriverGlobalsPtr = m_stream.ConvertOffsetToAliasNative(*varSndDriverGlobalsPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_SndDriverGlobals::LoadAsset_SndDriverGlobals(SndDriverGlobals** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetSndDriverGlobals>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_StringTable::Loader_StringTable(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetStringTable::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varStringTable = nullptr;
    varStringTablePtr = nullptr;
    
}

XAssetInfo<StringTable>* Loader_StringTable::Load(StringTable** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varStringTablePtr = pAsset;
    LoadPtr_StringTable(false);
    

    
    return m_asset_info;
}

void Loader_StringTable::Load_StringTable(const bool atStreamStart)
{
    assert(varStringTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StringTable>(varStringTable, "StringTable"); // Size: 16
        EndianSwap(*varStringTable, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varStringTable->name;
    LoadXString(false);
    
    if (varStringTable->values)
    {
        varStringTable->values = m_stream.Alloc<const char*>(4, &(varStringTable->values), "const char*");
        varXString = varStringTable->values;
        LoadXStringArray(true, varStringTable->columnCount * varStringTable->rowCount);
    }
    
    m_stream.PopBlock();
}

void Loader_StringTable::LoadPtr_StringTable(const bool atStreamStart)
{
    assert(varStringTablePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StringTable*>(varStringTablePtr, "StringTable*");
        EndianSwap(*varStringTablePtr);
    }
    
    if (*varStringTablePtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varStringTablePtr);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            *varStringTablePtr = m_stream.Alloc<StringTable>(4, &(*varStringTablePtr), "StringTable");
            
            varStringTable = *varStringTablePtr;
            Load_StringTable(true);
            
            LoadAsset_StringTable(varStringTablePtr);
        }
        else
        {
            *varStringTablePtr = m_stream.ConvertOffsetToPointerNative(*varStringTablePtr);
        }
    }
}

void Loader_StringTable::LoadAsset_StringTable(StringTable** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetStringTable>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:








using namespace T4Xenon;

Loader_WeaponDef::Loader_WeaponDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetWeapon::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varWeaponDef = nullptr;
    varWeaponDefPtr = nullptr;
    
    varSndAliasCustom = nullptr;
    varsnd_alias_list_name = nullptr;
    varFlameTable = nullptr;
    varXModelPtr = nullptr;
}

XAssetInfo<WeaponDef>* Loader_WeaponDef::Load(WeaponDef** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varWeaponDefPtr = pAsset;
    LoadPtr_WeaponDef(false);
    

    
    return m_asset_info;
}

void Loader_WeaponDef::LoadPtrArray_XModel(const bool atStreamStart, const size_t count)
{
    assert(varXModelPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModel*>(varXModelPtr, "XModel*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varXModelPtr[index]);
        }
    }
    
    XModel** var = varXModelPtr;
    for (size_t index = 0; index < count; index++)
    {
        varXModelPtr = var;
        if (*varXModelPtr)
        {
            Loader_XModel loader(m_zone, m_stream);
            loader.Load(varXModelPtr);
        }
        
        var++;
    }
}

void Loader_WeaponDef::LoadArray_SndAliasCustom(const bool atStreamStart, const size_t count)
{
    assert(varSndAliasCustom != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndAliasCustom>(varSndAliasCustom, "SndAliasCustom", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varSndAliasCustom[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varSndAliasCustom;
    for (size_t index = 0; index < count; index++)
    {
        varSndAliasCustom = var;
        Load_SndAliasCustom(false);
        var++;
    }
}

void Loader_WeaponDef::Load_SndAliasCustom(const bool atStreamStart)
{
    assert(varSndAliasCustom != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndAliasCustom>(varSndAliasCustom, "SndAliasCustom"); // Size: 4
        EndianSwap(*varSndAliasCustom, EndianOperation::Decode);
    }
    
    if (varSndAliasCustom->name)
    {
        const auto zonePtrType = GetZonePointerType(varSndAliasCustom->name);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varSndAliasCustom->name = m_stream.Alloc<snd_alias_list_name>(4, &(varSndAliasCustom->name), "snd_alias_list_name");
            varsnd_alias_list_name = varSndAliasCustom->name;
            Load_snd_alias_list_name(true);
        }
        else
        {
            varSndAliasCustom->name = m_stream.ConvertOffsetToPointerNative(varSndAliasCustom->name);
        }
    }
}

void Loader_WeaponDef::Load_snd_alias_list_name(const bool atStreamStart)
{
    assert(varsnd_alias_list_name != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_list_name>(varsnd_alias_list_name, "snd_alias_list_name"); // Size: 4
        EndianSwap(*varsnd_alias_list_name, EndianOperation::Decode);
    }
    
    varXString = &varsnd_alias_list_name->soundName;
    LoadXString(false);
}

void Loader_WeaponDef::Load_FlameTable(const bool atStreamStart)
{
    assert(varFlameTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FlameTable>(varFlameTable, "FlameTable"); // Size: 476
        EndianSwap(*varFlameTable, EndianOperation::Decode);
    }
    
    varXString = &varFlameTable->name;
    LoadXString(false);
    
    if (varFlameTable->fire)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->fire);
    }
    
    if (varFlameTable->smoke)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->smoke);
    }
    
    if (varFlameTable->heat)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->heat);
    }
    
    if (varFlameTable->drips)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->drips);
    }
    
    if (varFlameTable->streamFuel)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->streamFuel);
    }
    
    if (varFlameTable->streamFuel2)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->streamFuel2);
    }
    
    if (varFlameTable->streamFlame)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->streamFlame);
    }
    
    if (varFlameTable->streamFlame2)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varFlameTable->streamFlame2);
    }
    
    varSndAliasCustom = &varFlameTable->flameOffLoopSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varFlameTable->flameIgniteSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varFlameTable->flameOnLoopSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varFlameTable->flameCooldownSound;
    Load_SndAliasCustom(false);
}

void Loader_WeaponDef::Load_WeaponDef(const bool atStreamStart)
{
    assert(varWeaponDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<WeaponDef>(varWeaponDef, "WeaponDef"); // Size: 2476
        EndianSwap(*varWeaponDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varWeaponDef->szInternalName;
    LoadXString(false);
    
    varXString = &varWeaponDef->szDisplayName;
    LoadXString(false);
    
    varXString = &varWeaponDef->szOverlayName;
    LoadXString(false);
    
    varXModelPtr = varWeaponDef->gunXModel;
    LoadPtrArray_XModel(false, 16);
    
    if (varWeaponDef->handXModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->handXModel);
    }
    
    varXString = varWeaponDef->szXAnims;
    LoadXStringArray(false, 35);
    
    varXString = &varWeaponDef->szModeName;
    LoadXString(false);
    
    if (varWeaponDef->viewFlashEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->viewFlashEffect);
    }
    
    if (varWeaponDef->worldFlashEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->worldFlashEffect);
    }
    
    varSndAliasCustom = &varWeaponDef->pickupSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->pickupSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->ammoPickupSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->ammoPickupSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->projectileSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->pullbackSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->pullbackSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireLoopSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireLoopSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireStopSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireStopSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireLastSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->fireLastSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->emptyFireSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->emptyFireSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->crackSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->whizbySound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->meleeSwipeSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->meleeSwipeSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->meleeHitSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->meleeMissSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->rechamberSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->rechamberSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadEmptySound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadEmptySoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadStartSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadStartSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadEndSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->reloadEndSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->rotateLoopSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->rotateLoopSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->deploySound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->deploySoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->finishDeploySound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->finishDeploySoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->breakdownSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->breakdownSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->finishBreakdownSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->finishBreakdownSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->detonateSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->detonateSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->nightVisionWearSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->nightVisionWearSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->nightVisionRemoveSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->nightVisionRemoveSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->altSwitchSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->altSwitchSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->raiseSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->raiseSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->firstRaiseSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->firstRaiseSoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->putawaySound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->putawaySoundPlayer;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->overheatSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->overheatSoundPlayer;
    Load_SndAliasCustom(false);
    
    if (varWeaponDef->bounceSound)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->bounceSound);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->bounceSound = m_stream.Alloc<SndAliasCustom>(4, &(varWeaponDef->bounceSound), "SndAliasCustom");
            const auto arrayPointerCount = static_cast<size_t>(SURF_TYPE_NUM);
            varSndAliasCustom = varWeaponDef->bounceSound;
            LoadArray_SndAliasCustom(true, arrayPointerCount);
        }
        else
        {
            varWeaponDef->bounceSound = m_stream.ConvertOffsetToPointerNative(varWeaponDef->bounceSound);
        }
    }
    
    varXString = &varWeaponDef->standMountedWeapdef;
    LoadXString(false);
    
    varXString = &varWeaponDef->crouchMountedWeapdef;
    LoadXString(false);
    
    varXString = &varWeaponDef->proneMountedWeapdef;
    LoadXString(false);
    
    if (varWeaponDef->viewShellEjectEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->viewShellEjectEffect);
    }
    
    if (varWeaponDef->worldShellEjectEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->worldShellEjectEffect);
    }
    
    if (varWeaponDef->viewLastShotEjectEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->viewLastShotEjectEffect);
    }
    
    if (varWeaponDef->worldLastShotEjectEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->worldLastShotEjectEffect);
    }
    
    if (varWeaponDef->reticleCenter)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->reticleCenter);
    }
    
    if (varWeaponDef->reticleSide)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->reticleSide);
    }
    
    varXModelPtr = varWeaponDef->worldModel;
    LoadPtrArray_XModel(false, 16);
    
    if (varWeaponDef->worldClipModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->worldClipModel);
    }
    
    if (varWeaponDef->rocketModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->rocketModel);
    }
    
    if (varWeaponDef->knifeModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->knifeModel);
    }
    
    if (varWeaponDef->worldKnifeModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->worldKnifeModel);
    }
    
    if (varWeaponDef->mountedModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->mountedModel);
    }
    
    if (varWeaponDef->hudIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->hudIcon);
    }
    
    if (varWeaponDef->ammoCounterIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->ammoCounterIcon);
    }
    
    varXString = &varWeaponDef->szAmmoName;
    LoadXString(false);
    
    varXString = &varWeaponDef->szClipName;
    LoadXString(false);
    
    varXString = &varWeaponDef->szSharedAmmoCapName;
    LoadXString(false);
    
    if (varWeaponDef->overlayMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->overlayMaterial);
    }
    
    if (varWeaponDef->overlayMaterialLowRes)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->overlayMaterialLowRes);
    }
    
    if (varWeaponDef->killIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->killIcon);
    }
    
    if (varWeaponDef->dpadIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->dpadIcon);
    }
    
    varXString = &varWeaponDef->szAltWeaponName;
    LoadXString(false);
    
    if (varWeaponDef->projectileModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projectileModel);
    }
    
    if (varWeaponDef->projExplosionEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projExplosionEffect);
    }
    
    if (varWeaponDef->projDudEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projDudEffect);
    }
    
    varSndAliasCustom = &varWeaponDef->projExplosionSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->projDudSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->mortarShellSound;
    Load_SndAliasCustom(false);
    
    varSndAliasCustom = &varWeaponDef->tankShellSound;
    Load_SndAliasCustom(false);
    
    if (varWeaponDef->projTrailEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projTrailEffect);
    }
    
    if (varWeaponDef->projIgnitionEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projIgnitionEffect);
    }
    
    varSndAliasCustom = &varWeaponDef->projIgnitionSound;
    Load_SndAliasCustom(false);
    
    varXString = &varWeaponDef->aiVsAiAccuracyGraphName;
    LoadXString(false);
    
    if (varWeaponDef->aiVsAiAccuracyGraphKnots)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->aiVsAiAccuracyGraphKnots);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->aiVsAiAccuracyGraphKnots = m_stream.Alloc<vec2_t>(4, &(varWeaponDef->aiVsAiAccuracyGraphKnots), "vec2_t");
            const auto arrayPointerCount = static_cast<size_t>(varWeaponDef->aiVsAiAccuracyGraphKnotCount);
            m_stream.Load<vec2_t>(varWeaponDef->aiVsAiAccuracyGraphKnots, "vec2_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->aiVsAiAccuracyGraphKnots[index], EndianOperation::Decode);
            }
        }
        else
        {
            varWeaponDef->aiVsAiAccuracyGraphKnots = m_stream.ConvertOffsetToPointerNative(varWeaponDef->aiVsAiAccuracyGraphKnots);
        }
    }
    
    if (varWeaponDef->originalAiVsAiAccuracyGraphKnots)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->originalAiVsAiAccuracyGraphKnots);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->originalAiVsAiAccuracyGraphKnots = m_stream.Alloc<vec2_t>(4, &(varWeaponDef->originalAiVsAiAccuracyGraphKnots), "vec2_t");
            const auto arrayPointerCount = static_cast<size_t>(varWeaponDef->aiVsAiAccuracyGraphKnotCount);
            m_stream.Load<vec2_t>(varWeaponDef->originalAiVsAiAccuracyGraphKnots, "vec2_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->originalAiVsAiAccuracyGraphKnots[index], EndianOperation::Decode);
            }
        }
        else
        {
            varWeaponDef->originalAiVsAiAccuracyGraphKnots = m_stream.ConvertOffsetToPointerNative(varWeaponDef->originalAiVsAiAccuracyGraphKnots);
        }
    }
    
    varXString = &varWeaponDef->aiVsPlayerAccuracyGraphName;
    LoadXString(false);
    
    if (varWeaponDef->aiVsPlayerAccuracyGraphKnots)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->aiVsPlayerAccuracyGraphKnots);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->aiVsPlayerAccuracyGraphKnots = m_stream.Alloc<vec2_t>(4, &(varWeaponDef->aiVsPlayerAccuracyGraphKnots), "vec2_t");
            const auto arrayPointerCount = static_cast<size_t>(varWeaponDef->aiVsPlayerAccuracyGraphKnotCount);
            m_stream.Load<vec2_t>(varWeaponDef->aiVsPlayerAccuracyGraphKnots, "vec2_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->aiVsPlayerAccuracyGraphKnots[index], EndianOperation::Decode);
            }
        }
        else
        {
            varWeaponDef->aiVsPlayerAccuracyGraphKnots = m_stream.ConvertOffsetToPointerNative(varWeaponDef->aiVsPlayerAccuracyGraphKnots);
        }
    }
    
    if (varWeaponDef->originalAiVsPlayerAccuracyGraphKnots)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->originalAiVsPlayerAccuracyGraphKnots);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->originalAiVsPlayerAccuracyGraphKnots = m_stream.Alloc<vec2_t>(4, &(varWeaponDef->originalAiVsPlayerAccuracyGraphKnots), "vec2_t");
            const auto arrayPointerCount = static_cast<size_t>(varWeaponDef->aiVsPlayerAccuracyGraphKnotCount);
            m_stream.Load<vec2_t>(varWeaponDef->originalAiVsPlayerAccuracyGraphKnots, "vec2_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->originalAiVsPlayerAccuracyGraphKnots[index], EndianOperation::Decode);
            }
        }
        else
        {
            varWeaponDef->originalAiVsPlayerAccuracyGraphKnots = m_stream.ConvertOffsetToPointerNative(varWeaponDef->originalAiVsPlayerAccuracyGraphKnots);
        }
    }
    
    varXString = &varWeaponDef->szUseHintString;
    LoadXString(false);
    
    varXString = &varWeaponDef->dropHintString;
    LoadXString(false);
    
    varXString = &varWeaponDef->szScript;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireRumble;
    LoadXString(false);
    
    varXString = &varWeaponDef->meleeImpactRumble;
    LoadXString(false);
    
    varXString = &varWeaponDef->flameTableFirstPerson;
    LoadXString(false);
    
    varXString = &varWeaponDef->flameTableThirdPerson;
    LoadXString(false);
    
    if (varWeaponDef->flameTableFirstPersonPtr)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->flameTableFirstPersonPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->flameTableFirstPersonPtr = m_stream.Alloc<FlameTable>(4, &(varWeaponDef->flameTableFirstPersonPtr), "FlameTable");
            varFlameTable = varWeaponDef->flameTableFirstPersonPtr;
            Load_FlameTable(true);
        }
        else
        {
            varWeaponDef->flameTableFirstPersonPtr = m_stream.ConvertOffsetToPointerNative(varWeaponDef->flameTableFirstPersonPtr);
        }
    }
    
    if (varWeaponDef->flameTableThirdPersonPtr)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->flameTableThirdPersonPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->flameTableThirdPersonPtr = m_stream.Alloc<FlameTable>(4, &(varWeaponDef->flameTableThirdPersonPtr), "FlameTable");
            varFlameTable = varWeaponDef->flameTableThirdPersonPtr;
            Load_FlameTable(true);
        }
        else
        {
            varWeaponDef->flameTableThirdPersonPtr = m_stream.ConvertOffsetToPointerNative(varWeaponDef->flameTableThirdPersonPtr);
        }
    }
    
    if (varWeaponDef->tagFx_preparationEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->tagFx_preparationEffect);
    }
    
    if (varWeaponDef->tagFlash_preparationEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->tagFlash_preparationEffect);
    }
    
    m_stream.PopBlock();
}

void Loader_WeaponDef::LoadPtr_WeaponDef(const bool atStreamStart)
{
    assert(varWeaponDefPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<WeaponDef*>(varWeaponDefPtr, "WeaponDef*");
        EndianSwap(*varWeaponDefPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varWeaponDefPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varWeaponDefPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varWeaponDefPtr = m_stream.Alloc<WeaponDef>(4, &(*varWeaponDefPtr), "WeaponDef");
            
            WeaponDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<WeaponDef>();
            
            varWeaponDef = *varWeaponDefPtr;
            Load_WeaponDef(true);
            
            LoadAsset_WeaponDef(varWeaponDefPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varWeaponDefPtr;
        }
        else
        {
            *varWeaponDefPtr = m_stream.ConvertOffsetToAliasNative(*varWeaponDefPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_WeaponDef::LoadAsset_WeaponDef(WeaponDef** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetWeapon>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T4Xenon;

Loader_XAnimParts::Loader_XAnimParts(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetXAnim::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varXAnimParts = nullptr;
    varXAnimPartsPtr = nullptr;
    
    varXAnimNotifyInfo = nullptr;
    varXAnimDeltaPart = nullptr;
    varXAnimPartTrans = nullptr;
    varXAnimPartTransData = nullptr;
    varXAnimPartTransFrames = nullptr;
    varXAnimDynamicIndicesTrans = nullptr;
    varXAnimDynamicFrames = nullptr;
    varXAnimDeltaPartQuat = nullptr;
    varXAnimDeltaPartQuatData = nullptr;
    varXAnimDeltaPartQuatDataFrames = nullptr;
    varXAnimDynamicIndicesQuat = nullptr;
    varXAnimIndices = nullptr;
}

XAssetInfo<XAnimParts>* Loader_XAnimParts::Load(XAnimParts** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varXAnimPartsPtr = pAsset;
    LoadPtr_XAnimParts(false);
    

    
    return m_asset_info;
}

void Loader_XAnimParts::LoadArray_XAnimNotifyInfo(const bool atStreamStart, const size_t count)
{
    assert(varXAnimNotifyInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimNotifyInfo>(varXAnimNotifyInfo, "XAnimNotifyInfo", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varXAnimNotifyInfo[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varXAnimNotifyInfo;
    for (size_t index = 0; index < count; index++)
    {
        varXAnimNotifyInfo = var;
        Load_XAnimNotifyInfo(false);
        var++;
    }
}

void Loader_XAnimParts::Load_XAnimNotifyInfo(const bool atStreamStart)
{
    assert(varXAnimNotifyInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimNotifyInfo>(varXAnimNotifyInfo, "XAnimNotifyInfo"); // Size: 8
        EndianSwap(*varXAnimNotifyInfo, EndianOperation::Decode);
    }
}

void Loader_XAnimParts::Load_XAnimDeltaPart(const bool atStreamStart)
{
    assert(varXAnimDeltaPart != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimDeltaPart>(varXAnimDeltaPart, "XAnimDeltaPart"); // Size: 8
        EndianSwap(*varXAnimDeltaPart, EndianOperation::Decode);
    }
    
    if (varXAnimDeltaPart->trans)
    {
        varXAnimDeltaPart->trans = m_stream.Alloc<XAnimPartTrans>(4, &(varXAnimDeltaPart->trans), "XAnimPartTrans");
        varXAnimPartTrans = varXAnimDeltaPart->trans;
        Load_XAnimPartTrans(true);
    }
    
    if (varXAnimDeltaPart->quat)
    {
        varXAnimDeltaPart->quat = m_stream.Alloc<XAnimDeltaPartQuat>(4, &(varXAnimDeltaPart->quat), "XAnimDeltaPartQuat");
        varXAnimDeltaPartQuat = varXAnimDeltaPart->quat;
        Load_XAnimDeltaPartQuat(true);
    }
}

void Loader_XAnimParts::Load_XAnimPartTrans(const bool atStreamStart)
{
    assert(varXAnimPartTrans != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimPartTrans>(varXAnimPartTrans, "XAnimPartTrans", offsetof(XAnimPartTrans, u));
        EndianSwapPartial(*varXAnimPartTrans, offsetof(XAnimPartTrans, u), EndianOperation::Decode);
    }
    
    varXAnimPartTransData = &varXAnimPartTrans->u;
    Load_XAnimPartTransData(true);
}

void Loader_XAnimParts::Load_XAnimPartTransData(const bool atStreamStart)
{
    assert(varXAnimPartTransData != nullptr);
    assert(atStreamStart);
    
    if (varXAnimPartTrans->size > 0)
    {
        varXAnimPartTransFrames = &varXAnimPartTransData->frames;
        Load_XAnimPartTransFrames(true);
    }
    else
    {
        m_stream.Load<vec3_t>(&varXAnimPartTransData->frame0, "vec3_t");
        EndianSwap(varXAnimPartTransData->frame0, EndianOperation::Decode);
    }
}

void Loader_XAnimParts::Load_XAnimPartTransFrames(const bool atStreamStart)
{
    assert(varXAnimPartTransFrames != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimPartTransFrames>(varXAnimPartTransFrames, "XAnimPartTransFrames", offsetof(XAnimPartTransFrames, indices));
        EndianSwapPartial(*varXAnimPartTransFrames, offsetof(XAnimPartTransFrames, indices), EndianOperation::Decode);
    }
    
    varXAnimDynamicIndicesTrans = &varXAnimPartTransFrames->indices;
    Load_XAnimDynamicIndicesTrans(true);
    
    varXAnimDynamicFrames = &varXAnimPartTransFrames->frames;
    Load_XAnimDynamicFrames(false);
}

void Loader_XAnimParts::Load_XAnimDynamicIndicesTrans(const bool atStreamStart)
{
    assert(varXAnimDynamicIndicesTrans != nullptr);
    assert(atStreamStart);
    
    if (varXAnimParts->numframes < 256)
    {
        m_stream.Load<std::uint8_t>(varXAnimDynamicIndicesTrans->_1, "std::uint8_t", varXAnimPartTrans->size + 1);
    }
    else
    {
        m_stream.Load<std::uint16_t>(varXAnimDynamicIndicesTrans->_2, "std::uint16_t", varXAnimPartTrans->size + 1);
        for (size_t index = 0; index < static_cast<size_t>(varXAnimPartTrans->size + 1); index++)
        {
            EndianSwap(varXAnimDynamicIndicesTrans->_2[index]);
        }
    }
}

void Loader_XAnimParts::Load_XAnimDynamicFrames(const bool atStreamStart)
{
    assert(varXAnimDynamicFrames != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimDynamicFrames>(varXAnimDynamicFrames, "XAnimDynamicFrames"); // Size: 4
        EndianSwap(*varXAnimDynamicFrames, EndianOperation::Decode);
    }
    
    if (varXAnimPartTrans->smallTrans)
    {
        if (varXAnimDynamicFrames->_1)
        {
            varXAnimDynamicFrames->_1 = m_stream.Alloc<ByteVec>(1, &(varXAnimDynamicFrames->_1), "ByteVec");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimPartTrans->size + 1);
            m_stream.Load<ByteVec>(varXAnimDynamicFrames->_1, "ByteVec", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXAnimDynamicFrames->_1[index]);
            }
        }
    }
    else
    {
        if (varXAnimDynamicFrames->_2)
        {
            varXAnimDynamicFrames->_2 = m_stream.Alloc<UShortVec>(4, &(varXAnimDynamicFrames->_2), "UShortVec");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimPartTrans->size + 1);
            m_stream.Load<UShortVec>(varXAnimDynamicFrames->_2, "UShortVec", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXAnimDynamicFrames->_2[index]);
            }
        }
    }
}

void Loader_XAnimParts::Load_XAnimDeltaPartQuat(const bool atStreamStart)
{
    assert(varXAnimDeltaPartQuat != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimDeltaPartQuat>(varXAnimDeltaPartQuat, "XAnimDeltaPartQuat", offsetof(XAnimDeltaPartQuat, u));
        EndianSwapPartial(*varXAnimDeltaPartQuat, offsetof(XAnimDeltaPartQuat, u), EndianOperation::Decode);
    }
    
    varXAnimDeltaPartQuatData = &varXAnimDeltaPartQuat->u;
    Load_XAnimDeltaPartQuatData(true);
}

void Loader_XAnimParts::Load_XAnimDeltaPartQuatData(const bool atStreamStart)
{
    assert(varXAnimDeltaPartQuatData != nullptr);
    assert(atStreamStart);
    
    if (varXAnimDeltaPartQuat->size > 0)
    {
        varXAnimDeltaPartQuatDataFrames = &varXAnimDeltaPartQuatData->frames;
        Load_XAnimDeltaPartQuatDataFrames(true);
    }
    else
    {
        m_stream.Load<XQuat2>(&varXAnimDeltaPartQuatData->frame0, "XQuat2");
        EndianSwap(varXAnimDeltaPartQuatData->frame0, EndianOperation::Decode);
    }
}

void Loader_XAnimParts::Load_XAnimDeltaPartQuatDataFrames(const bool atStreamStart)
{
    assert(varXAnimDeltaPartQuatDataFrames != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimDeltaPartQuatDataFrames>(varXAnimDeltaPartQuatDataFrames, "XAnimDeltaPartQuatDataFrames", offsetof(XAnimDeltaPartQuatDataFrames, indices));
        EndianSwapPartial(*varXAnimDeltaPartQuatDataFrames, offsetof(XAnimDeltaPartQuatDataFrames, indices), EndianOperation::Decode);
    }
    
    varXAnimDynamicIndicesQuat = &varXAnimDeltaPartQuatDataFrames->indices;
    Load_XAnimDynamicIndicesQuat(true);
    
    if (varXAnimDeltaPartQuatDataFrames->frames)
    {
        varXAnimDeltaPartQuatDataFrames->frames = m_stream.Alloc<XQuat2>(4, &(varXAnimDeltaPartQuatDataFrames->frames), "XQuat2");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimDeltaPartQuat->size + 1);
        m_stream.Load<XQuat2>(varXAnimDeltaPartQuatDataFrames->frames, "XQuat2", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimDeltaPartQuatDataFrames->frames[index], EndianOperation::Decode);
        }
    }
}

void Loader_XAnimParts::Load_XAnimDynamicIndicesQuat(const bool atStreamStart)
{
    assert(varXAnimDynamicIndicesQuat != nullptr);
    assert(atStreamStart);
    
    if (varXAnimParts->numframes < 256)
    {
        m_stream.Load<std::uint8_t>(varXAnimDynamicIndicesQuat->_1, "std::uint8_t", varXAnimDeltaPartQuat->size + 1);
    }
    else
    {
        m_stream.Load<std::uint16_t>(varXAnimDynamicIndicesQuat->_2, "std::uint16_t", varXAnimDeltaPartQuat->size + 1);
        for (size_t index = 0; index < static_cast<size_t>(varXAnimDeltaPartQuat->size + 1); index++)
        {
            EndianSwap(varXAnimDynamicIndicesQuat->_2[index]);
        }
    }
}

void Loader_XAnimParts::Load_XAnimIndices(const bool atStreamStart)
{
    assert(varXAnimIndices != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimIndices>(varXAnimIndices, "XAnimIndices"); // Size: 4
        EndianSwap(*varXAnimIndices, EndianOperation::Decode);
    }
    
    if (varXAnimParts->numframes < 256)
    {
        if (varXAnimIndices->_1)
        {
            varXAnimIndices->_1 = m_stream.Alloc<std::uint8_t>(1, &(varXAnimIndices->_1), "std::uint8_t");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->indexCount);
            m_stream.Load<std::uint8_t>(varXAnimIndices->_1, "std::uint8_t", arrayPointerCount);
        }
    }
    else
    {
        if (varXAnimIndices->_2)
        {
            varXAnimIndices->_2 = m_stream.Alloc<std::uint16_t>(2, &(varXAnimIndices->_2), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->indexCount);
            m_stream.Load<std::uint16_t>(varXAnimIndices->_2, "std::uint16_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXAnimIndices->_2[index]);
            }
        }
    }
}

void Loader_XAnimParts::Load_XAnimParts(const bool atStreamStart)
{
    assert(varXAnimParts != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimParts>(varXAnimParts, "XAnimParts"); // Size: 92
        EndianSwap(*varXAnimParts, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varXAnimParts->name;
    LoadXString(false);
    
    if (varXAnimParts->names)
    {
        varXAnimParts->names = m_stream.Alloc<ScriptString>(2, &(varXAnimParts->names), "ScriptString");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->boneCount[11]);
        m_stream.Load<ScriptString>(varXAnimParts->names, "ScriptString", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimParts->names[index]);
        }
    }
    
    if (varXAnimParts->notify)
    {
        varXAnimParts->notify = m_stream.Alloc<XAnimNotifyInfo>(4, &(varXAnimParts->notify), "XAnimNotifyInfo");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->notifyCount);
        varXAnimNotifyInfo = varXAnimParts->notify;
        LoadArray_XAnimNotifyInfo(true, arrayPointerCount);
    }
    
    if (varXAnimParts->deltaPart)
    {
        varXAnimParts->deltaPart = m_stream.Alloc<XAnimDeltaPart>(4, &(varXAnimParts->deltaPart), "XAnimDeltaPart");
        varXAnimDeltaPart = varXAnimParts->deltaPart;
        Load_XAnimDeltaPart(true);
    }
    
    if (varXAnimParts->dataByte)
    {
        varXAnimParts->dataByte = m_stream.Alloc<std::uint8_t>(1, &(varXAnimParts->dataByte), "std::uint8_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataByteCount);
        m_stream.Load<std::uint8_t>(varXAnimParts->dataByte, "std::uint8_t", arrayPointerCount);
    }
    
    if (varXAnimParts->dataShort)
    {
        varXAnimParts->dataShort = m_stream.Alloc<std::int16_t>(2, &(varXAnimParts->dataShort), "std::int16_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataShortCount);
        m_stream.Load<std::int16_t>(varXAnimParts->dataShort, "std::int16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimParts->dataShort[index]);
        }
    }
    
    if (varXAnimParts->dataInt)
    {
        varXAnimParts->dataInt = m_stream.Alloc<int>(4, &(varXAnimParts->dataInt), "int");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataIntCount);
        m_stream.Load<int>(varXAnimParts->dataInt, "int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimParts->dataInt[index]);
        }
    }
    
    if (varXAnimParts->randomDataShort)
    {
        varXAnimParts->randomDataShort = m_stream.Alloc<std::int16_t>(2, &(varXAnimParts->randomDataShort), "std::int16_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->randomDataShortCount);
        m_stream.Load<std::int16_t>(varXAnimParts->randomDataShort, "std::int16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimParts->randomDataShort[index]);
        }
    }
    
    if (varXAnimParts->randomDataByte)
    {
        varXAnimParts->randomDataByte = m_stream.Alloc<std::uint8_t>(1, &(varXAnimParts->randomDataByte), "std::uint8_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->randomDataByteCount);
        m_stream.Load<std::uint8_t>(varXAnimParts->randomDataByte, "std::uint8_t", arrayPointerCount);
    }
    
    if (varXAnimParts->randomDataInt)
    {
        varXAnimParts->randomDataInt = m_stream.Alloc<int>(4, &(varXAnimParts->randomDataInt), "int");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->randomDataIntCount);
        m_stream.Load<int>(varXAnimParts->randomDataInt, "int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimParts->randomDataInt[index]);
        }
    }
    
    varXAnimIndices = &varXAnimParts->indices;
    Load_XAnimIndices(false);
    
    m_stream.PopBlock();
}

void Loader_XAnimParts::LoadPtr_XAnimParts(const bool atStreamStart)
{
    assert(varXAnimPartsPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimParts*>(varXAnimPartsPtr, "XAnimParts*");
        EndianSwap(*varXAnimPartsPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varXAnimPartsPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varXAnimPartsPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varXAnimPartsPtr = m_stream.Alloc<XAnimParts>(4, &(*varXAnimPartsPtr), "XAnimParts");
            
            XAnimParts** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<XAnimParts>();
            
            varXAnimParts = *varXAnimPartsPtr;
            Load_XAnimParts(true);
            
            LoadAsset_XAnimParts(varXAnimPartsPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varXAnimPartsPtr;
        }
        else
        {
            *varXAnimPartsPtr = m_stream.ConvertOffsetToAliasNative(*varXAnimPartsPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_XAnimParts::LoadAsset_XAnimParts(XAnimParts** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetXAnim>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:








using namespace T4Xenon;

Loader_XModel::Loader_XModel(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetXModel::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varXModel = nullptr;
    varXModelPtr = nullptr;
    
    varXSurface = nullptr;
    varXSurfaceVertexInfo = nullptr;
    varXRigidVertList = nullptr;
    varXSurfaceCollisionTree = nullptr;
    varXModelStreamInfo = nullptr;
    varPhysGeomList = nullptr;
    varPhysGeomInfo = nullptr;
    varBrushWrapper = nullptr;
    varcbrushside_t = nullptr;
    varMaterialPtr = nullptr;
}

XAssetInfo<XModel>* Loader_XModel::Load(XModel** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varXModelPtr = pAsset;
    LoadPtr_XModel(false);
    

    
    return m_asset_info;
}

void Loader_XModel::LoadPtrArray_Material(const bool atStreamStart, const size_t count)
{
    assert(varMaterialPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Material*>(varMaterialPtr, "Material*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMaterialPtr[index]);
        }
    }
    
    Material** var = varMaterialPtr;
    for (size_t index = 0; index < count; index++)
    {
        varMaterialPtr = var;
        if (*varMaterialPtr)
        {
            Loader_Material loader(m_zone, m_stream);
            loader.Load(varMaterialPtr);
        }
        
        var++;
    }
}

void Loader_XModel::LoadArray_XSurface(const bool atStreamStart, const size_t count)
{
    assert(varXSurface != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XSurface>(varXSurface, "XSurface", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varXSurface[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varXSurface;
    for (size_t index = 0; index < count; index++)
    {
        varXSurface = var;
        Load_XSurface(false);
        var++;
    }
}

void Loader_XModel::LoadArray_XRigidVertList(const bool atStreamStart, const size_t count)
{
    assert(varXRigidVertList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XRigidVertList>(varXRigidVertList, "XRigidVertList", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varXRigidVertList[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varXRigidVertList;
    for (size_t index = 0; index < count; index++)
    {
        varXRigidVertList = var;
        Load_XRigidVertList(false);
        var++;
    }
}

void Loader_XModel::LoadArray_PhysGeomInfo(const bool atStreamStart, const size_t count)
{
    assert(varPhysGeomInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysGeomInfo>(varPhysGeomInfo, "PhysGeomInfo", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varPhysGeomInfo[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varPhysGeomInfo;
    for (size_t index = 0; index < count; index++)
    {
        varPhysGeomInfo = var;
        Load_PhysGeomInfo(false);
        var++;
    }
}

void Loader_XModel::LoadArray_cbrushside_t(const bool atStreamStart, const size_t count)
{
    assert(varcbrushside_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cbrushside_t>(varcbrushside_t, "cbrushside_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varcbrushside_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varcbrushside_t;
    for (size_t index = 0; index < count; index++)
    {
        varcbrushside_t = var;
        Load_cbrushside_t(false);
        var++;
    }
}

void Loader_XModel::Load_XSurface(const bool atStreamStart)
{
    assert(varXSurface != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XSurface>(varXSurface, "XSurface"); // Size: 116
        EndianSwap(*varXSurface, EndianOperation::Decode);
    }
    
    varXSurfaceVertexInfo = &varXSurface->vertInfo;
    Load_XSurfaceVertexInfo(false);
    
    if (varXSurface->verts0)
    {
        const auto zonePtrType = GetZonePointerType(varXSurface->verts0);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXSurface->verts0 = m_stream.Alloc<GfxPackedVertex>(16, &(varXSurface->verts0), "GfxPackedVertex");
            const auto arrayPointerCount = static_cast<size_t>(varXSurface->vertCount);
            m_stream.Load<GfxPackedVertex>(varXSurface->verts0, "GfxPackedVertex", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXSurface->verts0[index], EndianOperation::Decode);
            }
        }
        else
        {
            varXSurface->verts0 = m_stream.ConvertOffsetToPointerNative(varXSurface->verts0);
        }
    }
    
    if (varXSurface->vertList)
    {
        const auto zonePtrType = GetZonePointerType(varXSurface->vertList);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXSurface->vertList = m_stream.Alloc<XRigidVertList>(4, &(varXSurface->vertList), "XRigidVertList");
            const auto arrayPointerCount = static_cast<size_t>(varXSurface->vertListCount);
            varXRigidVertList = varXSurface->vertList;
            LoadArray_XRigidVertList(true, arrayPointerCount);
        }
        else
        {
            varXSurface->vertList = m_stream.ConvertOffsetToPointerNative(varXSurface->vertList);
        }
    }
    
    if (varXSurface->triIndices)
    {
        const auto zonePtrType = GetZonePointerType(varXSurface->triIndices);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXSurface->triIndices = m_stream.Alloc<XSurfaceTri16>(16, &(varXSurface->triIndices), "XSurfaceTri16");
            const auto arrayPointerCount = static_cast<size_t>(varXSurface->triCount);
            m_stream.Load<XSurfaceTri16>(varXSurface->triIndices, "XSurfaceTri16", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXSurface->triIndices[index], EndianOperation::Decode);
            }
        }
        else
        {
            varXSurface->triIndices = m_stream.ConvertOffsetToPointerNative(varXSurface->triIndices);
        }
    }
}

void Loader_XModel::Load_XSurfaceVertexInfo(const bool atStreamStart)
{
    assert(varXSurfaceVertexInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XSurfaceVertexInfo>(varXSurfaceVertexInfo, "XSurfaceVertexInfo"); // Size: 12
        EndianSwap(*varXSurfaceVertexInfo, EndianOperation::Decode);
    }
    
    if (varXSurfaceVertexInfo->vertsBlend)
    {
        const auto zonePtrType = GetZonePointerType(varXSurfaceVertexInfo->vertsBlend);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXSurfaceVertexInfo->vertsBlend = m_stream.Alloc<unsigned short>(2, &(varXSurfaceVertexInfo->vertsBlend), "unsigned short");
            const auto arrayPointerCount = static_cast<size_t>(varXSurfaceVertexInfo->vertCount[0] + 3 * varXSurfaceVertexInfo->vertCount[1] + 5 * varXSurfaceVertexInfo->vertCount[2] + 7 * varXSurfaceVertexInfo->vertCount[3]);
            m_stream.Load<unsigned short>(varXSurfaceVertexInfo->vertsBlend, "unsigned short", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXSurfaceVertexInfo->vertsBlend[index]);
            }
        }
        else
        {
            varXSurfaceVertexInfo->vertsBlend = m_stream.ConvertOffsetToPointerNative(varXSurfaceVertexInfo->vertsBlend);
        }
    }
}

void Loader_XModel::Load_XRigidVertList(const bool atStreamStart)
{
    assert(varXRigidVertList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XRigidVertList>(varXRigidVertList, "XRigidVertList"); // Size: 12
        EndianSwap(*varXRigidVertList, EndianOperation::Decode);
    }
    
    if (varXRigidVertList->collisionTree)
    {
        const auto zonePtrType = GetZonePointerType(varXRigidVertList->collisionTree);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXRigidVertList->collisionTree = m_stream.Alloc<XSurfaceCollisionTree>(4, &(varXRigidVertList->collisionTree), "XSurfaceCollisionTree");
            varXSurfaceCollisionTree = varXRigidVertList->collisionTree;
            Load_XSurfaceCollisionTree(true);
        }
        else
        {
            varXRigidVertList->collisionTree = m_stream.ConvertOffsetToPointerNative(varXRigidVertList->collisionTree);
        }
    }
}

void Loader_XModel::Load_XSurfaceCollisionTree(const bool atStreamStart)
{
    assert(varXSurfaceCollisionTree != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XSurfaceCollisionTree>(varXSurfaceCollisionTree, "XSurfaceCollisionTree"); // Size: 40
        EndianSwap(*varXSurfaceCollisionTree, EndianOperation::Decode);
    }
    
    if (varXSurfaceCollisionTree->nodes)
    {
        varXSurfaceCollisionTree->nodes = m_stream.Alloc<XSurfaceCollisionNode>(16, &(varXSurfaceCollisionTree->nodes), "XSurfaceCollisionNode");
        const auto arrayPointerCount = static_cast<size_t>(varXSurfaceCollisionTree->nodeCount);
        m_stream.Load<XSurfaceCollisionNode>(varXSurfaceCollisionTree->nodes, "XSurfaceCollisionNode", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXSurfaceCollisionTree->nodes[index], EndianOperation::Decode);
        }
    }
    
    if (varXSurfaceCollisionTree->leafs)
    {
        varXSurfaceCollisionTree->leafs = m_stream.Alloc<XSurfaceCollisionLeaf>(2, &(varXSurfaceCollisionTree->leafs), "XSurfaceCollisionLeaf");
        const auto arrayPointerCount = static_cast<size_t>(varXSurfaceCollisionTree->leafCount);
        m_stream.Load<XSurfaceCollisionLeaf>(varXSurfaceCollisionTree->leafs, "XSurfaceCollisionLeaf", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXSurfaceCollisionTree->leafs[index], EndianOperation::Decode);
        }
    }
}

void Loader_XModel::Load_XModelStreamInfo(const bool atStreamStart)
{
    assert(varXModelStreamInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelStreamInfo>(varXModelStreamInfo, "XModelStreamInfo"); // Size: 4
        EndianSwap(*varXModelStreamInfo, EndianOperation::Decode);
    }
    
    if (varXModelStreamInfo->highMipBounds)
    {
        varXModelStreamInfo->highMipBounds = m_stream.Alloc<XModelHighMipBounds>(4, &(varXModelStreamInfo->highMipBounds), "XModelHighMipBounds");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->lodInfo[0].numsurfs);
        m_stream.Load<XModelHighMipBounds>(varXModelStreamInfo->highMipBounds, "XModelHighMipBounds", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXModelStreamInfo->highMipBounds[index], EndianOperation::Decode);
        }
    }
}

void Loader_XModel::Load_PhysGeomList(const bool atStreamStart)
{
    assert(varPhysGeomList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysGeomList>(varPhysGeomList, "PhysGeomList"); // Size: 20
        EndianSwap(*varPhysGeomList, EndianOperation::Decode);
    }
    
    if (varPhysGeomList->geoms)
    {
        varPhysGeomList->geoms = m_stream.Alloc<PhysGeomInfo>(4, &(varPhysGeomList->geoms), "PhysGeomInfo");
        const auto arrayPointerCount = static_cast<size_t>(varPhysGeomList->count);
        varPhysGeomInfo = varPhysGeomList->geoms;
        LoadArray_PhysGeomInfo(true, arrayPointerCount);
    }
}

void Loader_XModel::Load_PhysGeomInfo(const bool atStreamStart)
{
    assert(varPhysGeomInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysGeomInfo>(varPhysGeomInfo, "PhysGeomInfo"); // Size: 68
        EndianSwap(*varPhysGeomInfo, EndianOperation::Decode);
    }
    
    if (varPhysGeomInfo->brush)
    {
        const auto zonePtrType = GetZonePointerType(varPhysGeomInfo->brush);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varPhysGeomInfo->brush = m_stream.Alloc<BrushWrapper>(4, &(varPhysGeomInfo->brush), "BrushWrapper");
            varBrushWrapper = varPhysGeomInfo->brush;
            Load_BrushWrapper(true);
        }
        else
        {
            varPhysGeomInfo->brush = m_stream.ConvertOffsetToPointerNative(varPhysGeomInfo->brush);
        }
    }
}

void Loader_XModel::Load_BrushWrapper(const bool atStreamStart)
{
    assert(varBrushWrapper != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<BrushWrapper>(varBrushWrapper, "BrushWrapper"); // Size: 96
        EndianSwap(*varBrushWrapper, EndianOperation::Decode);
    }
    
    if (varBrushWrapper->sides)
    {
        varBrushWrapper->sides = m_stream.Alloc<cbrushside_t>(4, &(varBrushWrapper->sides), "cbrushside_t");
        const auto arrayPointerCount = static_cast<size_t>(varBrushWrapper->numsides);
        varcbrushside_t = varBrushWrapper->sides;
        LoadArray_cbrushside_t(true, arrayPointerCount);
    }
    
    if (varBrushWrapper->baseAdjacentSide)
    {
        varBrushWrapper->baseAdjacentSide = m_stream.Alloc<char>(1, &(varBrushWrapper->baseAdjacentSide), "char");
        const auto arrayPointerCount = static_cast<size_t>(varBrushWrapper->totalEdgeCount);
        m_stream.Load<char>(varBrushWrapper->baseAdjacentSide, "char", arrayPointerCount);
    }
    
    if (varBrushWrapper->verts)
    {
        const auto zonePtrType = GetZonePointerType(varBrushWrapper->verts);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varBrushWrapper->verts = m_stream.Alloc<float[3]>(4, &(varBrushWrapper->verts), "float[3]");
            const auto arrayPointerCount = static_cast<size_t>(varBrushWrapper->numverts);
            m_stream.Load<float[3]>(varBrushWrapper->verts, "float[3]", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varBrushWrapper->verts[index]);
            }
        }
        else
        {
            varBrushWrapper->verts = m_stream.ConvertOffsetToPointerNative(varBrushWrapper->verts);
        }
    }
    
    if (varBrushWrapper->planes)
    {
        const auto zonePtrType = GetZonePointerType(varBrushWrapper->planes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varBrushWrapper->planes = m_stream.Alloc<cplane_s>(4, &(varBrushWrapper->planes), "cplane_s");
            const auto arrayPointerCount = static_cast<size_t>(varBrushWrapper->numsides);
            m_stream.Load<cplane_s>(varBrushWrapper->planes, "cplane_s", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varBrushWrapper->planes[index], EndianOperation::Decode);
            }
        }
        else
        {
            varBrushWrapper->planes = m_stream.ConvertOffsetToPointerNative(varBrushWrapper->planes);
        }
    }
}

void Loader_XModel::Load_cbrushside_t(const bool atStreamStart)
{
    assert(varcbrushside_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<cbrushside_t>(varcbrushside_t, "cbrushside_t"); // Size: 12
        EndianSwap(*varcbrushside_t, EndianOperation::Decode);
    }
    
    if (varcbrushside_t->plane)
    {
        const auto zonePtrType = GetZonePointerType(varcbrushside_t->plane);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrushside_t->plane = m_stream.Alloc<cplane_s>(4, &(varcbrushside_t->plane), "cplane_s");
            m_stream.Load<cplane_s>(varcbrushside_t->plane, "cplane_s");
            EndianSwap(*varcbrushside_t->plane, EndianOperation::Decode);
        }
        else
        {
            varcbrushside_t->plane = m_stream.ConvertOffsetToPointerNative(varcbrushside_t->plane);
        }
    }
}

void Loader_XModel::Load_XModel(const bool atStreamStart)
{
    assert(varXModel != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModel>(varXModel, "XModel"); // Size: 212
        EndianSwap(*varXModel, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varXModel->name;
    LoadXString(false);
    
    if (varXModel->boneNames)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->boneNames);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->boneNames = m_stream.Alloc<ScriptString>(2, &(varXModel->boneNames), "ScriptString");
            const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones);
            m_stream.Load<ScriptString>(varXModel->boneNames, "ScriptString", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXModel->boneNames[index]);
            }
        }
        else
        {
            varXModel->boneNames = m_stream.ConvertOffsetToPointerNative(varXModel->boneNames);
        }
    }
    
    if (varXModel->parentList)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->parentList);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->parentList = m_stream.Alloc<unsigned char>(1, &(varXModel->parentList), "unsigned char");
            const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones - varXModel->numRootBones);
            m_stream.Load<unsigned char>(varXModel->parentList, "unsigned char", arrayPointerCount);
        }
        else
        {
            varXModel->parentList = m_stream.ConvertOffsetToPointerNative(varXModel->parentList);
        }
    }
    
    if (varXModel->quats)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->quats);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->quats = m_stream.Alloc<XModelQuat>(2, &(varXModel->quats), "XModelQuat");
            const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones - varXModel->numRootBones);
            m_stream.Load<XModelQuat>(varXModel->quats, "XModelQuat", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXModel->quats[index], EndianOperation::Decode);
            }
        }
        else
        {
            varXModel->quats = m_stream.ConvertOffsetToPointerNative(varXModel->quats);
        }
    }
    
    if (varXModel->trans)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->trans);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->trans = m_stream.Alloc<float>(4, &(varXModel->trans), "float");
            const auto arrayPointerCount = static_cast<size_t>((varXModel->numBones - varXModel->numRootBones) * 4);
            m_stream.Load<float>(varXModel->trans, "float", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXModel->trans[index]);
            }
        }
        else
        {
            varXModel->trans = m_stream.ConvertOffsetToPointerNative(varXModel->trans);
        }
    }
    
    if (varXModel->partClassification)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->partClassification);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->partClassification = m_stream.Alloc<unsigned char>(1, &(varXModel->partClassification), "unsigned char");
            const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones);
            m_stream.Load<unsigned char>(varXModel->partClassification, "unsigned char", arrayPointerCount);
        }
        else
        {
            varXModel->partClassification = m_stream.ConvertOffsetToPointerNative(varXModel->partClassification);
        }
    }
    
    if (varXModel->baseMat)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->baseMat);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->baseMat = m_stream.Alloc<DObjAnimMat>(4, &(varXModel->baseMat), "DObjAnimMat");
            const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones);
            m_stream.Load<DObjAnimMat>(varXModel->baseMat, "DObjAnimMat", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXModel->baseMat[index], EndianOperation::Decode);
            }
        }
        else
        {
            varXModel->baseMat = m_stream.ConvertOffsetToPointerNative(varXModel->baseMat);
        }
    }
    
    if (varXModel->surfs)
    {
        varXModel->surfs = m_stream.Alloc<XSurface>(4, &(varXModel->surfs), "XSurface");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numsurfs);
        varXSurface = varXModel->surfs;
        LoadArray_XSurface(true, arrayPointerCount);
    }
    
    if (varXModel->materialHandles)
    {
        varXModel->materialHandles = m_stream.Alloc<Material*>(4, &(varXModel->materialHandles), "Material*");
        varMaterialPtr = varXModel->materialHandles;
        LoadPtrArray_Material(true, varXModel->numsurfs);
    }
    
    if (varXModel->collSurfs)
    {
        varXModel->collSurfs = m_stream.Alloc<XModelCollSurf_s>(4, &(varXModel->collSurfs), "XModelCollSurf_s");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numCollSurfs);
        m_stream.Load<XModelCollSurf_s>(varXModel->collSurfs, "XModelCollSurf_s", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXModel->collSurfs[index], EndianOperation::Decode);
        }
    }
    
    if (varXModel->boneInfo)
    {
        varXModel->boneInfo = m_stream.Alloc<XBoneInfo>(4, &(varXModel->boneInfo), "XBoneInfo");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones);
        m_stream.Load<XBoneInfo>(varXModel->boneInfo, "XBoneInfo", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXModel->boneInfo[index], EndianOperation::Decode);
        }
    }
    
    varXModelStreamInfo = &varXModel->streamInfo;
    Load_XModelStreamInfo(false);
    
    if (varXModel->physPreset)
    {
        Loader_PhysPreset loader(m_zone, m_stream);
        loader.Load(&varXModel->physPreset);
    }
    
    if (varXModel->physGeoms)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->physGeoms);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->physGeoms = m_stream.Alloc<PhysGeomList>(4, &(varXModel->physGeoms), "PhysGeomList");
            varPhysGeomList = varXModel->physGeoms;
            Load_PhysGeomList(true);
        }
        else
        {
            varXModel->physGeoms = m_stream.ConvertOffsetToPointerNative(varXModel->physGeoms);
        }
    }
    
    if (varXModel->collmap)
    {
        const auto zonePtrType = GetZonePointerType(varXModel->collmap);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXModel->collmap = m_stream.Alloc<PhysGeomList>(4, &(varXModel->collmap), "PhysGeomList");
            varPhysGeomList = varXModel->collmap;
            Load_PhysGeomList(true);
        }
        else
        {
            varXModel->collmap = m_stream.ConvertOffsetToPointerNative(varXModel->collmap);
        }
    }
    
    if (varXModel->physConstraints)
    {
        Loader_PhysConstraints loader(m_zone, m_stream);
        loader.Load(&varXModel->physConstraints);
    }
    
    m_stream.PopBlock();
}

void Loader_XModel::LoadPtr_XModel(const bool atStreamStart)
{
    assert(varXModelPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModel*>(varXModelPtr, "XModel*");
        EndianSwap(*varXModelPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varXModelPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varXModelPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varXModelPtr = m_stream.Alloc<XModel>(4, &(*varXModelPtr), "XModel");
            
            XModel** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<XModel>();
            
            varXModel = *varXModelPtr;
            Load_XModel(true);
            
            LoadAsset_XModel(varXModelPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varXModelPtr;
        }
        else
        {
            *varXModelPtr = m_stream.ConvertOffsetToAliasNative(*varXModelPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_XModel::LoadAsset_XModel(XModel** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetXModel>(pAsset);
}

extern "C" EXPORT("base") u heap(){ return u(&__heap_base); }
extern "C" EXPORT("walk") u walk(u len){
 source=&__heap_base;
 size=len;
 idx=36;
 high=(heap()+len+255)&~255;
 delayed=36+read32(source);
 require(delayed<=size,delayed,size);
 for(u i=0;i<7;++i){
   limit[i]=read32(source+8+i*4);
   block[i]=high;
   require(limit[i]<0x20000000,limit[i],i);
   high+=((limit[i]+255)&~255)+256;
   require(high<(__builtin_wasm_memory_size(0)<<16),high,i);
 }
 Zone z;
 ZoneInputStream stream;
 stream.PushBlock(4);
 u sc=read32(source+idx),ac=read32(source+idx+8);
 require(ac<200000&&sc<65536,sc,ac);
 idx+=16;
 event(0,sc,ac,delayed,size,0,0);
 delayed=0;
 if(sc) {
   const char** p=stream.Alloc<const char*>(4,nullptr,"ScriptStringList");
   AssetLoader loader(0,z,stream);loader.varXString=p;
   loader.LoadXStringArray(true,sc);
 }
 XAsset* a=stream.Alloc<XAsset>(4,nullptr,"XAsset");
 stream.Load<XAsset>(a,"XAsset",ac);
 for(u i=0;i<ac;++i,++a){
   a->type=XAssetType(read32(&a->type));a->header.data=(void*)read32(&a->header.data);
   event(10,i,a->type,loc(&a->header.data),idx,0,0);
   switch(a->type){
    case ASSET_TYPE_PHYSPRESET: Loader_PhysPreset(z,stream).Load(&a->header.physPreset);break;
case ASSET_TYPE_PHYSCONSTRAINTS: Loader_PhysConstraints(z,stream).Load(&a->header.physConstraints);break;
case ASSET_TYPE_DESTRUCTIBLEDEF: Loader_DestructibleDef(z,stream).Load(&a->header.destructibleDef);break;
case ASSET_TYPE_XANIMPARTS: Loader_XAnimParts(z,stream).Load(&a->header.parts);break;
case ASSET_TYPE_XMODEL: Loader_XModel(z,stream).Load(&a->header.model);break;
case ASSET_TYPE_MATERIAL: Loader_Material(z,stream).Load(&a->header.material);break;
case ASSET_TYPE_PIXELSHADER: Loader_MaterialPixelShader(z,stream).Load(&a->header.pixelShader);break;
case ASSET_TYPE_TECHNIQUE_SET: Loader_MaterialTechniqueSet(z,stream).Load(&a->header.techniqueSet);break;
case ASSET_TYPE_IMAGE: Loader_GfxImage(z,stream).Load(&a->header.image);break;
case ASSET_TYPE_SOUND: Loader_snd_alias_list_t(z,stream).Load(&a->header.sound);break;
case ASSET_TYPE_LOADED_SOUND: Loader_LoadedSound(z,stream).Load(&a->header.loadSnd);break;
case ASSET_TYPE_CLIPMAP: Loader_clipMap_t(z,stream).Load(&a->header.clipMap);break;
case ASSET_TYPE_CLIPMAP_PVS: Loader_clipMap_t(z,stream).Load(&a->header.clipMap);break;
case ASSET_TYPE_COMWORLD: Loader_ComWorld(z,stream).Load(&a->header.comWorld);break;
case ASSET_TYPE_GAMEWORLD_SP: Loader_GameWorldSp(z,stream).Load(&a->header.gameWorldSp);break;
case ASSET_TYPE_GAMEWORLD_MP: Loader_GameWorldMp(z,stream).Load(&a->header.gameWorldMp);break;
case ASSET_TYPE_MAP_ENTS: Loader_MapEnts(z,stream).Load(&a->header.mapEnts);break;
case ASSET_TYPE_GFXWORLD: Loader_GfxWorld(z,stream).Load(&a->header.gfxWorld);break;
case ASSET_TYPE_LIGHT_DEF: Loader_GfxLightDef(z,stream).Load(&a->header.lightDef);break;
case ASSET_TYPE_FONT: Loader_Font_s(z,stream).Load(&a->header.font);break;
case ASSET_TYPE_MENULIST: Loader_MenuList(z,stream).Load(&a->header.menuList);break;
case ASSET_TYPE_MENU: Loader_menuDef_t(z,stream).Load(&a->header.menu);break;
case ASSET_TYPE_LOCALIZE_ENTRY: Loader_LocalizeEntry(z,stream).Load(&a->header.localize);break;
case ASSET_TYPE_WEAPON: Loader_WeaponDef(z,stream).Load(&a->header.weapon);break;
case ASSET_TYPE_SNDDRIVER_GLOBALS: Loader_SndDriverGlobals(z,stream).Load(&a->header.sndDriverGlobals);break;
case ASSET_TYPE_FX: Loader_FxEffectDef(z,stream).Load(&a->header.fx);break;
case ASSET_TYPE_IMPACT_FX: Loader_FxImpactTable(z,stream).Load(&a->header.impactFx);break;
case ASSET_TYPE_RAWFILE: Loader_RawFile(z,stream).Load(&a->header.rawfile);break;
case ASSET_TYPE_STRINGTABLE: Loader_StringTable(z,stream).Load(&a->header.stringTable);break;
case ASSET_TYPE_PACKINDEX: Loader_PackIndex(z,stream).Load(&a->header.packIndex);break;
    default: require(false,i,a->type);
   }
   require(depth==1&&active==4,depth,active);
 }
 stream.PopBlock();
 for(u n=0;n<7;n++)event(11,n,pos[n],peak[n],limit[n],0,0);
 event(12,idx,delayed,high,0,0,0);
 return idx;
}
