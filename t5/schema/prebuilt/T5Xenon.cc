#include "reader.hpp"
#include "Game/T5/T5_Assets.h"


// clang-format off: Order of includes matters here

// #include <d3d9.h>




// clang-format on

namespace T5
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
        ASSET_TYPE_SOUND_PATCH,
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
        ASSET_TYPE_WEAPONDEF,
        ASSET_TYPE_WEAPON_VARIANT,
        ASSET_TYPE_SNDDRIVER_GLOBALS,
        ASSET_TYPE_FX,
        ASSET_TYPE_IMPACT_FX,
        ASSET_TYPE_AITYPE,
        ASSET_TYPE_MPTYPE,
        ASSET_TYPE_MPBODY,
        ASSET_TYPE_MPHEAD,
        ASSET_TYPE_CHARACTER,
        ASSET_TYPE_XMODELALIAS,
        ASSET_TYPE_RAWFILE,
        ASSET_TYPE_STRINGTABLE,
        ASSET_TYPE_PACK_INDEX,
        ASSET_TYPE_XGLOBALS,
        ASSET_TYPE_DDL,
        ASSET_TYPE_GLASSES,
        ASSET_TYPE_EMBLEMSET,

        ASSET_TYPE_COUNT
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
        CSPFT_QBOOLEAN,
        CSPFT_FLOAT,
        CSPFT_MILLISECONDS,
        CSPFT_FX,
        CSPFT_XMODEL,
        CSPFT_MATERIAL,
        CSPFT_MATERIAL_STREAM,
        CSPFT_PHYS_PRESET,
        CSPFT_SCRIPT_STRING,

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
        WFT_OFFHAND_SLOT,
        WFT_ANIMTYPE,
        WFT_ACTIVE_RETICLE_TYPE,
        WFT_GUIDED_MISSILE_TYPE,
        WFT_BOUNCE_SOUND,
        WFT_STICKINESS,
        WFT_ROTATETYPE,
        WFT_OVERLAYINTERFACE,
        WFT_INVENTORYTYPE,
        WFT_FIRETYPE,
        WFT_CLIPTYPE,
        WFT_AMMOCOUNTER_CLIPTYPE,
        WFT_ICONRATIO_HUD,
        WFT_ICONRATIO_AMMOCOUNTER,
        WFT_ICONRATIO_KILL,
        WFT_ICONRATIO_DPAD,
        WFT_ICONRATIO_INDICATOR,
        WFT_HIDETAGS,
        WFT_EXPLOSION_TAG,
        WFT_NOTETRACKSOUNDMAP,
        WFT_ANIM_NAME,

        WFT_NUM_FIELD_TYPES
    };

    enum VehicleFieldType
    {
        VFT_TYPE = CSPFT_NUM_BASE_FIELD_TYPES,
        VFT_CAMERAMODE,
        VFT_BOOSTMODE,
        VFT_TRACTION_TYPE,
        VFT_MPH_TO_INCHES_PER_SECOND,
        VFT_POUNDS_TO_GAME_MASS,
        VFT_SCR_STRING,
        VFT_TEAM,
        VFT_KEY_BINDING,
        VFT_GRAPH,

        VFT_NUM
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
    using AssetSoundBank = Asset<ASSET_TYPE_SOUND, SndBank>;
    using AssetSoundPatch = Asset<ASSET_TYPE_SOUND_PATCH, SndPatch>;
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
    using AssetWeapon = Asset<ASSET_TYPE_WEAPON, WeaponVariantDef>;
    using AssetSoundDriverGlobals = Asset<ASSET_TYPE_SNDDRIVER_GLOBALS, SndDriverGlobals>;
    using AssetFx = Asset<ASSET_TYPE_FX, FxEffectDef>;
    using AssetImpactFx = Asset<ASSET_TYPE_IMPACT_FX, FxImpactTable>;
    using AssetRawFile = Asset<ASSET_TYPE_RAWFILE, RawFile>;
    using AssetStringTable = Asset<ASSET_TYPE_STRINGTABLE, StringTable>;
    using AssetPackIndex = Asset<ASSET_TYPE_PACK_INDEX, PackIndex>;
    using AssetXGlobals = Asset<ASSET_TYPE_XGLOBALS, XGlobals>;
    using AssetDDL = Asset<ASSET_TYPE_DDL, ddlRoot_t>;
    using AssetGlasses = Asset<ASSET_TYPE_GLASSES, Glasses>;
    using AssetEmblemSet = Asset<ASSET_TYPE_EMBLEMSET, EmblemSet>;

    using SubAssetTechnique = SubAsset<SUB_ASSET_TYPE_TECHNIQUE, MaterialTechnique>;
    using SubAssetVertexDecl = SubAsset<SUB_ASSET_TYPE_VERTEX_DECL, MaterialVertexDeclaration>;
    using SubAssetVertexShader = SubAsset<SUB_ASSET_TYPE_VERTEX_SHADER, MaterialVertexShader>;
    using SubAssetPixelShader = SubAsset<SUB_ASSET_TYPE_PIXEL_SHADER, MaterialPixelShader>;
    using SubAssetAccuracyGraph = SubAsset<SUB_ASSET_TYPE_ACCURACY_GRAPH, AccuracyGraph>;
    using SubAssetFlameTable = SubAsset<SUB_ASSET_TYPE_FLAME_TABLE, FlameTable>;
} // namespace T5

DEFINE_ASSET_NAME_ACCESSOR(T5::AssetPhysPreset, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetPhysConstraints, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetDestructibleDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetXAnim, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetXModel, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetMaterial, info.name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetTechniqueSet, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetImage, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetSoundBank, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetSoundPatch, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetClipMap, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetClipMapPvs, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetComWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetGameWorldSp, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetGameWorldMp, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetMapEnts, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetGfxWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetLightDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetFont, fontName);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetMenuList, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetMenu, window.name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetLocalize, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetWeapon, szInternalName);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetSoundDriverGlobals, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetFx, name);
DEFINE_ASSET_NAME_ACCESSOR_SINGLETON(T5::AssetImpactFx, "ImpactFx");
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetRawFile, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetStringTable, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetPackIndex, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetXGlobals, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetDDL, name);
DEFINE_ASSET_NAME_ACCESSOR(T5::AssetGlasses, name);
DEFINE_ASSET_NAME_ACCESSOR_SINGLETON(T5::AssetEmblemSet, "EmblemSet");

#include "Game/T5Xenon/T5Xenon_Assets.h"


// clang-format off: Order of includes matters here





// clang-format on

namespace T5Xenon
{
    enum SubAssetType
    {
        SUB_ASSET_TYPE_TECHNIQUE,
        SUB_ASSET_TYPE_VERTEX_DECL,
        SUB_ASSET_TYPE_VERTEX_SHADER,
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

    using AssetPhysPreset = Asset<ASSET_TYPE_PHYSPRESET, PhysPreset>;
    using AssetPhysConstraints = Asset<ASSET_TYPE_PHYSCONSTRAINTS, PhysConstraints>;
    using AssetDestructibleDef = Asset<ASSET_TYPE_DESTRUCTIBLEDEF, DestructibleDef>;
    using AssetXAnim = Asset<ASSET_TYPE_XANIMPARTS, XAnimParts>;
    using AssetXModel = Asset<ASSET_TYPE_XMODEL, XModel>;
    using AssetMaterial = Asset<ASSET_TYPE_MATERIAL, Material>;
    using AssetPixelShader = Asset<ASSET_TYPE_PIXEL_SHADER, MaterialPixelShader>;
    using AssetTechniqueSet = Asset<ASSET_TYPE_TECHNIQUE_SET, MaterialTechniqueSet>;
    using AssetImage = Asset<ASSET_TYPE_IMAGE, GfxImage>;
    using AssetSoundBank = Asset<ASSET_TYPE_SOUND, SndBank>;
    using AssetSoundPatch = Asset<ASSET_TYPE_SOUND_PATCH, SndPatch>;
    using AssetClipMapSp = Asset<ASSET_TYPE_CLIPMAP_SP, clipMap_t>;
    using AssetClipMapMp = Asset<ASSET_TYPE_CLIPMAP_MP, clipMap_t>;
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
    using AssetWeapon = Asset<ASSET_TYPE_WEAPON, WeaponVariantDef>;
    using AssetSoundDriverGlobals = Asset<ASSET_TYPE_SNDDRIVER_GLOBALS, SndDriverGlobals>;
    using AssetFx = Asset<ASSET_TYPE_FX, FxEffectDef>;
    using AssetImpactFx = Asset<ASSET_TYPE_IMPACT_FX, FxImpactTable>;
    using AssetRawFile = Asset<ASSET_TYPE_RAWFILE, RawFile>;
    using AssetStringTable = Asset<ASSET_TYPE_STRINGTABLE, StringTable>;
    using AssetPackIndex = Asset<ASSET_TYPE_PACK_INDEX, PackIndex>;
    using AssetXGlobals = Asset<ASSET_TYPE_XGLOBALS, XGlobals>;
    using AssetTextureList = Asset<ASSET_TYPE_TEXTURE_LIST, TextureList>;
    using AssetDDL = Asset<ASSET_TYPE_DDL, ddlRoot_t>;
    using AssetGlasses = Asset<ASSET_TYPE_GLASSES, Glasses>;
    using AssetEmblemSet = Asset<ASSET_TYPE_EMBLEMSET, EmblemSet>;
    using SubAssetTechnique = SubAsset<SUB_ASSET_TYPE_TECHNIQUE, MaterialTechnique>;
    using SubAssetVertexDecl = SubAsset<SUB_ASSET_TYPE_VERTEX_DECL, MaterialVertexDeclaration>;
    using SubAssetVertexShader = SubAsset<SUB_ASSET_TYPE_VERTEX_SHADER, MaterialVertexShader>;
} // namespace T5Xenon

DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetPhysPreset, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetPhysConstraints, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetDestructibleDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetXAnim, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetXModel, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetMaterial, info.name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetPixelShader, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetTechniqueSet, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetImage, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetSoundBank, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetSoundPatch, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetClipMapSp, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetClipMapMp, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetComWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetGameWorldSp, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetGameWorldMp, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetMapEnts, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetGfxWorld, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetLightDef, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetFont, fontName);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetMenuList, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetMenu, window.name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetLocalize, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetWeapon, szInternalName);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetSoundDriverGlobals, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetFx, name);
DEFINE_ASSET_NAME_ACCESSOR_SINGLETON(T5Xenon::AssetImpactFx, "ImpactFx");
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetRawFile, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetStringTable, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetPackIndex, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetXGlobals, name);
DEFINE_ASSET_NAME_ACCESSOR_SINGLETON(T5Xenon::AssetTextureList, "TextureList");
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetDDL, name);
DEFINE_ASSET_NAME_ACCESSOR(T5Xenon::AssetGlasses, name);
DEFINE_ASSET_NAME_ACCESSOR_SINGLETON(T5Xenon::AssetEmblemSet, "EmblemSet");










namespace T5Xenon
{
    enum class EndianOperation
    {
        Decode,
        Encode
    };
    static inline void EndianSwap(PhysPreset& value, EndianOperation operation);
    static inline void EndianSwap(PhysConstraint& value, EndianOperation operation);
    static inline void EndianSwap(PhysConstraints& value, EndianOperation operation);
    static inline void EndianSwap(DestructibleStage& value, EndianOperation operation);
    static inline void EndianSwap(DestructiblePiece& value, EndianOperation operation);
    static inline void EndianSwap(DestructibleDef& value, EndianOperation operation);
    static inline void EndianSwap(ComPrimaryLight& value, EndianOperation operation);
    static inline void EndianSwap(ComWaterHeader& value, EndianOperation operation);
    static inline void EndianSwap(ComWaterCell& value, EndianOperation operation);
    static inline void EndianSwap(ComBurnableHeader& value, EndianOperation operation);
    static inline void EndianSwap(ComBurnableSample& value, EndianOperation operation);
    static inline void EndianSwap(ComBurnableCell& value, EndianOperation operation);
    static inline void EndianSwap(ComWorld& value, EndianOperation operation);
    static inline void EndianSwap(pathbasenode_t& value, EndianOperation operation);
    static inline void EndianSwap(pathlink_s& value, EndianOperation operation);
    static inline void EndianSwap(pathnode_constant_t& value, EndianOperation operation);
    static inline void EndianSwap(pathnode_t& value, EndianOperation operation);
    static inline void EndianSwap(pathnode_tree_t& value, EndianOperation operation);
    static inline void EndianSwap(PathData& value, EndianOperation operation);
    static inline void EndianSwap(pathnode_tree_info_t& value, EndianOperation operation);
    static inline void EndianSwap(pathnode_tree_nodes_t& value, EndianOperation operation);
    static inline void EndianSwap(GameWorldSp& value, EndianOperation operation);
    static inline void EndianSwap(GameWorldMp& value, EndianOperation operation);
    static inline void EndianSwap(XAnimNotifyInfo& value, EndianOperation operation);
    static inline void EndianSwap(XAnimDeltaPart& value, EndianOperation operation);
    static inline void EndianSwap(XAnimPartTrans& value, EndianOperation operation);
    static inline void EndianSwap(XAnimPartTransFrames& value, EndianOperation operation);
    static inline void EndianSwap(XAnimDynamicFrames& value, EndianOperation operation);
    static inline void EndianSwap(XAnimDeltaPartQuat& value, EndianOperation operation);
    static inline void EndianSwap(XAnimDeltaPartQuatDataFrames& value, EndianOperation operation);
    static inline void EndianSwap(XAnimIndices& value, EndianOperation operation);
    static inline void EndianSwap(XAnimParts& value, EndianOperation operation);
    static inline void EndianSwap(DObjAnimMat& value, EndianOperation operation);
    static inline void EndianSwap(GfxPackedVertex& value, EndianOperation operation);
    static inline void EndianSwap(GfxPackedVertexQuant& value, EndianOperation operation);
    static inline void EndianSwap(XSurfaceCollisionAabb& value, EndianOperation operation);
    static inline void EndianSwap(XSurfaceCollisionNode& value, EndianOperation operation);
    static inline void EndianSwap(XSurfaceCollisionLeaf& value, EndianOperation operation);
    static inline void EndianSwap(XSurfaceCollisionTree& value, EndianOperation operation);
    static inline void EndianSwap(XRigidVertList& value, EndianOperation operation);
    static inline void EndianSwap(XSurfaceVertexInfo& value, EndianOperation operation);
    static inline void EndianSwap(GfxPackedVertex0Union& value, EndianOperation operation);
    static inline void EndianSwap(XSurface& value, EndianOperation operation);
    static inline void EndianSwap(XModelLodInfo& value, EndianOperation operation);
    static inline void EndianSwap(XModelCollSurf_s& value, EndianOperation operation);
    static inline void EndianSwap(XBoneInfo& value, EndianOperation operation);
    static inline void EndianSwap(XModelHighMipBounds& value, EndianOperation operation);
    static inline void EndianSwap(XModelStreamInfo& value, EndianOperation operation);
    static inline void EndianSwap(cplane_s& value, EndianOperation operation);
    static inline void EndianSwap(cbrushside_t& value, EndianOperation operation);
    static inline void EndianSwap(vec3_t& value, EndianOperation operation);
    static inline void EndianSwap(cStaticModel_s& value, EndianOperation operation);
    static inline void EndianSwap(dmaterial_t& value, EndianOperation operation);
    static inline void EndianSwap(cNode_t& value, EndianOperation operation);
    static inline void EndianSwap(cLeaf_s& value, EndianOperation operation);
    static inline void EndianSwap(cLeafBrushNodeLeaf_t& value, EndianOperation operation);
    static inline void EndianSwap(cLeafBrushNodeData_t& value, EndianOperation operation);
    static inline void EndianSwap(cLeafBrushNode_s& value, EndianOperation operation);
    static inline void EndianSwap(CollisionBorder& value, EndianOperation operation);
    static inline void EndianSwap(CollisionPartition& value, EndianOperation operation);
    static inline void EndianSwap(CollisionAabbTree& value, EndianOperation operation);
    static inline void EndianSwap(cmodel_t& value, EndianOperation operation);
    static inline void EndianSwap(cbrush_t& value, EndianOperation operation);
    static inline void EndianSwap(XModelPiece& value, EndianOperation operation);
    static inline void EndianSwap(XModelPieces& value, EndianOperation operation);
    static inline void EndianSwap(DynEntityDef& value, EndianOperation operation);
    static inline void EndianSwap(DynEntityPose& value, EndianOperation operation);
    static inline void EndianSwap(DynEntityClient& value, EndianOperation operation);
    static inline void EndianSwap(DynEntityServer& value, EndianOperation operation);
    static inline void EndianSwap(DynEntityColl& value, EndianOperation operation);
    static inline void EndianSwap(par_t& value, EndianOperation operation);
    static inline void EndianSwap(constraint_t& value, EndianOperation operation);
    static inline void EndianSwap(rope_frame_verts_t& value, EndianOperation operation);
    static inline void EndianSwap(rope_client_verts_t& value, EndianOperation operation);
    static inline void EndianSwap(rope_t& value, EndianOperation operation);
    static inline void EndianSwap(clipMap_t& value, EndianOperation operation);
    static inline void EndianSwap(MapEnts& value, EndianOperation operation);
    static inline void EndianSwap(BrushWrapper& value, EndianOperation operation);
    static inline void EndianSwap(PhysGeomInfo& value, EndianOperation operation);
    static inline void EndianSwap(PhysGeomList& value, EndianOperation operation);
    static inline void EndianSwap(Collmap& value, EndianOperation operation);
    static inline void EndianSwap(XModelQuat& value, EndianOperation operation);
    static inline void EndianSwap(XModel& value, EndianOperation operation);
    static inline void EndianSwap(snd_asset& value, EndianOperation operation);
    static inline void EndianSwap(LoadedSound& value, EndianOperation operation);
    static inline void EndianSwap(PrimedSound& value, EndianOperation operation);
    static inline void EndianSwap(StreamedSound& value, EndianOperation operation);
    static inline void EndianSwap(SoundFileRef& value, EndianOperation operation);
    static inline void EndianSwap(SoundFile& value, EndianOperation operation);
    static inline void EndianSwap(snd_alias_t& value, EndianOperation operation);
    static inline void EndianSwap(snd_alias_list_t& value, EndianOperation operation);
    static inline void EndianSwap(SndIndexEntry& value, EndianOperation operation);
    static inline void EndianSwap(snd_radverb& value, EndianOperation operation);
    static inline void EndianSwap(snd_snapshot& value, EndianOperation operation);
    static inline void EndianSwap(SndBank& value, EndianOperation operation);
    static inline void EndianSwap(SndPatch& value, EndianOperation operation);
    static inline void EndianSwap(snd_group& value, EndianOperation operation);
    static inline void EndianSwap(snd_curve& value, EndianOperation operation);
    static inline void EndianSwap(snd_pan& value, EndianOperation operation);
    static inline void EndianSwap(snd_snapshot_group& value, EndianOperation operation);
    static inline void EndianSwap(snd_context& value, EndianOperation operation);
    static inline void EndianSwap(snd_master& value, EndianOperation operation);
    static inline void EndianSwap(SndDriverGlobals& value, EndianOperation operation);
    static inline void EndianSwap(Glyph& value, EndianOperation operation);
    static inline void EndianSwap(Font_s& value, EndianOperation operation);
    static inline void EndianSwap(MenuList& value, EndianOperation operation);
    static inline void EndianSwap(rectDef_s& value, EndianOperation operation);
    static inline void EndianSwap(windowDef_t& value, EndianOperation operation);
    static inline void EndianSwap(ScriptCondition& value, EndianOperation operation);
    static inline void EndianSwap(operandInternalDataUnion& value, EndianOperation operation);
    static inline void EndianSwap(Operand& value, EndianOperation operation);
    static inline void EndianSwap(expressionRpnDataUnion& value, EndianOperation operation);
    static inline void EndianSwap(expressionRpn& value, EndianOperation operation);
    static inline void EndianSwap(ExpressionStatement& value, EndianOperation operation);
    static inline void EndianSwap(GenericEventScript& value, EndianOperation operation);
    static inline void EndianSwap(GenericEventHandler& value, EndianOperation operation);
    static inline void EndianSwap(ItemKeyHandler& value, EndianOperation operation);
    static inline void EndianSwap(textExp_s& value, EndianOperation operation);
    static inline void EndianSwap(enumDvarDef_s& value, EndianOperation operation);
    static inline void EndianSwap(editFieldDef_s& value, EndianOperation operation);
    static inline void EndianSwap(columnInfo_s& value, EndianOperation operation);
    static inline void EndianSwap(MenuCell& value, EndianOperation operation);
    static inline void EndianSwap(MenuRow& value, EndianOperation operation);
    static inline void EndianSwap(listBoxDef_s& value, EndianOperation operation);
    static inline void EndianSwap(multiDef_s& value, EndianOperation operation);
    static inline void EndianSwap(focusDefData_t& value, EndianOperation operation);
    static inline void EndianSwap(focusItemDef_s& value, EndianOperation operation);
    static inline void EndianSwap(gameMsgDef_s& value, EndianOperation operation);
    static inline void EndianSwap(textDefData_t& value, EndianOperation operation);
    static inline void EndianSwap(textDef_s& value, EndianOperation operation);
    static inline void EndianSwap(imageDef_s& value, EndianOperation operation);
    static inline void EndianSwap(ownerDrawDef_s& value, EndianOperation operation);
    static inline void EndianSwap(itemDefData_t& value, EndianOperation operation);
    static inline void EndianSwap(rectData_s& value, EndianOperation operation);
    static inline void EndianSwap(animParamsDef_t& value, EndianOperation operation);
    static inline void EndianSwap(UIAnimInfo& value, EndianOperation operation);
    static inline void EndianSwap(itemDef_s& value, EndianOperation operation);
    static inline void EndianSwap(menuDef_t& value, EndianOperation operation);
    static inline void EndianSwap(FxIntRange& value, EndianOperation operation);
    static inline void EndianSwap(FxFloatRange& value, EndianOperation operation);
    static inline void EndianSwap(FxElemVec3Range& value, EndianOperation operation);
    static inline void EndianSwap(FxSpawnDef& value, EndianOperation operation);
    static inline void EndianSwap(FxElemAtlas& value, EndianOperation operation);
    static inline void EndianSwap(FxElemVelStateInFrame& value, EndianOperation operation);
    static inline void EndianSwap(FxElemVelStateSample& value, EndianOperation operation);
    static inline void EndianSwap(FxElemVisualState& value, EndianOperation operation);
    static inline void EndianSwap(FxElemVisStateSample& value, EndianOperation operation);
    static inline void EndianSwap(FxElemMarkVisuals& value, EndianOperation operation);
    static inline void EndianSwap(FxEffectDefRef& value, EndianOperation operation);
    static inline void EndianSwap(FxElemVisuals& value, EndianOperation operation);
    static inline void EndianSwap(FxElemDefVisuals& value, EndianOperation operation);
    static inline void EndianSwap(FxTrailVertex& value, EndianOperation operation);
    static inline void EndianSwap(FxTrailDef& value, EndianOperation operation);
    static inline void EndianSwap(FxElemDefUnion& value, EndianOperation operation);
    static inline void EndianSwap(FxElemSpawnSound& value, EndianOperation operation);
    static inline void EndianSwap(FxElemDef& value, EndianOperation operation);
    static inline void EndianSwap(FxEffectDef& value, EndianOperation operation);
    static inline void EndianSwap(FxImpactEntry& value, EndianOperation operation);
    static inline void EndianSwap(FxImpactTable& value, EndianOperation operation);
    static inline void EndianSwap(StringTableCell& value, EndianOperation operation);
    static inline void EndianSwap(StringTable& value, EndianOperation operation);
    static inline void EndianSwap(PackIndex& value, EndianOperation operation);
    static inline void EndianSwap(XGlobals& value, EndianOperation operation);
    static inline void EndianSwap(TextureListElement& value, EndianOperation operation);
    static inline void EndianSwap(TextureList& value, EndianOperation operation);
    static inline void EndianSwap(ddlMemberDef_t& value, EndianOperation operation);
    static inline void EndianSwap(ddlStructDef_t& value, EndianOperation operation);
    static inline void EndianSwap(ddlEnumDef_t& value, EndianOperation operation);
    static inline void EndianSwap(ddlDef_t& value, EndianOperation operation);
    static inline void EndianSwap(ddlRoot_t& value, EndianOperation operation);
    static inline void EndianSwap(GlassDef& value, EndianOperation operation);
    static inline void EndianSwap(Glass& value, EndianOperation operation);
    static inline void EndianSwap(Glasses& value, EndianOperation operation);
    static inline void EndianSwap(MaterialVertexDeclaration& value, EndianOperation operation);
    static inline void EndianSwap(GfxVertexShaderLoadDef& value, EndianOperation operation);
    static inline void EndianSwap(MaterialVertexShaderProgram& value, EndianOperation operation);
    static inline void EndianSwap(MaterialVertexShader& value, EndianOperation operation);
    static inline void EndianSwap(GfxPixelShaderLoadDef& value, EndianOperation operation);
    static inline void EndianSwap(MaterialPixelShaderProgram& value, EndianOperation operation);
    static inline void EndianSwap(MaterialPixelShader& value, EndianOperation operation);
    static inline void EndianSwap(MaterialArgumentDef& value, EndianOperation operation);
    static inline void EndianSwap(MaterialShaderArgument& value, EndianOperation operation);
    static inline void EndianSwap(MaterialPass& value, EndianOperation operation);
    static inline void EndianSwap(MaterialTechnique& value, EndianOperation operation);
    static inline void EndianSwap(MaterialTechniqueSet& value, EndianOperation operation);
    static inline void EndianSwap(GfxImage& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightImage& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightDef& value, EndianOperation operation);
    static inline void EndianSwap(WaterWritable& value, EndianOperation operation);
    static inline void EndianSwap(water_t& value, EndianOperation operation);
    static inline void EndianSwap(MaterialTextureDefInfo& value, EndianOperation operation);
    static inline void EndianSwap(MaterialTextureDef& value, EndianOperation operation);
    static inline void EndianSwap(GfxStateBits& value, EndianOperation operation);
    static inline void EndianSwap(MaterialConstantDef& value, EndianOperation operation);
    static inline void EndianSwap(MaterialInfo& value, EndianOperation operation);
    static inline void EndianSwap(Material& value, EndianOperation operation);
    static inline void EndianSwap(vec2_t& value, EndianOperation operation);
    static inline void EndianSwap(flameTable& value, EndianOperation operation);
    static inline void EndianSwap(WeaponDef& value, EndianOperation operation);
    static inline void EndianSwap(WeaponVariantDef& value, EndianOperation operation);
    static inline void EndianSwap(RawFile& value, EndianOperation operation);
    static inline void EndianSwap(LocalizeEntry& value, EndianOperation operation);
    static inline void EndianSwap(EmblemLayer& value, EndianOperation operation);
    static inline void EndianSwap(EmblemCategory& value, EndianOperation operation);
    static inline void EndianSwap(EmblemIcon& value, EndianOperation operation);
    static inline void EndianSwap(EmblemBackground& value, EndianOperation operation);
    static inline void EndianSwap(EmblemSet& value, EndianOperation operation);
    static inline void EndianSwap(GfxTexture& value, EndianOperation operation);
    static inline void EndianSwap(GfxColor& value, EndianOperation operation);
    static inline void EndianSwap(PackedUnitVec& value, EndianOperation operation);
    static inline void EndianSwap(GfxDrawSurf& value, EndianOperation operation);
    static inline void EndianSwap(GfxStreamingAabbTree& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldStreamInfo& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldXModelStreamInfo& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldSunColor& value, EndianOperation operation);
    static inline void EndianSwap(SunLightParseParams& value, EndianOperation operation);
    static inline void EndianSwap(float44& value, EndianOperation operation);
    static inline void EndianSwap(GfxLight& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightCorona& value, EndianOperation operation);
    static inline void EndianSwap(GfxShadowMapVolume& value, EndianOperation operation);
    static inline void EndianSwap(GfxVolumePlane& value, EndianOperation operation);
    static inline void EndianSwap(GfxExposureVolume& value, EndianOperation operation);
    static inline void EndianSwap(GfxSkyDynamicIntensity& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldDpvsPlanes& value, EndianOperation operation);
    static inline void EndianSwap(GfxPortalWritable& value, EndianOperation operation);
    static inline void EndianSwap(DpvsPlane& value, EndianOperation operation);
    static inline void EndianSwap(GfxPortal& value, EndianOperation operation);
    static inline void EndianSwap(GfxAabbTree& value, EndianOperation operation);
    static inline void EndianSwap(GfxCell& value, EndianOperation operation);
    static inline void EndianSwap(GfxReflectionProbeVolumeData& value, EndianOperation operation);
    static inline void EndianSwap(GfxReflectionProbe& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightmapArray& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldVertex& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldVertexData& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldVertexLayerData& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldDraw& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightGridEntry& value, EndianOperation operation);
    static inline void EndianSwap(GfxCompressedLightGridColors& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightGrid& value, EndianOperation operation);
    static inline void EndianSwap(GfxBrushModelWritable& value, EndianOperation operation);
    static inline void EndianSwap(GfxBrushModel& value, EndianOperation operation);
    static inline void EndianSwap(MaterialMemory& value, EndianOperation operation);
    static inline void EndianSwap(sunflare_t& value, EndianOperation operation);
    static inline void EndianSwap(XModelDrawInfo& value, EndianOperation operation);
    static inline void EndianSwap(GfxSceneDynModel& value, EndianOperation operation);
    static inline void EndianSwap(BModelDrawInfo& value, EndianOperation operation);
    static inline void EndianSwap(GfxSceneDynBrush& value, EndianOperation operation);
    static inline void EndianSwap(GfxShadowGeometry& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightRegionAxis& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightRegionHull& value, EndianOperation operation);
    static inline void EndianSwap(GfxLightRegion& value, EndianOperation operation);
    static inline void EndianSwap(GfxStaticModelInst& value, EndianOperation operation);
    static inline void EndianSwap(srfTriangles_t& value, EndianOperation operation);
    static inline void EndianSwap(GfxSurface& value, EndianOperation operation);
    static inline void EndianSwap(GfxCullGroup& value, EndianOperation operation);
    static inline void EndianSwap(GfxPackedPlacement& value, EndianOperation operation);
    static inline void EndianSwap(GfxStaticModelDrawInst& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldDpvsStatic& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldDpvsDynamic& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldLodChain& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorldLodInfo& value, EndianOperation operation);
    static inline void EndianSwap(GfxWaterBuffer& value, EndianOperation operation);
    static inline void EndianSwap(Occluder& value, EndianOperation operation);
    static inline void EndianSwap(GfxOutdoorBounds& value, EndianOperation operation);
    static inline void EndianSwap(GfxHeroLight& value, EndianOperation operation);
    static inline void EndianSwap(GfxHeroLightTree& value, EndianOperation operation);
    static inline void EndianSwap(GfxWorld& value, EndianOperation operation);

    static inline void EndianSwap(uint8_t&, EndianOperation = EndianOperation::Decode) {}

    static inline void EndianSwap(int8_t&, EndianOperation = EndianOperation::Decode) {}

    static inline void EndianSwap(char&, EndianOperation = EndianOperation::Decode) {}

    static inline void EndianSwap(bool&, EndianOperation = EndianOperation::Decode) {}

    static inline void EndianSwap(uint16_t& value, EndianOperation = EndianOperation::Decode)
    {
        value = endianness::FromBigEndian(value);
    }

    static inline void EndianSwap(int16_t& value, EndianOperation = EndianOperation::Decode)
    {
        value = endianness::FromBigEndian(value);
    }

    static inline void EndianSwap(uint32_t& value, EndianOperation = EndianOperation::Decode)
    {
        value = endianness::FromBigEndian(value);
    }

    static inline void EndianSwap(int32_t& value, EndianOperation = EndianOperation::Decode)
    {
        value = endianness::FromBigEndian(value);
    }

    static inline void EndianSwap(uint64_t& value, EndianOperation = EndianOperation::Decode)
    {
        value = endianness::FromBigEndian(value);
    }

    static inline void EndianSwap(int64_t& value, EndianOperation = EndianOperation::Decode)
    {
        value = endianness::FromBigEndian(value);
    }

    static inline void EndianSwap(float& value, EndianOperation = EndianOperation::Decode)
    {
        EndianSwap(reinterpret_cast<uint32_t&>(value));
    }

    template<typename T> static inline void EndianSwap(T*& value, EndianOperation = EndianOperation::Decode)
    {
        EndianSwap(reinterpret_cast<uint32_t&>(value));
    }

    template<typename T>
        requires std::is_enum_v<T>
    static inline void EndianSwap(T& value, EndianOperation = EndianOperation::Decode)
    {
        EndianSwap(reinterpret_cast<std::underlying_type_t<T>&>(value));
    }

    template<typename T, size_t N> static inline void EndianSwap(T (&value)[N], EndianOperation operation = EndianOperation::Decode)
    {
        for (auto& item : value)
            EndianSwap(item, operation);
    }

    template<typename T> static inline T EndianSwapDiscriminator(T& value, EndianOperation operation)
    {
        if (operation == EndianOperation::Decode)
        {
            EndianSwap(value);
            return value;
        }
        const auto host = value;
        EndianSwap(value);
        return host;
    }

    static inline void EndianSwap(PhysPreset& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.mass, operation);
        EndianSwap(value.bounce, operation);
        EndianSwap(value.friction, operation);
        EndianSwap(value.bulletForceScale, operation);
        EndianSwap(value.explosiveForceScale, operation);
        EndianSwap(value.sndAliasPrefix, operation);
        EndianSwap(value.piecesSpreadFraction, operation);
        EndianSwap(value.piecesUpwardVelocity, operation);
        EndianSwap(value.canFloat, operation);
        EndianSwap(value.gravityScale, operation);
        EndianSwap(value.centerOfMassOffset, operation);
        EndianSwap(value.buoyancyBoxMin, operation);
        EndianSwap(value.buoyancyBoxMax, operation);
    }

    static inline void EndianSwap(PhysConstraint& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.targetname, operation);
        EndianSwap(value.type, operation);
        EndianSwap(value.attach_point_type1, operation);
        EndianSwap(value.target_index1, operation);
        EndianSwap(value.target_ent1, operation);
        EndianSwap(value.target_bone1, operation);
        EndianSwap(value.attach_point_type2, operation);
        EndianSwap(value.target_index2, operation);
        EndianSwap(value.target_ent2, operation);
        EndianSwap(value.target_bone2, operation);
        EndianSwap(value.offset.v, operation);
        EndianSwap(value.pos.v, operation);
        EndianSwap(value.pos2.v, operation);
        EndianSwap(value.dir.v, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.timeout, operation);
        EndianSwap(value.min_health, operation);
        EndianSwap(value.max_health, operation);
        EndianSwap(value.distance, operation);
        EndianSwap(value.damp, operation);
        EndianSwap(value.power, operation);
        EndianSwap(value.scale.v, operation);
        EndianSwap(value.spin_scale, operation);
        EndianSwap(value.minAngle, operation);
        EndianSwap(value.maxAngle, operation);
        EndianSwap(value.material, operation);
        EndianSwap(value.constraintHandle, operation);
        EndianSwap(value.rope_index, operation);
        EndianSwap(value.centity_num, operation);
    }

    static inline void EndianSwap(PhysConstraints& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.count, operation);
        for (auto& constraint : value.data)
            EndianSwap(constraint, operation);
    }

    static inline void EndianSwap(DestructibleStage& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.showBone, operation);
        EndianSwap(value.breakHealth, operation);
        EndianSwap(value.maxTime, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.breakEffect, operation);
        EndianSwap(value.breakSound, operation);
        EndianSwap(value.breakNotify, operation);
        EndianSwap(value.loopSound, operation);
        EndianSwap(value.spawnModel, operation);
        EndianSwap(value.physPreset, operation);
    }

    static inline void EndianSwap(DestructiblePiece& value, [[maybe_unused]] const EndianOperation operation)
    {
        for (auto& stage : value.stages)
            EndianSwap(stage, operation);
        EndianSwap(value.parentDamagePercent, operation);
        EndianSwap(value.bulletDamageScale, operation);
        EndianSwap(value.explosiveDamageScale, operation);
        EndianSwap(value.meleeDamageScale, operation);
        EndianSwap(value.impactDamageScale, operation);
        EndianSwap(value.entityDamageTransfer, operation);
        EndianSwap(value.physConstraints, operation);
        EndianSwap(value.health, operation);
        EndianSwap(value.damageSound, operation);
        EndianSwap(value.burnEffect, operation);
        EndianSwap(value.burnSound, operation);
        EndianSwap(value.enableLabel, operation);
        EndianSwap(value.hideBones, operation);
    }

    static inline void EndianSwap(DestructibleDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.model, operation);
        EndianSwap(value.pristineModel, operation);
        EndianSwap(value.numPieces, operation);
        EndianSwap(value.pieces, operation);
        EndianSwap(value.clientOnly, operation);
    }

    static inline void EndianSwap(ComPrimaryLight& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cullDist, operation);
        EndianSwap(value.color, operation);
        EndianSwap(value.dir, operation);
        EndianSwap(value.origin, operation);
        EndianSwap(value.radius, operation);
        EndianSwap(value.cosHalfFovOuter, operation);
        EndianSwap(value.cosHalfFovInner, operation);
        EndianSwap(value.cosHalfFovExpanded, operation);
        EndianSwap(value.rotationLimit, operation);
        EndianSwap(value.translationLimit, operation);
        EndianSwap(value.mipDistance, operation);
        EndianSwap(value.diffuseColor, operation);
        EndianSwap(value.specularColor, operation);
        EndianSwap(value.attenuation, operation);
        EndianSwap(value.falloff, operation);
        EndianSwap(value.angle, operation);
        EndianSwap(value.aAbB, operation);
        EndianSwap(value.cookieControl0, operation);
        EndianSwap(value.cookieControl1, operation);
        EndianSwap(value.cookieControl2, operation);
        EndianSwap(value.defName, operation);
    }

    static inline void EndianSwap(ComWaterHeader& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.minx, operation);
        EndianSwap(value.miny, operation);
        EndianSwap(value.maxx, operation);
        EndianSwap(value.maxy, operation);
    }

    static inline void EndianSwap(ComWaterCell& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.waterheight, operation);
    }

    static inline void EndianSwap(ComBurnableHeader& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.minx, operation);
        EndianSwap(value.miny, operation);
        EndianSwap(value.maxx, operation);
        EndianSwap(value.maxy, operation);
    }

    static inline void EndianSwap(ComBurnableSample& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(ComBurnableCell& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.x, operation);
        EndianSwap(value.y, operation);
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(ComWorld& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.isInUse, operation);
        EndianSwap(value.primaryLightCount, operation);
        EndianSwap(value.primaryLights, operation);
        EndianSwap(value.waterHeader, operation);
        EndianSwap(value.numWaterCells, operation);
        EndianSwap(value.waterCells, operation);
        EndianSwap(value.burnableHeader, operation);
        EndianSwap(value.numBurnableCells, operation);
        EndianSwap(value.burnableCells, operation);
    }

    static inline void EndianSwap(pathbasenode_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.vOrigin, operation);
        EndianSwap(value.type, operation);
    }

    static inline void EndianSwap(pathlink_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.fDist, operation);
        EndianSwap(value.nodeNum, operation);
    }

    static inline void EndianSwap(pathnode_constant_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.type, operation);
        EndianSwap(value.spawnflags, operation);
        EndianSwap(value.targetname, operation);
        EndianSwap(value.script_linkName, operation);
        EndianSwap(value.script_noteworthy, operation);
        EndianSwap(value.target, operation);
        EndianSwap(value.animscript, operation);
        EndianSwap(value.animscriptfunc, operation);
        EndianSwap(value.vOrigin, operation);
        EndianSwap(value.fAngle, operation);
        EndianSwap(value.forward, operation);
        EndianSwap(value.fRadius, operation);
        EndianSwap(value.minUseDistSq, operation);
        EndianSwap(value.wOverlapNode, operation);
        EndianSwap(value.wChainId, operation);
        EndianSwap(value.wChainDepth, operation);
        EndianSwap(value.wChainParent, operation);
        EndianSwap(value.totalLinkCount, operation);
        EndianSwap(value.Links, operation);
    }

    static inline void EndianSwap(pathnode_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.constant, operation);

        EndianSwap(value.dynamic.pOwner.number, operation);
        EndianSwap(value.dynamic.pOwner.infoIndex, operation);
        EndianSwap(value.dynamic.iFreeTime, operation);
        EndianSwap(value.dynamic.iValidTime, operation);
        EndianSwap(value.dynamic.inPlayerLOSTime, operation);
        EndianSwap(value.dynamic.wLinkCount, operation);
        EndianSwap(value.dynamic.wOverlapCount, operation);
        EndianSwap(value.dynamic.turretEntNumber, operation);
        EndianSwap(value.dynamic.userCount, operation);

        EndianSwap(value.transient.iSearchFrame, operation);
        EndianSwap(value.transient.pNextOpen, operation);
        EndianSwap(value.transient.pPrevOpen, operation);
        EndianSwap(value.transient.pParent, operation);
        EndianSwap(value.transient.fCost, operation);
        EndianSwap(value.transient.fHeuristic, operation);
        EndianSwap(value.transient.costFactor, operation);
    }

    static inline void EndianSwap(pathnode_tree_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.axis, operation);
        EndianSwap(value.dist, operation);

        if (value.axis < 0)
        {
            EndianSwap(value.u.s.nodeCount, operation);
            EndianSwap(value.u.s.nodes, operation);
        }
        else
        {
            EndianSwap(value.u.child, operation);
        }
    }

    static inline void EndianSwap(PathData& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.nodeCount, operation);
        EndianSwap(value.nodes, operation);
        EndianSwap(value.basenodes, operation);
        EndianSwap(value.chainNodeCount, operation);
        EndianSwap(value.chainNodeForNode, operation);
        EndianSwap(value.nodeForChainNode, operation);
        EndianSwap(value.visBytes, operation);
        EndianSwap(value.pathVis, operation);
        EndianSwap(value.nodeTreeCount, operation);
        EndianSwap(value.nodeTree, operation);
    }

    static inline void EndianSwap(pathnode_tree_info_t& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(pathnode_tree_nodes_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.nodeCount, operation);
        EndianSwap(value.nodes, operation);
    }

    static inline void EndianSwap(GameWorldSp& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.path, operation);
    }

    static inline void EndianSwap(GameWorldMp& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.path, operation);
    }

    static inline void EndianSwap(XAnimNotifyInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.time, operation);
    }

    static inline void EndianSwap(XAnimDeltaPart& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.trans, operation);
        EndianSwap(value.quat, operation);
    }

    static inline void EndianSwap(XAnimPartTrans& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.size, operation);
    }

    static inline void EndianSwap(XAnimPartTransFrames& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.size, operation);
        EndianSwap(value.frames._1, operation);
    }

    static inline void EndianSwap(XAnimDynamicFrames& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(XAnimDeltaPartQuat& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.size, operation);
    }

    static inline void EndianSwap(XAnimDeltaPartQuatDataFrames& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.frames, operation);
    }

    static inline void EndianSwap(XAnimIndices& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(XAnimParts& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.dataByteCount, operation);
        EndianSwap(value.dataShortCount, operation);
        EndianSwap(value.dataIntCount, operation);
        EndianSwap(value.randomDataByteCount, operation);
        EndianSwap(value.randomDataIntCount, operation);
        EndianSwap(value.numframes, operation);
        EndianSwap(value.streamedFileSize, operation);
        EndianSwap(value.randomDataShortCount, operation);
        EndianSwap(value.indexCount, operation);
        EndianSwap(value.framerate, operation);
        EndianSwap(value.frequency, operation);
        EndianSwap(value.primedLength, operation);
        EndianSwap(value.loopEntryTime, operation);
        EndianSwap(value.names, operation);
        EndianSwap(value.dataByte, operation);
        EndianSwap(value.dataShort, operation);
        EndianSwap(value.dataInt, operation);
        EndianSwap(value.randomDataShort, operation);
        EndianSwap(value.randomDataByte, operation);
        EndianSwap(value.randomDataInt, operation);
        EndianSwap(value.indices.data, operation);
        EndianSwap(value.notify, operation);
        EndianSwap(value.deltaPart, operation);
    }

    static inline void EndianSwap(DObjAnimMat& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.quat, operation);
        EndianSwap(value.trans, operation);
        EndianSwap(value.transWeight, operation);
    }

    static inline void EndianSwap(GfxPackedVertex& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.xyz, operation);
        EndianSwap(value.binormalSign, operation);
        EndianSwap(value.color, operation);
        EndianSwap(value.texCoord, operation);
        EndianSwap(value.normal, operation);
        EndianSwap(value.tangent, operation);
    }

    static inline void EndianSwap(GfxPackedVertexQuant& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(XSurfaceCollisionAabb& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
    }

    static inline void EndianSwap(XSurfaceCollisionNode& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.aabb, operation);
        EndianSwap(value.childBeginIndex, operation);
        EndianSwap(value.childCount, operation);
    }

    static inline void EndianSwap(XSurfaceCollisionLeaf& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.triangleBeginIndex, operation);
    }

    static inline void EndianSwap(XSurfaceCollisionTree& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.trans, operation);
        EndianSwap(value.scale, operation);
        EndianSwap(value.nodeCount, operation);
        EndianSwap(value.nodes, operation);
        EndianSwap(value.leafCount, operation);
        EndianSwap(value.leafs, operation);
    }

    static inline void EndianSwap(XRigidVertList& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.boneOffset, operation);
        EndianSwap(value.vertCount, operation);
        EndianSwap(value.triOffset, operation);
        EndianSwap(value.triCount, operation);
        EndianSwap(value.collisionTree, operation);
    }

    static inline void EndianSwap(XSurfaceVertexInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.vertCount, operation);
        EndianSwap(value.vertsBlend, operation);
        EndianSwap(value.tensionData, operation);
    }

    static inline void EndianSwap(GfxPackedVertex0Union& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(XSurface& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.flags, operation);
        EndianSwap(value.vertCount, operation);
        EndianSwap(value.triCount, operation);
        EndianSwap(value.triIndices, operation);
        EndianSwap(value.vertInfo, operation);
        EndianSwap(value.verts0.data, operation);
        EndianSwap(value.vertList, operation);
        EndianSwap(value.partBits, operation);
    }

    static inline void EndianSwap(XModelLodInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.dist, operation);
        EndianSwap(value.numsurfs, operation);
        EndianSwap(value.surfIndex, operation);
        EndianSwap(value.partBits, operation);
    }

    static inline void EndianSwap(XModelCollSurf_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.boneIdx, operation);
        EndianSwap(value.contents, operation);
        EndianSwap(value.surfFlags, operation);
    }

    static inline void EndianSwap(XBoneInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.bounds, operation);
        EndianSwap(value.offset, operation);
        EndianSwap(value.radiusSquared, operation);
    }

    static inline void EndianSwap(XModelHighMipBounds& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.center, operation);
        EndianSwap(value.himipRadiusSq, operation);
    }

    static inline void EndianSwap(XModelStreamInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.highMipBounds, operation);
    }

    static inline void EndianSwap(cplane_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.normal, operation);
        EndianSwap(value.dist, operation);
    }

    static inline void EndianSwap(cbrushside_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.plane, operation);
        EndianSwap(value.cflags, operation);
        EndianSwap(value.sflags, operation);
    }

    static inline void EndianSwap(vec3_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.v, operation);
    }

    static inline void EndianSwap(cStaticModel_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.writable.nextModelInWorldSector, operation);
        EndianSwap(value.xmodel, operation);
        EndianSwap(value.origin, operation);
        EndianSwap(value.invScaledAxis, operation);
        EndianSwap(value.absmin, operation);
        EndianSwap(value.absmax, operation);
    }

    static inline void EndianSwap(dmaterial_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.surfaceFlags, operation);
        EndianSwap(value.contentFlags, operation);
    }

    static inline void EndianSwap(cNode_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.plane, operation);
        EndianSwap(value.children, operation);
    }

    static inline void EndianSwap(cLeaf_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.firstCollAabbIndex, operation);
        EndianSwap(value.collAabbCount, operation);
        EndianSwap(value.brushContents, operation);
        EndianSwap(value.terrainContents, operation);
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.leafBrushNode, operation);
        EndianSwap(value.cluster, operation);
    }

    static inline void EndianSwap(cLeafBrushNodeLeaf_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.brushes, operation);
    }

    static inline void EndianSwap(cLeafBrushNodeData_t& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(cLeafBrushNode_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        const auto leafBrushCount = EndianSwapDiscriminator(value.leafBrushCount, operation);
        EndianSwap(value.contents, operation);

        if (leafBrushCount > 0)
        {
            EndianSwap(value.data.leaf.brushes, operation);
        }
        else
        {
            EndianSwap(value.data.children.dist, operation);
            EndianSwap(value.data.children.range, operation);
            EndianSwap(value.data.children.childOffset, operation);
        }
    }

    static inline void EndianSwap(CollisionBorder& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.distEq, operation);
        EndianSwap(value.zBase, operation);
        EndianSwap(value.zSlope, operation);
        EndianSwap(value.start, operation);
        EndianSwap(value.length, operation);
    }

    static inline void EndianSwap(CollisionPartition& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.firstTri, operation);
        EndianSwap(value.nuinds, operation);
        EndianSwap(value.fuind, operation);
        EndianSwap(value.borders, operation);
    }

    static inline void EndianSwap(CollisionAabbTree& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.origin, operation);
        EndianSwap(value.materialIndex, operation);
        EndianSwap(value.childCount, operation);
        EndianSwap(value.halfSize, operation);
        EndianSwap(value.u.firstChildIndex, operation);
    }

    static inline void EndianSwap(cmodel_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.radius, operation);
        EndianSwap(value.leaf, operation);
    }

    static inline void EndianSwap(cbrush_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.contents, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.numsides, operation);
        EndianSwap(value.sides, operation);
        EndianSwap(value.axial_cflags, operation);
        EndianSwap(value.axial_sflags, operation);
        EndianSwap(value.numverts, operation);
        EndianSwap(value.verts, operation);
    }

    static inline void EndianSwap(XModelPiece& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.model, operation);
        EndianSwap(value.offset, operation);
    }

    static inline void EndianSwap(XModelPieces& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.numpieces, operation);
        EndianSwap(value.pieces, operation);
    }

    static inline void EndianSwap(DynEntityDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.type, operation);
        EndianSwap(value.pose.quat, operation);
        EndianSwap(value.pose.origin, operation);
        EndianSwap(value.xModel, operation);
        EndianSwap(value.destroyedxModel, operation);
        EndianSwap(value.brushModel, operation);
        EndianSwap(value.physicsBrushModel, operation);
        EndianSwap(value.destroyFx, operation);
        EndianSwap(value.destroySound, operation);
        EndianSwap(value.destroyPieces, operation);
        EndianSwap(value.physPreset, operation);
        EndianSwap(value.physConstraints, operation);
        EndianSwap(value.health, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.contents, operation);
        EndianSwap(value.targetname, operation);
        EndianSwap(value.target, operation);
    }

    static inline void EndianSwap(DynEntityPose& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.pose.quat, operation);
        EndianSwap(value.pose.origin, operation);
        EndianSwap(value.radius, operation);
    }

    static inline void EndianSwap(DynEntityClient& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.physObjId, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.lightingHandle, operation);
        EndianSwap(value.health, operation);
        EndianSwap(value.burnTime, operation);
        EndianSwap(value.fadeTime, operation);
        EndianSwap(value.physicsStartTime, operation);
    }

    static inline void EndianSwap(DynEntityServer& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.flags, operation);
        EndianSwap(value.health, operation);
    }

    static inline void EndianSwap(DynEntityColl& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.sector, operation);
        EndianSwap(value.nextEntInSector, operation);
        EndianSwap(value.linkMins, operation);
        EndianSwap(value.linkMaxs, operation);
        EndianSwap(value.contents, operation);
    }

    static inline void EndianSwap(par_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.p, operation);
        EndianSwap(value.p0, operation);
        EndianSwap(value.p_prev, operation);
        EndianSwap(value.flags, operation);
    }

    static inline void EndianSwap(constraint_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.p, operation);
        EndianSwap(value.type, operation);
        EndianSwap(value.entity_index, operation);
        EndianSwap(value.bone_name_hash, operation);
    }

    static inline void EndianSwap(rope_frame_verts_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.num_verts, operation);
        EndianSwap(value.v, operation);
    }

    static inline void EndianSwap(rope_client_verts_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        for (auto& frame : value.frame_verts)
            EndianSwap(frame, operation);
        EndianSwap(value.frame_index, operation);
    }

    static inline void EndianSwap(rope_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        for (auto& particle : value.m_particles)
            EndianSwap(particle, operation);
        for (auto& constraint : value.m_constraints)
            EndianSwap(constraint, operation);
        EndianSwap(value.m_entity_anchors, operation);
        EndianSwap(value.m_num_particles, operation);
        EndianSwap(value.m_num_constraints, operation);
        EndianSwap(value.m_num_entity_anchors, operation);
        EndianSwap(value.m_num_draw_verts, operation);
        EndianSwap(value.m_client_verts, operation);
        EndianSwap(value.m_min, operation);
        EndianSwap(value.m_max, operation);
        EndianSwap(value.m_start, operation);
        EndianSwap(value.m_end, operation);
        EndianSwap(value.m_in_use, operation);
        EndianSwap(value.m_visible, operation);
        EndianSwap(value.m_dist_constraint, operation);
        EndianSwap(value.m_flags, operation);
        EndianSwap(value.m_material, operation);
        EndianSwap(value.m_seglen, operation);
        EndianSwap(value.m_length, operation);
        EndianSwap(value.m_width, operation);
        EndianSwap(value.m_scale, operation);
        EndianSwap(value.m_force_scale, operation);
        EndianSwap(value.m_health, operation);
        EndianSwap(value.m_frame, operation);
        EndianSwap(value.m_stable_count, operation);
        EndianSwap(value.m_static_rope, operation);
        EndianSwap(value.m_lightingHandle, operation);
    }

    static inline void EndianSwap(clipMap_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.isInUse, operation);
        EndianSwap(value.planeCount, operation);
        EndianSwap(value.planes, operation);
        EndianSwap(value.numStaticModels, operation);
        EndianSwap(value.staticModelList, operation);
        EndianSwap(value.numMaterials, operation);
        EndianSwap(value.materials, operation);
        EndianSwap(value.numBrushSides, operation);
        EndianSwap(value.brushsides, operation);
        EndianSwap(value.numNodes, operation);
        EndianSwap(value.nodes, operation);
        EndianSwap(value.numLeafs, operation);
        EndianSwap(value.leafs, operation);
        EndianSwap(value.leafbrushNodesCount, operation);
        EndianSwap(value.leafbrushNodes, operation);
        EndianSwap(value.numLeafBrushes, operation);
        EndianSwap(value.leafbrushes, operation);
        EndianSwap(value.numLeafSurfaces, operation);
        EndianSwap(value.leafsurfaces, operation);
        EndianSwap(value.vertCount, operation);
        EndianSwap(value.verts, operation);
        EndianSwap(value.numBrushVerts, operation);
        EndianSwap(value.brushVerts, operation);
        EndianSwap(value.nuinds, operation);
        EndianSwap(value.uinds, operation);
        EndianSwap(value.triCount, operation);
        EndianSwap(value.triIndices, operation);
        EndianSwap(value.triEdgeIsWalkable, operation);
        EndianSwap(value.borderCount, operation);
        EndianSwap(value.borders, operation);
        EndianSwap(value.partitionCount, operation);
        EndianSwap(value.partitions, operation);
        EndianSwap(value.aabbTreeCount, operation);
        EndianSwap(value.aabbTrees, operation);
        EndianSwap(value.numSubModels, operation);
        EndianSwap(value.cmodels, operation);
        EndianSwap(value.numBrushes, operation);
        EndianSwap(value.brushes, operation);
        EndianSwap(value.numClusters, operation);
        EndianSwap(value.clusterBytes, operation);
        EndianSwap(value.visibility, operation);
        EndianSwap(value.vised, operation);
        EndianSwap(value.mapEnts, operation);
        EndianSwap(value.box_brush, operation);
        EndianSwap(value.box_model, operation);
        EndianSwap(value.originalDynEntCount, operation);
        EndianSwap(value.dynEntCount, operation);
        EndianSwap(value.dynEntDefList, operation);
        EndianSwap(value.dynEntPoseList, operation);
        EndianSwap(value.dynEntClientList, operation);
        EndianSwap(value.dynEntServerList, operation);
        EndianSwap(value.dynEntCollList, operation);
        EndianSwap(value.num_constraints, operation);
        EndianSwap(value.constraints, operation);
        EndianSwap(value.max_ropes, operation);
        EndianSwap(value.ropes, operation);
        EndianSwap(value.checksum, operation);
    }

    static inline void EndianSwap(MapEnts& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.entityString, operation);
        EndianSwap(value.numEntityChars, operation);
    }

    static inline void EndianSwap(BrushWrapper& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.contents, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.numsides, operation);
        EndianSwap(value.sides, operation);
        EndianSwap(value.axialCFlags, operation);
        EndianSwap(value.axialSFlags, operation);
        EndianSwap(value.numverts, operation);
        EndianSwap(value.verts, operation);
        EndianSwap(value.planes, operation);
    }

    static inline void EndianSwap(PhysGeomInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.brush, operation);
        EndianSwap(value.type, operation);
        EndianSwap(value.orientation, operation);
        EndianSwap(value.offset, operation);
        EndianSwap(value.halfLengths, operation);
    }

    static inline void EndianSwap(PhysGeomList& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.count, operation);
        EndianSwap(value.geoms, operation);
        EndianSwap(value.contents, operation);
    }

    static inline void EndianSwap(Collmap& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.geomList, operation);
    }

    static inline void EndianSwap(XModelQuat& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.v, operation);
    }

    static inline void EndianSwap(XModel& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.boneNames, operation);
        EndianSwap(value.parentList, operation);
        EndianSwap(value.quats, operation);
        EndianSwap(value.trans, operation);
        EndianSwap(value.partClassification, operation);
        EndianSwap(value.baseMat, operation);
        EndianSwap(value.surfs, operation);
        EndianSwap(value.materialHandles, operation);
        for (auto& lodInfo : value.lodInfo)
            EndianSwap(lodInfo, operation);
        EndianSwap(value.collSurfs, operation);
        EndianSwap(value.numCollSurfs, operation);
        EndianSwap(value.contents, operation);
        EndianSwap(value.boneInfo, operation);
        EndianSwap(value.radius, operation);
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.numLods, operation);
        EndianSwap(value.collLod, operation);
        EndianSwap(value.streamInfo, operation);
        EndianSwap(value.memUsage, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.physPreset, operation);
        EndianSwap(value.collmaps, operation);
        EndianSwap(value.physConstraints, operation);
    }

    static inline void EndianSwap(snd_asset& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.version, operation);
        EndianSwap(value.frame_count, operation);
        EndianSwap(value.frame_rate, operation);
        EndianSwap(value.channel_count, operation);
        EndianSwap(value.header_size, operation);
        EndianSwap(value.block_size, operation);
        EndianSwap(value.buffer_size, operation);
        EndianSwap(value.format, operation);
        EndianSwap(value.channel_flags, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.seek_table_count, operation);
        EndianSwap(value.seek_table, operation);
        EndianSwap(value.data_size, operation);
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(LoadedSound& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.sound, operation);
    }

    static inline void EndianSwap(PrimedSound& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.buffer, operation);
        EndianSwap(value.size, operation);
    }

    static inline void EndianSwap(StreamedSound& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.filename, operation);
        EndianSwap(value.primeSnd, operation);
    }

    static inline void EndianSwap(SoundFileRef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.loadSnd, operation);
    }

    static inline void EndianSwap(SoundFile& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.u, operation);
    }

    static inline void EndianSwap(snd_alias_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.id, operation);
        EndianSwap(value.subtitle, operation);
        EndianSwap(value.secondaryname, operation);
        EndianSwap(value.soundFile, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.duck, operation);
        EndianSwap(value.contextType, operation);
        EndianSwap(value.contextValue, operation);
        EndianSwap(value.fluxTime, operation);
        EndianSwap(value.startDelay, operation);
        EndianSwap(value.reverbSend, operation);
        EndianSwap(value.centerSend, operation);
        EndianSwap(value.volMin, operation);
        EndianSwap(value.volMax, operation);
        EndianSwap(value.teamVolMod, operation);
        EndianSwap(value.pitchMin, operation);
        EndianSwap(value.pitchMax, operation);
        EndianSwap(value.teamPitchMod, operation);
        EndianSwap(value.distMin, operation);
        EndianSwap(value.distMax, operation);
        EndianSwap(value.distReverbMax, operation);
        EndianSwap(value.envelopMin, operation);
        EndianSwap(value.envelopMax, operation);
        EndianSwap(value.envelopPercentage, operation);
    }

    static inline void EndianSwap(snd_alias_list_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.id, operation);
        EndianSwap(value.head, operation);
        EndianSwap(value.count, operation);
        EndianSwap(value.sequence, operation);
    }

    static inline void EndianSwap(SndIndexEntry& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.value, operation);
        EndianSwap(value.next, operation);
    }

    static inline void EndianSwap(snd_radverb& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.id, operation);
        EndianSwap(value.smoothing, operation);
        EndianSwap(value.earlyTime, operation);
        EndianSwap(value.lateTime, operation);
        EndianSwap(value.earlyGain, operation);
        EndianSwap(value.lateGain, operation);
        EndianSwap(value.returnGain, operation);
        EndianSwap(value.earlyLpf, operation);
        EndianSwap(value.lateLpf, operation);
        EndianSwap(value.inputLpf, operation);
        EndianSwap(value.dampLpf, operation);
        EndianSwap(value.wallReflect, operation);
        EndianSwap(value.dryGain, operation);
        EndianSwap(value.earlySize, operation);
        EndianSwap(value.lateSize, operation);
        EndianSwap(value.diffusion, operation);
    }

    static inline void EndianSwap(snd_snapshot& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.id, operation);
        EndianSwap(value.occlusionId, operation);
        EndianSwap(value.fadeIn, operation);
        EndianSwap(value.fadeOut, operation);
        EndianSwap(value.distance, operation);
        EndianSwap(value.fadeInCurve, operation);
        EndianSwap(value.fadeOutCurve, operation);
        EndianSwap(value.attenuation, operation);
    }

    static inline void EndianSwap(SndBank& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.aliasCount, operation);
        EndianSwap(value.alias, operation);
        EndianSwap(value.aliasIndex, operation);
        EndianSwap(value.packHash, operation);
        EndianSwap(value.packLocation, operation);
        EndianSwap(value.radverbCount, operation);
        EndianSwap(value.radverbs, operation);
        EndianSwap(value.snapshotCount, operation);
        EndianSwap(value.snapshots, operation);
    }

    static inline void EndianSwap(SndPatch& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.elementCount, operation);
        EndianSwap(value.elements, operation);
        EndianSwap(value.fileCount, operation);
        EndianSwap(value.files, operation);
    }

    static inline void EndianSwap(snd_group& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.id, operation);
        EndianSwap(value.parentIndex, operation);
        EndianSwap(value.category, operation);
        EndianSwap(value.attenuationSp, operation);
        EndianSwap(value.attenuationMp, operation);
    }

    static inline void EndianSwap(snd_curve& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.id, operation);
        EndianSwap(value.points, operation);
    }

    static inline void EndianSwap(snd_pan& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.id, operation);
        EndianSwap(value.front, operation);
        EndianSwap(value.back, operation);
        EndianSwap(value.center, operation);
        EndianSwap(value.lfe, operation);
        EndianSwap(value.left, operation);
        EndianSwap(value.right, operation);
    }

    static inline void EndianSwap(snd_snapshot_group& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(snd_context& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.type, operation);
        EndianSwap(value.valueCount, operation);
        EndianSwap(value.values, operation);
    }

    static inline void EndianSwap(snd_master& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.id, operation);
        EndianSwap(value.params, operation);
    }

    static inline void EndianSwap(SndDriverGlobals& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.groupCount, operation);
        EndianSwap(value.groups, operation);
        EndianSwap(value.curveCount, operation);
        EndianSwap(value.curves, operation);
        EndianSwap(value.panCount, operation);
        EndianSwap(value.pans, operation);
        EndianSwap(value.snapshotGroupCount, operation);
        EndianSwap(value.snapshotGroups, operation);
        EndianSwap(value.contextCount, operation);
        EndianSwap(value.contexts, operation);
        EndianSwap(value.masterCount, operation);
        EndianSwap(value.masters, operation);
    }

    static inline void EndianSwap(Glyph& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.letter, operation);
        EndianSwap(value.s0, operation);
        EndianSwap(value.t0, operation);
        EndianSwap(value.s1, operation);
        EndianSwap(value.t1, operation);
    }

    static inline void EndianSwap(Font_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.fontName, operation);
        EndianSwap(value.pixelHeight, operation);
        EndianSwap(value.glyphCount, operation);
        EndianSwap(value.material, operation);
        EndianSwap(value.glowMaterial, operation);
        EndianSwap(value.glyphs, operation);
    }

    static inline void EndianSwap(MenuList& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.menuCount, operation);
        EndianSwap(value.menus, operation);
    }

    static inline void EndianSwap(rectDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.x, operation);
        EndianSwap(value.y, operation);
        EndianSwap(value.w, operation);
        EndianSwap(value.h, operation);
        EndianSwap(value.horzAlign, operation);
        EndianSwap(value.vertAlign, operation);
    }

    static inline void EndianSwap(windowDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.rect, operation);
        EndianSwap(value.rectClient, operation);
        EndianSwap(value.group, operation);
        EndianSwap(value.frameTexSize, operation);
        EndianSwap(value.frameSize, operation);
        EndianSwap(value.ownerDraw, operation);
        EndianSwap(value.ownerDrawFlags, operation);
        EndianSwap(value.borderSize, operation);
        EndianSwap(value.staticFlags, operation);
        EndianSwap(value.dynamicFlags, operation);
        EndianSwap(value.nextTime, operation);
        EndianSwap(value.foreColor, operation);
        EndianSwap(value.backColor, operation);
        EndianSwap(value.borderColor, operation);
        EndianSwap(value.outlineColor, operation);
        EndianSwap(value.rotation, operation);
        EndianSwap(value.background, operation);
    }

    static inline void EndianSwap(ScriptCondition& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.constructID, operation);
        EndianSwap(value.blockID, operation);
        EndianSwap(value.next, operation);
    }

    static inline void EndianSwap(operandInternalDataUnion& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.intVal, operation);
    }

    static inline void EndianSwap(Operand& value, [[maybe_unused]] const EndianOperation operation)
    {
        const auto dataType = EndianSwapDiscriminator(value.dataType, operation);

        switch (dataType)
        {
        case T5Xenon::VAL_INT:
            EndianSwap(value.internals.intVal, operation);
            break;

        case T5Xenon::VAL_FLOAT:
            EndianSwap(value.internals.floatVal, operation);
            break;

        case T5Xenon::VAL_STRING:
            EndianSwap(value.internals.string, operation);
            break;

        default:
            assert(false);
            break;
        }
    }

    // expressionRpn selects the union member before swapping.
    static inline void EndianSwap(expressionRpnDataUnion&, const EndianOperation) {}

    static inline void EndianSwap(expressionRpn& value, [[maybe_unused]] const EndianOperation operation)
    {
        const auto type = EndianSwapDiscriminator(value.type, operation);

        switch (type)
        {
        case T5Xenon::RPN_CONSTANT:
            EndianSwap(value.data.constant, operation);
            break;

        case T5Xenon::RPN_CMD_IDX:
            EndianSwap(value.data.cmdIdx, operation);
            break;

        case T5Xenon::RPN_CMD:
            EndianSwap(value.data.cmd, operation);
            break;

        case T5Xenon::RPN_END:
            break;

        default:
            assert(false);
            break;
        }
    }

    static inline void EndianSwap(ExpressionStatement& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.filename, operation);
        EndianSwap(value.line, operation);
        EndianSwap(value.numRpn, operation);
        EndianSwap(value.rpn, operation);
    }

    static inline void EndianSwap(GenericEventScript& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.prerequisites, operation);
        EndianSwap(value.condition, operation);
        EndianSwap(value.type, operation);
        EndianSwap(value.action, operation);
        EndianSwap(value.blockID, operation);
        EndianSwap(value.constructID, operation);
        EndianSwap(value.next, operation);
    }

    static inline void EndianSwap(GenericEventHandler& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.eventScript, operation);
        EndianSwap(value.next, operation);
    }

    static inline void EndianSwap(ItemKeyHandler& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.key, operation);
        EndianSwap(value.keyScript, operation);
        EndianSwap(value.next, operation);
    }

    static inline void EndianSwap(textExp_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.textExp, operation);
    }

    static inline void EndianSwap(enumDvarDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.enumDvarName, operation);
    }

    static inline void EndianSwap(editFieldDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cursorPos, operation);
        EndianSwap(value.minVal, operation);
        EndianSwap(value.maxVal, operation);
        EndianSwap(value.defVal, operation);
        EndianSwap(value.range, operation);
        EndianSwap(value.maxChars, operation);
        EndianSwap(value.maxCharsGotoNext, operation);
        EndianSwap(value.maxPaintChars, operation);
        EndianSwap(value.paintOffset, operation);
    }

    static inline void EndianSwap(columnInfo_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.elementStyle, operation);
        EndianSwap(value.maxChars, operation);
        EndianSwap(value.rect, operation);
    }

    static inline void EndianSwap(MenuCell& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.type, operation);
        EndianSwap(value.maxChars, operation);
        EndianSwap(value.stringValue, operation);
    }

    static inline void EndianSwap(MenuRow& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cells, operation);
        EndianSwap(value.eventName, operation);
        EndianSwap(value.onFocusEventName, operation);
        EndianSwap(value.status, operation);
        EndianSwap(value.name, operation);
    }

    static inline void EndianSwap(listBoxDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cursorPos, operation);
        EndianSwap(value.startPos, operation);
        EndianSwap(value.endPos, operation);
        EndianSwap(value.drawPadding, operation);
        EndianSwap(value.elementWidth, operation);
        EndianSwap(value.elementHeight, operation);
        EndianSwap(value.numColumns, operation);
        EndianSwap(value.special, operation);
        for (auto& column : value.columnInfo)
            EndianSwap(column, operation);
        EndianSwap(value.notselectable, operation);
        EndianSwap(value.noScrollBars, operation);
        EndianSwap(value.usePaging, operation);
        EndianSwap(value.selectBorder, operation);
        EndianSwap(value.disableColor, operation);
        EndianSwap(value.focusColor, operation);
        EndianSwap(value.elementHighlightColor, operation);
        EndianSwap(value.elementBackgroundColor, operation);
        EndianSwap(value.selectIcon, operation);
        EndianSwap(value.backgroundItemListbox, operation);
        EndianSwap(value.highlightTexture, operation);
        EndianSwap(value.noBlinkingHighlight, operation);
        EndianSwap(value.rows, operation);
        EndianSwap(value.maxRows, operation);
        EndianSwap(value.rowCount, operation);
    }

    static inline void EndianSwap(multiDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.dvarList, operation);
        EndianSwap(value.dvarStr, operation);
        EndianSwap(value.dvarValue, operation);
        EndianSwap(value.count, operation);
        EndianSwap(value.actionOnEnterPressOnly, operation);
        EndianSwap(value.strDef, operation);
    }

    static inline void EndianSwap(focusDefData_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(focusItemDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.onKey, operation);
        EndianSwap(value.focusTypeData.data, operation);
    }

    static inline void EndianSwap(gameMsgDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.gameMsgWindowIndex, operation);
        EndianSwap(value.gameMsgWindowMode, operation);
    }

    static inline void EndianSwap(textDefData_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(textDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        for (auto& rect : value.textRect)
            EndianSwap(rect, operation);
        EndianSwap(value.alignment, operation);
        EndianSwap(value.fontEnum, operation);
        EndianSwap(value.itemFlags, operation);
        EndianSwap(value.textAlignMode, operation);
        EndianSwap(value.textalignx, operation);
        EndianSwap(value.textaligny, operation);
        EndianSwap(value.textscale, operation);
        EndianSwap(value.textStyle, operation);
        EndianSwap(value.text, operation);
        EndianSwap(value.textExpData, operation);
        EndianSwap(value.textTypeData.data, operation);
    }

    static inline void EndianSwap(imageDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.materialExp, operation);
    }

    static inline void EndianSwap(ownerDrawDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.dataExp, operation);
    }

    static inline void EndianSwap(itemDefData_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(rectData_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.rectXExp, operation);
        EndianSwap(value.rectYExp, operation);
        EndianSwap(value.rectWExp, operation);
        EndianSwap(value.rectHExp, operation);
    }

    static inline void EndianSwap(animParamsDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.rectClient, operation);
        EndianSwap(value.borderSize, operation);
        EndianSwap(value.foreColor, operation);
        EndianSwap(value.backColor, operation);
        EndianSwap(value.borderColor, operation);
        EndianSwap(value.outlineColor, operation);
        EndianSwap(value.textScale, operation);
        EndianSwap(value.rotation, operation);
        EndianSwap(value.onEvent, operation);
    }

    static inline void EndianSwap(UIAnimInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.animStateCount, operation);
        EndianSwap(value.animStates, operation);
        EndianSwap(value.animating, operation);
        EndianSwap(value.animStartTime, operation);
        EndianSwap(value.animDuration, operation);
    }

    static inline void EndianSwap(itemDef_s& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.window, operation);
        EndianSwap(value.type, operation);
        EndianSwap(value.dataType, operation);
        EndianSwap(value.imageTrack, operation);
        EndianSwap(value.dvar, operation);
        EndianSwap(value.dvarTest, operation);
        EndianSwap(value.enableDvar, operation);
        EndianSwap(value.dvarFlags, operation);
        EndianSwap(value.typeData.data, operation);
        EndianSwap(value.parent, operation);
        EndianSwap(value.rectExpData, operation);
        EndianSwap(value.visibleExp, operation);
        EndianSwap(value.showBits, operation);
        EndianSwap(value.hideBits, operation);
        EndianSwap(value.forecolorAExp, operation);
        EndianSwap(value.ui3dWindowId, operation);
        EndianSwap(value.onEvent, operation);
        EndianSwap(value.animInfo, operation);
    }

    static inline void EndianSwap(menuDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.window, operation);
        EndianSwap(value.font, operation);
        EndianSwap(value.fullScreen, operation);
        EndianSwap(value.ui3dWindowId, operation);
        EndianSwap(value.itemCount, operation);
        EndianSwap(value.fontIndex, operation);
        EndianSwap(value.cursorItem, operation);
        EndianSwap(value.fadeCycle, operation);
        EndianSwap(value.priority, operation);
        EndianSwap(value.fadeClamp, operation);
        EndianSwap(value.fadeAmount, operation);
        EndianSwap(value.fadeInAmount, operation);
        EndianSwap(value.blurRadius, operation);
        EndianSwap(value.openSlideSpeed, operation);
        EndianSwap(value.closeSlideSpeed, operation);
        EndianSwap(value.openSlideDirection, operation);
        EndianSwap(value.closeSlideDirection, operation);
        EndianSwap(value.initialRectInfo, operation);
        EndianSwap(value.openFadingTime, operation);
        EndianSwap(value.closeFadingTime, operation);
        EndianSwap(value.fadeTimeCounter, operation);
        EndianSwap(value.slideTimeCounter, operation);
        EndianSwap(value.onEvent, operation);
        EndianSwap(value.onKey, operation);
        EndianSwap(value.visibleExp, operation);
        EndianSwap(value.showBits, operation);
        EndianSwap(value.hideBits, operation);
        EndianSwap(value.allowedBinding, operation);
        EndianSwap(value.soundName, operation);
        EndianSwap(value.imageTrack, operation);
        EndianSwap(value.control, operation);
        EndianSwap(value.focusColor, operation);
        EndianSwap(value.disableColor, operation);
        EndianSwap(value.rectXExp, operation);
        EndianSwap(value.rectYExp, operation);
        EndianSwap(value.items, operation);
    }

    static inline void EndianSwap(FxIntRange& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.base, operation);
        EndianSwap(value.amplitude, operation);
    }

    static inline void EndianSwap(FxFloatRange& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.base, operation);
        EndianSwap(value.amplitude, operation);
    }

    static inline void EndianSwap(FxElemVec3Range& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.base, operation);
        EndianSwap(value.amplitude, operation);
    }

    static inline void EndianSwap(FxSpawnDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.looping.intervalMsec, operation);
        EndianSwap(value.looping.count, operation);
    }

    static inline void EndianSwap(FxElemAtlas& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.entryCountAndIndexRange, operation);
    }

    static inline void EndianSwap(FxElemVelStateInFrame& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.velocity, operation);
        EndianSwap(value.totalDelta, operation);
    }

    static inline void EndianSwap(FxElemVelStateSample& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.local, operation);
        EndianSwap(value.world, operation);
    }

    static inline void EndianSwap(FxElemVisualState& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.rotationDelta, operation);
        EndianSwap(value.rotationTotal, operation);
        EndianSwap(value.size, operation);
        EndianSwap(value.scale, operation);
    }

    static inline void EndianSwap(FxElemVisStateSample& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.base, operation);
        EndianSwap(value.amplitude, operation);
    }

    static inline void EndianSwap(FxElemMarkVisuals& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.materials, operation);
    }

    static inline void EndianSwap(FxEffectDefRef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
    }

    static inline void EndianSwap(FxElemVisuals& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.anonymous, operation);
    }

    static inline void EndianSwap(FxElemDefVisuals& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.markArray, operation);
    }

    static inline void EndianSwap(FxTrailVertex& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.pos, operation);
        EndianSwap(value.normal, operation);
        EndianSwap(value.texCoord, operation);
    }

    static inline void EndianSwap(FxTrailDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.scrollTimeMsec, operation);
        EndianSwap(value.repeatDist, operation);
        EndianSwap(value.splitDist, operation);
        EndianSwap(value.vertCount, operation);
        EndianSwap(value.verts, operation);
        EndianSwap(value.indCount, operation);
        EndianSwap(value.inds, operation);
    }

    static inline void EndianSwap(FxElemDefUnion& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cloudDensityRange, operation);
    }

    static inline void EndianSwap(FxElemSpawnSound& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.spawnSound, operation);
    }

    static inline void EndianSwap(FxElemDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.flags, operation);
        EndianSwap(value.spawn, operation);
        EndianSwap(value.spawnRange, operation);
        EndianSwap(value.fadeInRange, operation);
        EndianSwap(value.fadeOutRange, operation);
        EndianSwap(value.spawnFrustumCullRadius, operation);
        EndianSwap(value.spawnDelayMsec, operation);
        EndianSwap(value.lifeSpanMsec, operation);
        for (auto& range : value.spawnOrigin)
            EndianSwap(range, operation);
        EndianSwap(value.spawnOffsetRadius, operation);
        EndianSwap(value.spawnOffsetHeight, operation);
        for (auto& range : value.spawnAngles)
            EndianSwap(range, operation);
        for (auto& range : value.angularVelocity)
            EndianSwap(range, operation);
        EndianSwap(value.initialRotation, operation);
        EndianSwap(value.rotationAxis, operation);
        EndianSwap(value.gravity, operation);
        EndianSwap(value.reflectionFactor, operation);
        EndianSwap(value.atlas, operation);
        EndianSwap(value.windInfluence, operation);
        EndianSwap(value.velSamples, operation);
        EndianSwap(value.visSamples, operation);
        EndianSwap(value.visuals, operation);
        EndianSwap(value.collMins, operation);
        EndianSwap(value.collMaxs, operation);
        EndianSwap(value.effectOnImpact, operation);
        EndianSwap(value.effectOnDeath, operation);
        EndianSwap(value.effectEmitted, operation);
        EndianSwap(value.emitDist, operation);
        EndianSwap(value.emitDistVariance, operation);
        EndianSwap(value.effectAttached, operation);
        EndianSwap(value.trailDef, operation);
        EndianSwap(value.alphaFadeTimeMsec, operation);
        EndianSwap(value.maxWindStrength, operation);
        EndianSwap(value.spawnIntervalAtMaxWind, operation);
        EndianSwap(value.lifespanAtMaxWind, operation);
        EndianSwap(value.u, operation);
        EndianSwap(value.spawnSound, operation);
        EndianSwap(value.billboardPivot, operation);
    }

    static inline void EndianSwap(FxEffectDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.totalSize, operation);
        EndianSwap(value.msecLoopingLife, operation);
        EndianSwap(value.elemDefCountLooping, operation);
        EndianSwap(value.elemDefCountOneShot, operation);
        EndianSwap(value.elemDefCountEmission, operation);
        EndianSwap(value.elemDefs, operation);
        EndianSwap(value.boundingBoxDim, operation);
        EndianSwap(value.boundingSphere, operation);
    }

    static inline void EndianSwap(FxImpactEntry& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.nonflesh, operation);
        EndianSwap(value.flesh, operation);
    }

    static inline void EndianSwap(FxImpactTable& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.table, operation);
    }

    static inline void EndianSwap(StringTableCell& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.string, operation);
        EndianSwap(value.hash, operation);
    }

    static inline void EndianSwap(StringTable& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.columnCount, operation);
        EndianSwap(value.rowCount, operation);
        EndianSwap(value.values, operation);
        EndianSwap(value.cellIndex, operation);
    }

    static inline void EndianSwap(PackIndex& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.packIndex, operation);
        EndianSwap(value.packType, operation);
    }

    static inline void EndianSwap(XGlobals& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.xanimStreamBufferSize, operation);
        EndianSwap(value.cinematicMaxWidth, operation);
        EndianSwap(value.cinematicMaxHeight, operation);
        EndianSwap(value.extracamResolution, operation);
        EndianSwap(value.gumpReserve, operation);
        EndianSwap(value.screenClearColor, operation);
    }

    static inline void EndianSwap(TextureListElement& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.texture, operation);
    }

    static inline void EndianSwap(TextureList& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.count, operation);
        EndianSwap(value.elements, operation);
    }

    static inline void EndianSwap(ddlMemberDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.size, operation);
        EndianSwap(value.offset, operation);
        EndianSwap(value.type, operation);
        EndianSwap(value.externalIndex, operation);
        EndianSwap(value.min, operation);
        EndianSwap(value.max, operation);
        EndianSwap(value.serverDelta, operation);
        EndianSwap(value.clientDelta, operation);
        EndianSwap(value.arraySize, operation);
        EndianSwap(value.enumIndex, operation);
        EndianSwap(value.permission, operation);
    }

    static inline void EndianSwap(ddlStructDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.size, operation);
        EndianSwap(value.memberCount, operation);
        EndianSwap(value.members, operation);
    }

    static inline void EndianSwap(ddlEnumDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.memberCount, operation);
        EndianSwap(value.members, operation);
    }

    static inline void EndianSwap(ddlDef_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.version, operation);
        EndianSwap(value.size, operation);
        EndianSwap(value.structList, operation);
        EndianSwap(value.structCount, operation);
        EndianSwap(value.enumList, operation);
        EndianSwap(value.enumCount, operation);
        EndianSwap(value.next, operation);
    }

    static inline void EndianSwap(ddlRoot_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.ddlDef, operation);
    }

    static inline void EndianSwap(GlassDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.maxHealth, operation);
        EndianSwap(value.thickness, operation);
        EndianSwap(value.minShardSize, operation);
        EndianSwap(value.maxShardSize, operation);
        EndianSwap(value.shardLifeProbablility, operation);
        EndianSwap(value.maxShards, operation);
        EndianSwap(value.pristineMaterial, operation);
        EndianSwap(value.crackedMaterial, operation);
        EndianSwap(value.shardMaterial, operation);
        EndianSwap(value.crackSound, operation);
        EndianSwap(value.shatterShound, operation);
        EndianSwap(value.autoShatterShound, operation);
        EndianSwap(value.crackEffect, operation);
        EndianSwap(value.shatterEffect, operation);
    }

    static inline void EndianSwap(Glass& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.glassDef, operation);
        EndianSwap(value.index, operation);
        EndianSwap(value.brushModel, operation);
        EndianSwap(value.origin, operation);
        EndianSwap(value.angles, operation);
        EndianSwap(value.absmin, operation);
        EndianSwap(value.absmax, operation);
        EndianSwap(value.outline, operation);
        for (auto& axis : value.outlineAxis)
            EndianSwap(axis, operation);
        EndianSwap(value.outlineOrigin, operation);
        EndianSwap(value.uvScale, operation);
        EndianSwap(value.thickness, operation);
    }

    static inline void EndianSwap(Glasses& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.numGlasses, operation);
        EndianSwap(value.glasses, operation);
        EndianSwap(value.workMemory, operation);
        EndianSwap(value.workMemorySize, operation);
        EndianSwap(value.smallAllocatorBlocks, operation);
        EndianSwap(value.maxGroups, operation);
        EndianSwap(value.maxShards, operation);
        EndianSwap(value.maxPhysics, operation);
        EndianSwap(value.shardMemorySize, operation);
        EndianSwap(value.maxFreeCmd, operation);
        EndianSwap(value.numSlots, operation);
        EndianSwap(value.numVerts, operation);
        EndianSwap(value.numIndices, operation);
    }

    static inline void EndianSwap(MaterialVertexDeclaration& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(GfxVertexShaderLoadDef& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(MaterialVertexShaderProgram& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(MaterialVertexShader& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.prog.loadDef.cachedPart, operation);
        EndianSwap(value.prog.loadDef.physicalPart, operation);
        EndianSwap(value.prog.loadDef.cachedPartSize, operation);
        EndianSwap(value.prog.loadDef.physicalPartSize, operation);
    }

    static inline void EndianSwap(GfxPixelShaderLoadDef& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(MaterialPixelShaderProgram& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(MaterialPixelShader& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.prog.loadDef.cachedPart, operation);
        EndianSwap(value.prog.loadDef.physicalPart, operation);
        EndianSwap(value.prog.loadDef.cachedPartSize, operation);
        EndianSwap(value.prog.loadDef.physicalPartSize, operation);
    }

    static inline void EndianSwap(MaterialArgumentDef& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(MaterialShaderArgument& value, [[maybe_unused]] const EndianOperation operation)
    {
        const auto type = EndianSwapDiscriminator(value.type, operation);

        EndianSwap(value.dest, operation);

        switch (type)
        {
        case T5Xenon::MTL_ARG_LITERAL_VERTEX_CONST:
        case T5Xenon::MTL_ARG_LITERAL_PIXEL_CONST:
            EndianSwap(value.u.literalConst, operation);
            break;

        case T5Xenon::MTL_ARG_CODE_VERTEX_CONST:
        case T5Xenon::MTL_ARG_CODE_PIXEL_CONST:
            EndianSwap(value.u.codeConst.index, operation);
            break;

        case T5Xenon::MTL_ARG_CODE_PIXEL_SAMPLER:
            EndianSwap(value.u.codeSampler, operation);
            break;

        case T5Xenon::MTL_ARG_MATERIAL_VERTEX_CONST:
        case T5Xenon::MTL_ARG_MATERIAL_PIXEL_SAMPLER:
        case T5Xenon::MTL_ARG_MATERIAL_PIXEL_CONST:
            EndianSwap(value.u.nameHash, operation);
            break;

        default:
            break;
        }
    }

    static inline void EndianSwap(MaterialPass& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.vertexDecl, operation);
        EndianSwap(value.vertexShaderArray, operation);
        EndianSwap(value.vertexShader, operation);
        EndianSwap(value.pixelShader, operation);
        EndianSwap(value.args, operation);
    }

    static inline void EndianSwap(MaterialTechnique& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.passCount, operation);
    }

    static inline void EndianSwap(MaterialTechniqueSet& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.techniques, operation);
    }

    static inline void EndianSwap(GfxImage& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cardMemory.platform, operation);
        EndianSwap(value.width, operation);
        EndianSwap(value.height, operation);
        EndianSwap(value.depth, operation);
        EndianSwap(value.baseSize, operation);
        EndianSwap(value.pixels, operation);
        EndianSwap(value.format, operation);
        EndianSwap(value.unknown80, operation);
        for (auto& stream : value.streams)
        {
            EndianSwap(stream.pixelSize, operation);
            EndianSwap(stream.width, operation);
            EndianSwap(stream.height, operation);
            EndianSwap(stream.packIndex, operation);
        }
        EndianSwap(value.name, operation);
        EndianSwap(value.hash, operation);
    }

    static inline void EndianSwap(GfxLightImage& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.image, operation);
    }

    static inline void EndianSwap(GfxLightDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.attenuation, operation);
        EndianSwap(value.lmapLookupStart, operation);
    }

    static inline void EndianSwap(WaterWritable& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.floatTime, operation);
    }

    static inline void EndianSwap(water_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.writable, operation);
        EndianSwap(value.H0X, operation);
        EndianSwap(value.H0Y, operation);
        EndianSwap(value.wTerm, operation);
        EndianSwap(value.M, operation);
        EndianSwap(value.N, operation);
        EndianSwap(value.Lx, operation);
        EndianSwap(value.Lz, operation);
        EndianSwap(value.gravity, operation);
        EndianSwap(value.windvel, operation);
        EndianSwap(value.winddir, operation);
        EndianSwap(value.amplitude, operation);
        EndianSwap(value.codeConstant, operation);
        EndianSwap(value.image, operation);
    }

    static inline void EndianSwap(MaterialTextureDefInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.image, operation);
    }

    static inline void EndianSwap(MaterialTextureDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.nameHash, operation);
        EndianSwap(value.u, operation);
    }

    static inline void EndianSwap(GfxStateBits& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.loadBits, operation);
    }

    static inline void EndianSwap(MaterialConstantDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.nameHash, operation);
        EndianSwap(value.literal, operation);
    }

    static inline void EndianSwap(MaterialInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.gameFlags, operation);
        EndianSwap(value.drawSurf, operation);
        EndianSwap(value.surfaceTypeBits, operation);
        EndianSwap(value.layeredSurfaceTypes, operation);
    }

    static inline void EndianSwap(Material& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.info, operation);
        EndianSwap(value.techniqueSet, operation);
        EndianSwap(value.textureTable, operation);
        EndianSwap(value.stateBitsTable, operation);
        EndianSwap(value.constantTable, operation);
    }

    static inline void EndianSwap(vec2_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.v, operation);
    }

    static inline void EndianSwap(flameTable& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.flameVar_streamChunkGravityStart, operation);
        EndianSwap(value.flameVar_streamChunkGravityEnd, operation);
        EndianSwap(value.flameVar_streamChunkMaxSize, operation);
        EndianSwap(value.flameVar_streamChunkStartSize, operation);
        EndianSwap(value.flameVar_streamChunkEndSize, operation);
        EndianSwap(value.flameVar_streamChunkStartSizeRand, operation);
        EndianSwap(value.flameVar_streamChunkEndSizeRand, operation);
        EndianSwap(value.flameVar_streamChunkDistScalar, operation);
        EndianSwap(value.flameVar_streamChunkDistSwayScale, operation);
        EndianSwap(value.flameVar_streamChunkDistSwayVelMax, operation);
        EndianSwap(value.flameVar_streamChunkSpeed, operation);
        EndianSwap(value.flameVar_streamChunkDecel, operation);
        EndianSwap(value.flameVar_streamChunkVelocityAddScale, operation);
        EndianSwap(value.flameVar_streamChunkDuration, operation);
        EndianSwap(value.flameVar_streamChunkDurationScaleMaxVel, operation);
        EndianSwap(value.flameVar_streamChunkDurationVelScalar, operation);
        EndianSwap(value.flameVar_streamChunkSizeSpeedScale, operation);
        EndianSwap(value.flameVar_streamChunkSizeAgeScale, operation);
        EndianSwap(value.flameVar_streamChunkSpawnFireIntervalStart, operation);
        EndianSwap(value.flameVar_streamChunkSpawnFireIntervalEnd, operation);
        EndianSwap(value.flameVar_streamChunkSpawnFireMinLifeFrac, operation);
        EndianSwap(value.flameVar_streamChunkSpawnFireMaxLifeFrac, operation);
        EndianSwap(value.flameVar_streamChunkFireMinLifeFrac, operation);
        EndianSwap(value.flameVar_streamChunkFireMinLifeFracStart, operation);
        EndianSwap(value.flameVar_streamChunkFireMinLifeFracEnd, operation);
        EndianSwap(value.flameVar_streamChunkDripsMinLifeFrac, operation);
        EndianSwap(value.flameVar_streamChunkDripsMinLifeFracStart, operation);
        EndianSwap(value.flameVar_streamChunkDripsMinLifeFracEnd, operation);
        EndianSwap(value.flameVar_streamChunkRotationRange, operation);
        EndianSwap(value.flameVar_streamSizeRandSinWave, operation);
        EndianSwap(value.flameVar_streamSizeRandCosWave, operation);
        EndianSwap(value.flameVar_streamDripsChunkInterval, operation);
        EndianSwap(value.flameVar_streamDripsChunkMinFrac, operation);
        EndianSwap(value.flameVar_streamDripsChunkRandFrac, operation);
        EndianSwap(value.flameVar_streamSmokeChunkInterval, operation);
        EndianSwap(value.flameVar_streamSmokeChunkMinFrac, operation);
        EndianSwap(value.flameVar_streamSmokeChunkRandFrac, operation);
        EndianSwap(value.flameVar_streamChunkCullDistSizeFrac, operation);
        EndianSwap(value.flameVar_streamChunkCullMinLife, operation);
        EndianSwap(value.flameVar_streamChunkCullMaxLife, operation);
        EndianSwap(value.flameVar_streamFuelSizeStart, operation);
        EndianSwap(value.flameVar_streamFuelSizeEnd, operation);
        EndianSwap(value.flameVar_streamFuelLength, operation);
        EndianSwap(value.flameVar_streamFuelNumSegments, operation);
        EndianSwap(value.flameVar_streamFuelAnimLoopTime, operation);
        EndianSwap(value.flameVar_streamFlameSizeStart, operation);
        EndianSwap(value.flameVar_streamFlameSizeEnd, operation);
        EndianSwap(value.flameVar_streamFlameLength, operation);
        EndianSwap(value.flameVar_streamFlameNumSegments, operation);
        EndianSwap(value.flameVar_streamFlameAnimLoopTime, operation);
        EndianSwap(value.flameVar_streamPrimaryLightRadius, operation);
        EndianSwap(value.flameVar_streamPrimaryLightRadiusFlutter, operation);
        EndianSwap(value.flameVar_streamPrimaryLightR, operation);
        EndianSwap(value.flameVar_streamPrimaryLightG, operation);
        EndianSwap(value.flameVar_streamPrimaryLightB, operation);
        EndianSwap(value.flameVar_streamPrimaryLightFlutterR, operation);
        EndianSwap(value.flameVar_streamPrimaryLightFlutterG, operation);
        EndianSwap(value.flameVar_streamPrimaryLightFlutterB, operation);
        EndianSwap(value.flameVar_fireLife, operation);
        EndianSwap(value.flameVar_fireLifeRand, operation);
        EndianSwap(value.flameVar_fireSpeedScale, operation);
        EndianSwap(value.flameVar_fireSpeedScaleRand, operation);
        EndianSwap(value.flameVar_fireVelocityAddZ, operation);
        EndianSwap(value.flameVar_fireVelocityAddZRand, operation);
        EndianSwap(value.flameVar_fireVelocityAddSideways, operation);
        EndianSwap(value.flameVar_fireGravity, operation);
        EndianSwap(value.flameVar_fireGravityEnd, operation);
        EndianSwap(value.flameVar_fireMaxRotVel, operation);
        EndianSwap(value.flameVar_fireFriction, operation);
        EndianSwap(value.flameVar_fireEndSizeAdd, operation);
        EndianSwap(value.flameVar_fireStartSizeScale, operation);
        EndianSwap(value.flameVar_fireEndSizeScale, operation);
        EndianSwap(value.flameVar_dripsLife, operation);
        EndianSwap(value.flameVar_dripsLifeRand, operation);
        EndianSwap(value.flameVar_dripsSpeedScale, operation);
        EndianSwap(value.flameVar_dripsSpeedScaleRand, operation);
        EndianSwap(value.flameVar_dripsVelocityAddZ, operation);
        EndianSwap(value.flameVar_dripsVelocityAddZRand, operation);
        EndianSwap(value.flameVar_dripsVelocityAddSideways, operation);
        EndianSwap(value.flameVar_dripsGravity, operation);
        EndianSwap(value.flameVar_dripsGravityEnd, operation);
        EndianSwap(value.flameVar_dripsMaxRotVel, operation);
        EndianSwap(value.flameVar_dripsFriction, operation);
        EndianSwap(value.flameVar_dripsEndSizeAdd, operation);
        EndianSwap(value.flameVar_dripsStartSizeScale, operation);
        EndianSwap(value.flameVar_dripsEndSizeScale, operation);
        EndianSwap(value.flameVar_smokeLife, operation);
        EndianSwap(value.flameVar_smokeLifeRand, operation);
        EndianSwap(value.flameVar_smokeSpeedScale, operation);
        EndianSwap(value.flameVar_smokeVelocityAddZ, operation);
        EndianSwap(value.flameVar_smokeGravity, operation);
        EndianSwap(value.flameVar_smokeGravityEnd, operation);
        EndianSwap(value.flameVar_smokeMaxRotation, operation);
        EndianSwap(value.flameVar_smokeMaxRotVel, operation);
        EndianSwap(value.flameVar_smokeFriction, operation);
        EndianSwap(value.flameVar_smokeEndSizeAdd, operation);
        EndianSwap(value.flameVar_smokeStartSizeAdd, operation);
        EndianSwap(value.flameVar_smokeOriginSizeOfsZScale, operation);
        EndianSwap(value.flameVar_smokeOriginOfsZ, operation);
        EndianSwap(value.flameVar_smokeFadein, operation);
        EndianSwap(value.flameVar_smokeFadeout, operation);
        EndianSwap(value.flameVar_smokeMaxAlpha, operation);
        EndianSwap(value.flameVar_smokeBrightness, operation);
        EndianSwap(value.flameVar_smokeOriginOffset, operation);
        EndianSwap(value.flameVar_collisionSpeedScale, operation);
        EndianSwap(value.flameVar_collisionVolumeScale, operation);
        EndianSwap(value.name, operation);
        EndianSwap(value.fire, operation);
        EndianSwap(value.smoke, operation);
        EndianSwap(value.heat, operation);
        EndianSwap(value.drips, operation);
        EndianSwap(value.streamFuel, operation);
        EndianSwap(value.streamFuel2, operation);
        EndianSwap(value.streamFlame, operation);
        EndianSwap(value.streamFlame2, operation);
        EndianSwap(value.flameOffLoopSound, operation);
        EndianSwap(value.flameIgniteSound, operation);
        EndianSwap(value.flameOnLoopSound, operation);
        EndianSwap(value.flameCooldownSound, operation);
    }

    static inline void EndianSwap(WeaponDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.szOverlayName, operation);
        EndianSwap(value.gunXModel, operation);
        EndianSwap(value.handXModel, operation);
        EndianSwap(value.szModeName, operation);
        EndianSwap(value.notetrackSoundMapKeys, operation);
        EndianSwap(value.notetrackSoundMapValues, operation);
        EndianSwap(value.playerAnimType, operation);
        EndianSwap(value.weapType, operation);
        EndianSwap(value.weapClass, operation);
        EndianSwap(value.penetrateType, operation);
        EndianSwap(value.impactType, operation);
        EndianSwap(value.inventoryType, operation);
        EndianSwap(value.fireType, operation);
        EndianSwap(value.clipType, operation);
        EndianSwap(value.itemIndex, operation);
        EndianSwap(value.parentWeaponName, operation);
        EndianSwap(value.iJamFireTime, operation);
        EndianSwap(value.tracerFrequency, operation);
        EndianSwap(value.tracerWidth, operation);
        EndianSwap(value.tracerLength, operation);
        EndianSwap(value.overheatWeapon, operation);
        EndianSwap(value.overheatRate, operation);
        EndianSwap(value.cooldownRate, operation);
        EndianSwap(value.overheatEndVal, operation);
        EndianSwap(value.iTankLifeTime, operation);
        EndianSwap(value.offhandClass, operation);
        EndianSwap(value.offhandSlot, operation);
        EndianSwap(value.stance, operation);
        EndianSwap(value.viewFlashEffect, operation);
        EndianSwap(value.worldFlashEffect, operation);
        EndianSwap(value.pickupSound, operation);
        EndianSwap(value.pickupSoundPlayer, operation);
        EndianSwap(value.ammoPickupSound, operation);
        EndianSwap(value.ammoPickupSoundPlayer, operation);
        EndianSwap(value.projectileSound, operation);
        EndianSwap(value.pullbackSound, operation);
        EndianSwap(value.pullbackSoundPlayer, operation);
        EndianSwap(value.fireSound, operation);
        EndianSwap(value.fireSoundPlayer, operation);
        EndianSwap(value.fireLoopSound, operation);
        EndianSwap(value.fireLoopSoundPlayer, operation);
        EndianSwap(value.fireLoopEndSound, operation);
        EndianSwap(value.fireLoopEndSoundPlayer, operation);
        EndianSwap(value.fireStopSound, operation);
        EndianSwap(value.fireStopSoundPlayer, operation);
        EndianSwap(value.fireLastSound, operation);
        EndianSwap(value.fireLastSoundPlayer, operation);
        EndianSwap(value.emptyFireSound, operation);
        EndianSwap(value.emptyFireSoundPlayer, operation);
        EndianSwap(value.crackSound, operation);
        EndianSwap(value.whizbySound, operation);
        EndianSwap(value.meleeSwipeSound, operation);
        EndianSwap(value.meleeSwipeSoundPlayer, operation);
        EndianSwap(value.meleeHitSound, operation);
        EndianSwap(value.meleeMissSound, operation);
        EndianSwap(value.rechamberSound, operation);
        EndianSwap(value.rechamberSoundPlayer, operation);
        EndianSwap(value.reloadSound, operation);
        EndianSwap(value.reloadSoundPlayer, operation);
        EndianSwap(value.reloadEmptySound, operation);
        EndianSwap(value.reloadEmptySoundPlayer, operation);
        EndianSwap(value.reloadStartSound, operation);
        EndianSwap(value.reloadStartSoundPlayer, operation);
        EndianSwap(value.reloadEndSound, operation);
        EndianSwap(value.reloadEndSoundPlayer, operation);
        EndianSwap(value.rotateLoopSound, operation);
        EndianSwap(value.rotateLoopSoundPlayer, operation);
        EndianSwap(value.deploySound, operation);
        EndianSwap(value.deploySoundPlayer, operation);
        EndianSwap(value.finishDeploySound, operation);
        EndianSwap(value.finishDeploySoundPlayer, operation);
        EndianSwap(value.breakdownSound, operation);
        EndianSwap(value.breakdownSoundPlayer, operation);
        EndianSwap(value.finishBreakdownSound, operation);
        EndianSwap(value.finishBreakdownSoundPlayer, operation);
        EndianSwap(value.detonateSound, operation);
        EndianSwap(value.detonateSoundPlayer, operation);
        EndianSwap(value.nightVisionWearSound, operation);
        EndianSwap(value.nightVisionWearSoundPlayer, operation);
        EndianSwap(value.nightVisionRemoveSound, operation);
        EndianSwap(value.nightVisionRemoveSoundPlayer, operation);
        EndianSwap(value.altSwitchSound, operation);
        EndianSwap(value.altSwitchSoundPlayer, operation);
        EndianSwap(value.raiseSound, operation);
        EndianSwap(value.raiseSoundPlayer, operation);
        EndianSwap(value.firstRaiseSound, operation);
        EndianSwap(value.firstRaiseSoundPlayer, operation);
        EndianSwap(value.putawaySound, operation);
        EndianSwap(value.putawaySoundPlayer, operation);
        EndianSwap(value.overheatSound, operation);
        EndianSwap(value.overheatSoundPlayer, operation);
        EndianSwap(value.adsZoomSound, operation);
        EndianSwap(value.bounceSound, operation);
        EndianSwap(value.standMountedWeapdef, operation);
        EndianSwap(value.crouchMountedWeapdef, operation);
        EndianSwap(value.proneMountedWeapdef, operation);
        EndianSwap(value.standMountedIndex, operation);
        EndianSwap(value.crouchMountedIndex, operation);
        EndianSwap(value.proneMountedIndex, operation);
        EndianSwap(value.viewShellEjectEffect, operation);
        EndianSwap(value.worldShellEjectEffect, operation);
        EndianSwap(value.viewLastShotEjectEffect, operation);
        EndianSwap(value.worldLastShotEjectEffect, operation);
        EndianSwap(value.reticleCenter, operation);
        EndianSwap(value.reticleSide, operation);
        EndianSwap(value.iReticleCenterSize, operation);
        EndianSwap(value.iReticleSideSize, operation);
        EndianSwap(value.iReticleMinOfs, operation);
        EndianSwap(value.activeReticleType, operation);
        EndianSwap(value.vStandMove, operation);
        EndianSwap(value.vStandRot, operation);
        EndianSwap(value.vDuckedOfs, operation);
        EndianSwap(value.vDuckedMove, operation);
        EndianSwap(value.vDuckedSprintOfs, operation);
        EndianSwap(value.vDuckedSprintRot, operation);
        EndianSwap(value.vDuckedSprintBob, operation);
        EndianSwap(value.fDuckedSprintCycleScale, operation);
        EndianSwap(value.vSprintOfs, operation);
        EndianSwap(value.vSprintRot, operation);
        EndianSwap(value.vSprintBob, operation);
        EndianSwap(value.fSprintCycleScale, operation);
        EndianSwap(value.vLowReadyOfs, operation);
        EndianSwap(value.vLowReadyRot, operation);
        EndianSwap(value.vDtpOfs, operation);
        EndianSwap(value.vDtpRot, operation);
        EndianSwap(value.vDtpBob, operation);
        EndianSwap(value.fDtpCycleScale, operation);
        EndianSwap(value.vMantleOfs, operation);
        EndianSwap(value.vMantleRot, operation);
        EndianSwap(value.vSlideOfs, operation);
        EndianSwap(value.vSlideRot, operation);
        EndianSwap(value.vDuckedRot, operation);
        EndianSwap(value.vProneOfs, operation);
        EndianSwap(value.vProneMove, operation);
        EndianSwap(value.vProneRot, operation);
        EndianSwap(value.vStrafeMove, operation);
        EndianSwap(value.vStrafeRot, operation);
        EndianSwap(value.fPosMoveRate, operation);
        EndianSwap(value.fPosProneMoveRate, operation);
        EndianSwap(value.fStandMoveMinSpeed, operation);
        EndianSwap(value.fDuckedMoveMinSpeed, operation);
        EndianSwap(value.fProneMoveMinSpeed, operation);
        EndianSwap(value.fPosRotRate, operation);
        EndianSwap(value.fPosProneRotRate, operation);
        EndianSwap(value.fStandRotMinSpeed, operation);
        EndianSwap(value.fDuckedRotMinSpeed, operation);
        EndianSwap(value.fProneRotMinSpeed, operation);
        EndianSwap(value.worldModel, operation);
        EndianSwap(value.worldClipModel, operation);
        EndianSwap(value.rocketModel, operation);
        EndianSwap(value.mountedModel, operation);
        EndianSwap(value.additionalMeleeModel, operation);
        EndianSwap(value.hudIcon, operation);
        EndianSwap(value.hudIconRatio, operation);
        EndianSwap(value.indicatorIcon, operation);
        EndianSwap(value.indicatorIconRatio, operation);
        EndianSwap(value.ammoCounterIcon, operation);
        EndianSwap(value.ammoCounterIconRatio, operation);
        EndianSwap(value.ammoCounterClip, operation);
        EndianSwap(value.iStartAmmo, operation);
        EndianSwap(value.iHeatIndex, operation);
        EndianSwap(value.iMaxAmmo, operation);
        EndianSwap(value.shotCount, operation);
        EndianSwap(value.szSharedAmmoCapName, operation);
        EndianSwap(value.iSharedAmmoCapIndex, operation);
        EndianSwap(value.iSharedAmmoCap, operation);
        EndianSwap(value.damage, operation);
        EndianSwap(value.damageDuration, operation);
        EndianSwap(value.damageInterval, operation);
        EndianSwap(value.playerDamage, operation);
        EndianSwap(value.iMeleeDamage, operation);
        EndianSwap(value.iDamageType, operation);
        EndianSwap(value.explosionTag, operation);
        EndianSwap(value.iFireDelay, operation);
        EndianSwap(value.iMeleeDelay, operation);
        EndianSwap(value.meleeChargeDelay, operation);
        EndianSwap(value.iDetonateDelay, operation);
        EndianSwap(value.iSpinUpTime, operation);
        EndianSwap(value.iSpinDownTime, operation);
        EndianSwap(value.spinRate, operation);
        EndianSwap(value.spinLoopSound, operation);
        EndianSwap(value.spinLoopSoundPlayer, operation);
        EndianSwap(value.startSpinSound, operation);
        EndianSwap(value.startSpinSoundPlayer, operation);
        EndianSwap(value.stopSpinSound, operation);
        EndianSwap(value.stopSpinSoundPlayer, operation);
        EndianSwap(value.iFireTime, operation);
        EndianSwap(value.iLastFireTime, operation);
        EndianSwap(value.iRechamberTime, operation);
        EndianSwap(value.iRechamberBoltTime, operation);
        EndianSwap(value.iHoldFireTime, operation);
        EndianSwap(value.iDetonateTime, operation);
        EndianSwap(value.iMeleeTime, operation);
        EndianSwap(value.meleeChargeTime, operation);
        EndianSwap(value.iReloadTimeRight, operation);
        EndianSwap(value.iReloadTimeLeft, operation);
        EndianSwap(value.reloadShowRocketTime, operation);
        EndianSwap(value.iReloadEmptyTimeLeft, operation);
        EndianSwap(value.iReloadAddTime, operation);
        EndianSwap(value.iReloadEmptyAddTime, operation);
        EndianSwap(value.iReloadQuickAddTime, operation);
        EndianSwap(value.iReloadQuickEmptyAddTime, operation);
        EndianSwap(value.iReloadStartTime, operation);
        EndianSwap(value.iReloadStartAddTime, operation);
        EndianSwap(value.iReloadEndTime, operation);
        EndianSwap(value.iDropTime, operation);
        EndianSwap(value.iRaiseTime, operation);
        EndianSwap(value.iAltDropTime, operation);
        EndianSwap(value.quickDropTime, operation);
        EndianSwap(value.quickRaiseTime, operation);
        EndianSwap(value.iFirstRaiseTime, operation);
        EndianSwap(value.iEmptyRaiseTime, operation);
        EndianSwap(value.iEmptyDropTime, operation);
        EndianSwap(value.sprintInTime, operation);
        EndianSwap(value.sprintLoopTime, operation);
        EndianSwap(value.sprintOutTime, operation);
        EndianSwap(value.lowReadyInTime, operation);
        EndianSwap(value.lowReadyLoopTime, operation);
        EndianSwap(value.lowReadyOutTime, operation);
        EndianSwap(value.contFireInTime, operation);
        EndianSwap(value.contFireLoopTime, operation);
        EndianSwap(value.contFireOutTime, operation);
        EndianSwap(value.dtpInTime, operation);
        EndianSwap(value.dtpLoopTime, operation);
        EndianSwap(value.dtpOutTime, operation);
        EndianSwap(value.slideInTime, operation);
        EndianSwap(value.deployTime, operation);
        EndianSwap(value.breakdownTime, operation);
        EndianSwap(value.nightVisionWearTime, operation);
        EndianSwap(value.nightVisionWearTimeFadeOutEnd, operation);
        EndianSwap(value.nightVisionWearTimePowerUp, operation);
        EndianSwap(value.nightVisionRemoveTime, operation);
        EndianSwap(value.nightVisionRemoveTimePowerDown, operation);
        EndianSwap(value.nightVisionRemoveTimeFadeInStart, operation);
        EndianSwap(value.fuseTime, operation);
        EndianSwap(value.aiFuseTime, operation);
        EndianSwap(value.lockOnRadius, operation);
        EndianSwap(value.lockOnSpeed, operation);
        EndianSwap(value.stackFire, operation);
        EndianSwap(value.stackFireSpread, operation);
        EndianSwap(value.stackFireAccuracyDecay, operation);
        EndianSwap(value.stackSound, operation);
        EndianSwap(value.autoAimRange, operation);
        EndianSwap(value.aimAssistRange, operation);
        EndianSwap(value.aimPadding, operation);
        EndianSwap(value.enemyCrosshairRange, operation);
        EndianSwap(value.moveSpeedScale, operation);
        EndianSwap(value.adsMoveSpeedScale, operation);
        EndianSwap(value.sprintDurationScale, operation);
        EndianSwap(value.overlayReticle, operation);
        EndianSwap(value.overlayInterface, operation);
        EndianSwap(value.overlayWidth, operation);
        EndianSwap(value.overlayHeight, operation);
        EndianSwap(value.fAdsBobFactor, operation);
        EndianSwap(value.fAdsViewBobMult, operation);
        EndianSwap(value.fHipSpreadStandMin, operation);
        EndianSwap(value.fHipSpreadDuckedMin, operation);
        EndianSwap(value.fHipSpreadProneMin, operation);
        EndianSwap(value.hipSpreadStandMax, operation);
        EndianSwap(value.hipSpreadDuckedMax, operation);
        EndianSwap(value.hipSpreadProneMax, operation);
        EndianSwap(value.fHipSpreadDecayRate, operation);
        EndianSwap(value.fHipSpreadFireAdd, operation);
        EndianSwap(value.fHipSpreadTurnAdd, operation);
        EndianSwap(value.fHipSpreadMoveAdd, operation);
        EndianSwap(value.fHipSpreadDuckedDecay, operation);
        EndianSwap(value.fHipSpreadProneDecay, operation);
        EndianSwap(value.fHipReticleSidePos, operation);
        EndianSwap(value.fAdsIdleAmount, operation);
        EndianSwap(value.fHipIdleAmount, operation);
        EndianSwap(value.adsIdleSpeed, operation);
        EndianSwap(value.hipIdleSpeed, operation);
        EndianSwap(value.fIdleCrouchFactor, operation);
        EndianSwap(value.fIdleProneFactor, operation);
        EndianSwap(value.fGunMaxPitch, operation);
        EndianSwap(value.fGunMaxYaw, operation);
        EndianSwap(value.swayMaxAngle, operation);
        EndianSwap(value.swayLerpSpeed, operation);
        EndianSwap(value.swayPitchScale, operation);
        EndianSwap(value.swayYawScale, operation);
        EndianSwap(value.swayHorizScale, operation);
        EndianSwap(value.swayVertScale, operation);
        EndianSwap(value.swayShellShockScale, operation);
        EndianSwap(value.adsSwayMaxAngle, operation);
        EndianSwap(value.adsSwayLerpSpeed, operation);
        EndianSwap(value.adsSwayPitchScale, operation);
        EndianSwap(value.adsSwayYawScale, operation);
        EndianSwap(value.adsViewErrorMin, operation);
        EndianSwap(value.adsViewErrorMax, operation);
        EndianSwap(value.killIcon, operation);
        EndianSwap(value.killIconRatio, operation);
        EndianSwap(value.iReloadAmmoAdd, operation);
        EndianSwap(value.iReloadStartAdd, operation);
        EndianSwap(value.szSpawnedGrenadeWeaponName, operation);
        EndianSwap(value.szDualWieldWeaponName, operation);
        EndianSwap(value.dualWieldWeaponIndex, operation);
        EndianSwap(value.iDropAmmoMin, operation);
        EndianSwap(value.iDropAmmoMax, operation);
        EndianSwap(value.iDropClipAmmoMin, operation);
        EndianSwap(value.iDropClipAmmoMax, operation);
        EndianSwap(value.isRollingGrenade, operation);
        EndianSwap(value.iExplosionRadius, operation);
        EndianSwap(value.iExplosionRadiusMin, operation);
        EndianSwap(value.iIndicatorRadius, operation);
        EndianSwap(value.iExplosionInnerDamage, operation);
        EndianSwap(value.iExplosionOuterDamage, operation);
        EndianSwap(value.damageConeAngle, operation);
        EndianSwap(value.iProjectileSpeed, operation);
        EndianSwap(value.iProjectileSpeedUp, operation);
        EndianSwap(value.iProjectileSpeedRelativeUp, operation);
        EndianSwap(value.iProjectileSpeedForward, operation);
        EndianSwap(value.iProjectileActivateDist, operation);
        EndianSwap(value.projLifetime, operation);
        EndianSwap(value.timeToAccelerate, operation);
        EndianSwap(value.projectileCurvature, operation);
        EndianSwap(value.projectileModel, operation);
        EndianSwap(value.projExplosion, operation);
        EndianSwap(value.projExplosionEffect, operation);
        EndianSwap(value.projExplosionEffect2, operation);
        EndianSwap(value.projExplosionEffect3, operation);
        EndianSwap(value.projExplosionEffect4, operation);
        EndianSwap(value.projExplosionEffect5, operation);
        EndianSwap(value.projDudEffect, operation);
        EndianSwap(value.projExplosionSound, operation);
        EndianSwap(value.projDudSound, operation);
        EndianSwap(value.mortarShellSound, operation);
        EndianSwap(value.tankShellSound, operation);
        EndianSwap(value.stickiness, operation);
        EndianSwap(value.rotateType, operation);
        EndianSwap(value.lowAmmoWarningThreshold, operation);
        EndianSwap(value.meleeChargeRange, operation);
        EndianSwap(value.parallelBounce, operation);
        EndianSwap(value.perpendicularBounce, operation);
        EndianSwap(value.projTrailEffect, operation);
        EndianSwap(value.vProjectileColor, operation);
        EndianSwap(value.guidedMissileType, operation);
        EndianSwap(value.maxSteeringAccel, operation);
        EndianSwap(value.projIgnitionDelay, operation);
        EndianSwap(value.projIgnitionEffect, operation);
        EndianSwap(value.projIgnitionSound, operation);
        EndianSwap(value.fAdsAimPitch, operation);
        EndianSwap(value.fAdsCrosshairInFrac, operation);
        EndianSwap(value.fAdsCrosshairOutFrac, operation);
        EndianSwap(value.adsGunKickReducedKickBullets, operation);
        EndianSwap(value.adsGunKickReducedKickPercent, operation);
        EndianSwap(value.fAdsGunKickPitchMin, operation);
        EndianSwap(value.fAdsGunKickPitchMax, operation);
        EndianSwap(value.fAdsGunKickYawMin, operation);
        EndianSwap(value.fAdsGunKickYawMax, operation);
        EndianSwap(value.fAdsGunKickAccel, operation);
        EndianSwap(value.fAdsGunKickSpeedMax, operation);
        EndianSwap(value.fAdsGunKickSpeedDecay, operation);
        EndianSwap(value.fAdsGunKickStaticDecay, operation);
        EndianSwap(value.fAdsViewKickPitchMin, operation);
        EndianSwap(value.fAdsViewKickPitchMax, operation);
        EndianSwap(value.fAdsViewKickYawMin, operation);
        EndianSwap(value.fAdsViewKickYawMax, operation);
        EndianSwap(value.fAdsViewScatterMin, operation);
        EndianSwap(value.fAdsViewScatterMax, operation);
        EndianSwap(value.fAdsSpread, operation);
        EndianSwap(value.hipGunKickReducedKickBullets, operation);
        EndianSwap(value.hipGunKickReducedKickPercent, operation);
        EndianSwap(value.fHipGunKickPitchMin, operation);
        EndianSwap(value.fHipGunKickPitchMax, operation);
        EndianSwap(value.fHipGunKickYawMin, operation);
        EndianSwap(value.fHipGunKickYawMax, operation);
        EndianSwap(value.fHipGunKickAccel, operation);
        EndianSwap(value.fHipGunKickSpeedMax, operation);
        EndianSwap(value.fHipGunKickSpeedDecay, operation);
        EndianSwap(value.fHipGunKickStaticDecay, operation);
        EndianSwap(value.fHipViewKickPitchMin, operation);
        EndianSwap(value.fHipViewKickPitchMax, operation);
        EndianSwap(value.fHipViewKickYawMin, operation);
        EndianSwap(value.fHipViewKickYawMax, operation);
        EndianSwap(value.fHipViewScatterMin, operation);
        EndianSwap(value.fHipViewScatterMax, operation);
        EndianSwap(value.fightDist, operation);
        EndianSwap(value.maxDist, operation);
        EndianSwap(value.aiVsAiAccuracyGraphName, operation);
        EndianSwap(value.aiVsPlayerAccuracyGraphName, operation);
        EndianSwap(value.aiVsAiAccuracyGraphKnots, operation);
        EndianSwap(value.aiVsPlayerAccuracyGraphKnots, operation);
        EndianSwap(value.originalAiVsAiAccuracyGraphKnots, operation);
        EndianSwap(value.originalAiVsPlayerAccuracyGraphKnots, operation);
        EndianSwap(value.aiVsAiAccuracyGraphKnotCount, operation);
        EndianSwap(value.aiVsPlayerAccuracyGraphKnotCount, operation);
        EndianSwap(value.originalAiVsAiAccuracyGraphKnotCount, operation);
        EndianSwap(value.originalAiVsPlayerAccuracyGraphKnotCount, operation);
        EndianSwap(value.iPositionReloadTransTime, operation);
        EndianSwap(value.leftArc, operation);
        EndianSwap(value.rightArc, operation);
        EndianSwap(value.topArc, operation);
        EndianSwap(value.bottomArc, operation);
        EndianSwap(value.accuracy, operation);
        EndianSwap(value.aiSpread, operation);
        EndianSwap(value.playerSpread, operation);
        EndianSwap(value.minTurnSpeed, operation);
        EndianSwap(value.maxTurnSpeed, operation);
        EndianSwap(value.pitchConvergenceTime, operation);
        EndianSwap(value.yawConvergenceTime, operation);
        EndianSwap(value.suppressTime, operation);
        EndianSwap(value.maxRange, operation);
        EndianSwap(value.fAnimHorRotateInc, operation);
        EndianSwap(value.fPlayerPositionDist, operation);
        EndianSwap(value.szUseHintString, operation);
        EndianSwap(value.dropHintString, operation);
        EndianSwap(value.iUseHintStringIndex, operation);
        EndianSwap(value.dropHintStringIndex, operation);
        EndianSwap(value.horizViewJitter, operation);
        EndianSwap(value.vertViewJitter, operation);
        EndianSwap(value.szScript, operation);
        EndianSwap(value.minDamage, operation);
        EndianSwap(value.minPlayerDamage, operation);
        EndianSwap(value.fMaxDamageRange, operation);
        EndianSwap(value.fMinDamageRange, operation);
        EndianSwap(value.destabilizationRateTime, operation);
        EndianSwap(value.destabilizationCurvatureMax, operation);
        EndianSwap(value.destabilizeDistance, operation);
        EndianSwap(value.locationDamageMultipliers, operation);
        EndianSwap(value.fireRumble, operation);
        EndianSwap(value.meleeImpactRumble, operation);
        EndianSwap(value.reloadRumble, operation);
        EndianSwap(value.adsDofStart, operation);
        EndianSwap(value.adsDofEnd, operation);
        EndianSwap(value.hipDofStart, operation);
        EndianSwap(value.hipDofEnd, operation);
        EndianSwap(value.scanSpeed, operation);
        EndianSwap(value.scanAccel, operation);
        EndianSwap(value.scanPauseTime, operation);
        EndianSwap(value.flameTableFirstPerson, operation);
        EndianSwap(value.flameTableThirdPerson, operation);
        EndianSwap(value.flameTableFirstPersonPtr, operation);
        EndianSwap(value.flameTableThirdPersonPtr, operation);
        EndianSwap(value.tagFx_preparationEffect, operation);
        EndianSwap(value.tagFlash_preparationEffect, operation);
        EndianSwap(value.maxGibDistance, operation);
    }

    static inline void EndianSwap(WeaponVariantDef& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.szInternalName, operation);
        EndianSwap(value.iVariantCount, operation);
        EndianSwap(value.weapDef, operation);
        EndianSwap(value.szDisplayName, operation);
        EndianSwap(value.szXAnims, operation);
        EndianSwap(value.szAltWeaponName, operation);
        EndianSwap(value.hideTags, operation);
        EndianSwap(value.altWeaponIndex, operation);
        EndianSwap(value.iClipSize, operation);
        EndianSwap(value.iReloadTime, operation);
        EndianSwap(value.iReloadEmptyTime, operation);
        EndianSwap(value.iReloadQuickTime, operation);
        EndianSwap(value.iReloadQuickEmptyTime, operation);
        EndianSwap(value.iAdsTransInTime, operation);
        EndianSwap(value.iAdsTransOutTime, operation);
        EndianSwap(value.iAltRaiseTime, operation);
        EndianSwap(value.szAmmoName, operation);
        EndianSwap(value.iAmmoIndex, operation);
        EndianSwap(value.szClipName, operation);
        EndianSwap(value.iClipIndex, operation);
        EndianSwap(value.fAimAssistRangeAds, operation);
        EndianSwap(value.fAdsSwayHorizScale, operation);
        EndianSwap(value.fAdsSwayVertScale, operation);
        EndianSwap(value.fAdsViewKickCenterSpeed, operation);
        EndianSwap(value.fHipViewKickCenterSpeed, operation);
        EndianSwap(value.fAdsZoomFov1, operation);
        EndianSwap(value.fAdsZoomFov2, operation);
        EndianSwap(value.fAdsZoomFov3, operation);
        EndianSwap(value.fAdsZoomInFrac, operation);
        EndianSwap(value.fAdsZoomOutFrac, operation);
        EndianSwap(value.fOverlayAlphaScale, operation);
        EndianSwap(value.fOOPosAnimLength, operation);
        EndianSwap(value.overlayMaterial, operation);
        EndianSwap(value.overlayMaterialLowRes, operation);
        EndianSwap(value.dpadIcon, operation);
        EndianSwap(value.dpadIconRatio, operation);
        EndianSwap(value.ikLeftHandOffset, operation);
        EndianSwap(value.ikLeftHandRotation, operation);
        EndianSwap(value.ikLeftHandProneOffset, operation);
        EndianSwap(value.ikLeftHandProneRotation, operation);
        EndianSwap(value.ikLeftHandUiViewerOffset, operation);
        EndianSwap(value.ikLeftHandUiViewerRotation, operation);
    }

    static inline void EndianSwap(RawFile& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.len, operation);
        EndianSwap(value.buffer, operation);
    }

    static inline void EndianSwap(LocalizeEntry& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.value, operation);
        EndianSwap(value.name, operation);
    }

    static inline void EndianSwap(EmblemLayer& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cost, operation);
        EndianSwap(value.unlockLevel, operation);
        EndianSwap(value.unlockPLevel, operation);
    }

    static inline void EndianSwap(EmblemCategory& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.description, operation);
    }

    static inline void EndianSwap(EmblemIcon& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.image, operation);
        EndianSwap(value.description, operation);
        EndianSwap(value.outlineSize, operation);
        EndianSwap(value.defaultColor, operation);
        EndianSwap(value.cost, operation);
        EndianSwap(value.unlockLevel, operation);
        EndianSwap(value.unlockPLevel, operation);
        EndianSwap(value.unclassifyAt, operation);
        EndianSwap(value.sortKey, operation);
        EndianSwap(value.category, operation);
    }

    static inline void EndianSwap(EmblemBackground& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.material, operation);
        EndianSwap(value.description, operation);
        EndianSwap(value.cost, operation);
        EndianSwap(value.unlockLevel, operation);
        EndianSwap(value.unlockPLevel, operation);
        EndianSwap(value.unclassifyAt, operation);
    }

    static inline void EndianSwap(EmblemSet& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.colorCount, operation);
        EndianSwap(value.layerCount, operation);
        EndianSwap(value.layers, operation);
        EndianSwap(value.categoryCount, operation);
        EndianSwap(value.categories, operation);
        EndianSwap(value.iconCount, operation);
        EndianSwap(value.icons, operation);
        EndianSwap(value.backgroundCount, operation);
        EndianSwap(value.backgrounds, operation);
        EndianSwap(value.backgroundLookupCount, operation);
        EndianSwap(value.backgroundLookup, operation);
    }

    static inline void EndianSwap(GfxTexture& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(GfxColor& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.packed, operation);
    }

    static inline void EndianSwap(PackedUnitVec& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.packed, operation);
    }

    static inline void EndianSwap(GfxDrawSurf& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.packed, operation);
    }

    static inline void EndianSwap(GfxStreamingAabbTree& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.firstItem, operation);
        EndianSwap(value.itemCount, operation);
        EndianSwap(value.firstChild, operation);
        EndianSwap(value.childCount, operation);
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
    }

    static inline void EndianSwap(GfxWorldStreamInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.aabbTreeCount, operation);
        EndianSwap(value.aabbTrees, operation);
        EndianSwap(value.leafRefCount, operation);
        EndianSwap(value.leafRefs, operation);
    }

    static inline void EndianSwap(GfxWorldXModelStreamInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.aabbTreeCount, operation);
        EndianSwap(value.aabbTrees, operation);
        EndianSwap(value.smodelIndexCount, operation);
        EndianSwap(value.smodelIndices, operation);
        EndianSwap(value.streamBufferSize, operation);
    }

    static inline void EndianSwap(GfxWorldSunColor& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.control, operation);
        EndianSwap(value.angles, operation);
        EndianSwap(value.ambientColor, operation);
        EndianSwap(value.sunDiffuseColor, operation);
        EndianSwap(value.sunSpecularColor, operation);
        EndianSwap(value.skyColor, operation);
        EndianSwap(value.groundColor, operation);
        EndianSwap(value.exposure, operation);
        EndianSwap(value.sunShadowSampleSizeNear, operation);
        EndianSwap(value.skyboxHDRScale, operation);
    }

    static inline void EndianSwap(SunLightParseParams& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.treeScatterIntensity, operation);
        EndianSwap(value.treeScatterAmount, operation);
        EndianSwap(value.sunSettings[0], operation);
    }

    static inline void EndianSwap(float44& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.m, operation);
    }

    static inline void EndianSwap(GfxLight& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cullDist, operation);
        EndianSwap(value.color, operation);
        EndianSwap(value.dir, operation);
        EndianSwap(value.origin, operation);
        EndianSwap(value.radius, operation);
        EndianSwap(value.cosHalfFovOuter, operation);
        EndianSwap(value.cosHalfFovInner, operation);
        EndianSwap(value.exponent, operation);
        EndianSwap(value.spotShadowIndex, operation);
        EndianSwap(value.angles, operation);
        EndianSwap(value.spotShadowHiDistance, operation);
        EndianSwap(value.diffuseColor, operation);
        EndianSwap(value.specularColor, operation);
        EndianSwap(value.shadowColor, operation);
        EndianSwap(value.falloff, operation);
        EndianSwap(value.attenuation, operation);
        EndianSwap(value.aAbB, operation);
        EndianSwap(value.cookieControl0, operation);
        EndianSwap(value.cookieControl1, operation);
        EndianSwap(value.cookieControl2, operation);
        EndianSwap(value.viewMatrix, operation);
        EndianSwap(value.projMatrix, operation);
        EndianSwap(value.def, operation);
    }

    static inline void EndianSwap(GfxLightCorona& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.origin, operation);
        EndianSwap(value.radius, operation);
        EndianSwap(value.color, operation);
        EndianSwap(value.intensity, operation);
    }

    static inline void EndianSwap(GfxShadowMapVolume& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.control, operation);
        EndianSwap(value.padding1, operation);
        EndianSwap(value.padding2, operation);
        EndianSwap(value.padding3, operation);
    }

    static inline void EndianSwap(GfxVolumePlane& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.plane, operation);
    }

    static inline void EndianSwap(GfxExposureVolume& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.control, operation);
        EndianSwap(value.exposure, operation);
        EndianSwap(value.luminanceIncreaseScale, operation);
        EndianSwap(value.luminanceDecreaseScale, operation);
        EndianSwap(value.featherRange, operation);
        EndianSwap(value.featherAdjust, operation);
    }

    static inline void EndianSwap(GfxSkyDynamicIntensity& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.angle0, operation);
        EndianSwap(value.angle1, operation);
        EndianSwap(value.factor0, operation);
        EndianSwap(value.factor1, operation);
    }

    static inline void EndianSwap(GfxWorldDpvsPlanes& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cellCount, operation);
        EndianSwap(value.planes, operation);
        EndianSwap(value.nodes, operation);
        EndianSwap(value.sceneEntCellBits, operation);
    }

    static inline void EndianSwap(GfxPortalWritable& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.hullPoints, operation);
        EndianSwap(value.queuedParent, operation);
    }

    static inline void EndianSwap(DpvsPlane& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.coeffs, operation);
    }

    static inline void EndianSwap(GfxPortal& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.writable, operation);
        EndianSwap(value.plane, operation);
        EndianSwap(value.cell, operation);
        EndianSwap(value.vertices, operation);
        EndianSwap(value.hullAxis, operation);
    }

    static inline void EndianSwap(GfxAabbTree& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.childCount, operation);
        EndianSwap(value.surfaceCount, operation);
        EndianSwap(value.startSurfIndex, operation);
        EndianSwap(value.smodelIndexCount, operation);
        EndianSwap(value.smodelIndexes, operation);
        EndianSwap(value.childrenOffset, operation);
    }

    static inline void EndianSwap(GfxCell& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.aabbTreeCount, operation);
        EndianSwap(value.aabbTree, operation);
        EndianSwap(value.portalCount, operation);
        EndianSwap(value.portals, operation);
        EndianSwap(value.cullGroupCount, operation);
        EndianSwap(value.cullGroups, operation);
        EndianSwap(value.reflectionProbes, operation);
    }

    static inline void EndianSwap(GfxReflectionProbeVolumeData& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.volumePlanes, operation);
    }

    static inline void EndianSwap(GfxReflectionProbe& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.origin, operation);
        EndianSwap(value.reflectionImage, operation);
        EndianSwap(value.probeVolumes, operation);
        EndianSwap(value.probeVolumeCount, operation);
    }

    static inline void EndianSwap(GfxLightmapArray& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.primary, operation);
        EndianSwap(value.secondary, operation);
        EndianSwap(value.secondaryB, operation);
    }

    static inline void EndianSwap(GfxWorldVertex& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.xyz, operation);
        EndianSwap(value.binormalSign, operation);
        EndianSwap(value.color, operation);
        EndianSwap(value.texCoord, operation);
        EndianSwap(value.lmapCoord, operation);
        EndianSwap(value.normal, operation);
        EndianSwap(value.tangent, operation);
    }

    static inline void EndianSwap(GfxWorldVertexData& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.vertices, operation);
    }

    static inline void EndianSwap(GfxWorldVertexLayerData& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.data, operation);
    }

    static inline void EndianSwap(GfxWorldDraw& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.reflectionProbeCount, operation);
        EndianSwap(value.reflectionProbes, operation);
        EndianSwap(value.reflectionProbeTextures, operation);
        EndianSwap(value.lightmapCount, operation);
        EndianSwap(value.lightmaps, operation);
        EndianSwap(value.lightmapPrimaryTextures, operation);
        EndianSwap(value.lightmapSecondaryTextures, operation);
        EndianSwap(value.lightmapSecondaryTexturesB, operation);
        EndianSwap(value.terrainScorchImages, operation);
        EndianSwap(value.vertexCount, operation);
        EndianSwap(value.vd, operation);
        EndianSwap(value.vertexLayerDataSize, operation);
        EndianSwap(value.vld, operation);
        EndianSwap(value.vertexStream2DataSize, operation);
        EndianSwap(value.indexCount, operation);
        EndianSwap(value.indices, operation);
    }

    static inline void EndianSwap(GfxLightGridEntry& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.colorsIndex, operation);
    }

    static inline void EndianSwap(GfxCompressedLightGridColors& value, [[maybe_unused]] const EndianOperation operation) {}

    static inline void EndianSwap(GfxLightGrid& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.sunPrimaryLightIndex, operation);
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.rowAxis, operation);
        EndianSwap(value.colAxis, operation);
        EndianSwap(value.rowDataStart, operation);
        EndianSwap(value.rawRowDataSize, operation);
        EndianSwap(value.rawRowData, operation);
        EndianSwap(value.entryCount, operation);
        EndianSwap(value.entries, operation);
        EndianSwap(value.colorCount, operation);
        EndianSwap(value.colors, operation);
    }

    static inline void EndianSwap(GfxBrushModelWritable& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.mip1radiusSq, operation);
    }

    static inline void EndianSwap(GfxBrushModel& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.writable, operation);
        EndianSwap(value.bounds, operation);
        EndianSwap(value.surfaceCount, operation);
        EndianSwap(value.startSurfIndex, operation);
    }

    static inline void EndianSwap(MaterialMemory& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.material, operation);
        EndianSwap(value.memory, operation);
    }

    static inline void EndianSwap(sunflare_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.spriteMaterial, operation);
        EndianSwap(value.flareMaterial, operation);
        EndianSwap(value.spriteSize, operation);
        EndianSwap(value.flareMinSize, operation);
        EndianSwap(value.flareMinDot, operation);
        EndianSwap(value.flareMaxSize, operation);
        EndianSwap(value.flareMaxDot, operation);
        EndianSwap(value.flareMaxAlpha, operation);
        EndianSwap(value.flareFadeInTime, operation);
        EndianSwap(value.flareFadeOutTime, operation);
        EndianSwap(value.blindMinDot, operation);
        EndianSwap(value.blindMaxDot, operation);
        EndianSwap(value.blindMaxDarken, operation);
        EndianSwap(value.blindFadeInTime, operation);
        EndianSwap(value.blindFadeOutTime, operation);
        EndianSwap(value.glareMinDot, operation);
        EndianSwap(value.glareMaxDot, operation);
        EndianSwap(value.glareMaxLighten, operation);
        EndianSwap(value.glareFadeInTime, operation);
        EndianSwap(value.glareFadeOutTime, operation);
        EndianSwap(value.sunFxPosition, operation);
    }

    static inline void EndianSwap(XModelDrawInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.lod, operation);
        EndianSwap(value.surfId, operation);
    }

    static inline void EndianSwap(GfxSceneDynModel& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.info, operation);
        EndianSwap(value.dynEntId, operation);
    }

    static inline void EndianSwap(BModelDrawInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.surfId, operation);
    }

    static inline void EndianSwap(GfxSceneDynBrush& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.info, operation);
        EndianSwap(value.dynEntId, operation);
    }

    static inline void EndianSwap(GfxShadowGeometry& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.surfaceCount, operation);
        EndianSwap(value.smodelCount, operation);
        EndianSwap(value.sortedSurfIndex, operation);
        EndianSwap(value.smodelIndex, operation);
    }

    static inline void EndianSwap(GfxLightRegionAxis& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.dir, operation);
        EndianSwap(value.midPoint, operation);
        EndianSwap(value.halfSize, operation);
    }

    static inline void EndianSwap(GfxLightRegionHull& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.kdopMidPoint, operation);
        EndianSwap(value.kdopHalfSize, operation);
        EndianSwap(value.axisCount, operation);
        EndianSwap(value.axis, operation);
    }

    static inline void EndianSwap(GfxLightRegion& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.hullCount, operation);
        EndianSwap(value.hulls, operation);
    }

    static inline void EndianSwap(GfxStaticModelInst& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.lightingOrigin, operation);
        EndianSwap(value.groundLighting, operation);
    }

    static inline void EndianSwap(srfTriangles_t& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.vertexLayerData, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.firstVertex, operation);
        EndianSwap(value.vertexCount, operation);
        EndianSwap(value.triCount, operation);
        EndianSwap(value.baseIndex, operation);
        EndianSwap(value.himipRadiusSq, operation);
        EndianSwap(value.stream2ByteOffset, operation);
    }

    static inline void EndianSwap(GfxSurface& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.tris, operation);
        EndianSwap(value.material, operation);
        EndianSwap(value.bounds, operation);
    }

    static inline void EndianSwap(GfxCullGroup& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.surfaceCount, operation);
        EndianSwap(value.startSurfIndex, operation);
    }

    static inline void EndianSwap(GfxPackedPlacement& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.origin, operation);
        for (auto& axis : value.axis)
            EndianSwap(axis, operation);
        EndianSwap(value.scale, operation);
    }

    static inline void EndianSwap(GfxStaticModelDrawInst& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.cullDist, operation);
        EndianSwap(value.placement, operation);
        EndianSwap(value.model, operation);
        EndianSwap(value.flags, operation);
        EndianSwap(value.lightingHandle, operation);
    }

    static inline void EndianSwap(GfxWorldDpvsStatic& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.smodelCount, operation);
        EndianSwap(value.dynamicSModelCount, operation);
        EndianSwap(value.staticSurfaceCount, operation);
        EndianSwap(value.litSurfsBegin, operation);
        EndianSwap(value.litSurfsEnd, operation);
        EndianSwap(value.decalSurfsBegin, operation);
        EndianSwap(value.decalSurfsEnd, operation);
        EndianSwap(value.emissiveSurfsBegin, operation);
        EndianSwap(value.emissiveSurfsEnd, operation);
        EndianSwap(value.smodelVisDataCount, operation);
        EndianSwap(value.surfaceVisDataCount, operation);
        EndianSwap(value.smodelVisData, operation);
        EndianSwap(value.surfaceVisData, operation);
        EndianSwap(value.smodelVisDataCameraSaved, operation);
        EndianSwap(value.surfaceVisDataCameraSaved, operation);
        EndianSwap(value.lodData, operation);
        EndianSwap(value.sortedSurfIndex, operation);
        EndianSwap(value.smodelInsts, operation);
        EndianSwap(value.surfaces, operation);
        EndianSwap(value.cullGroups, operation);
        EndianSwap(value.smodelDrawInsts, operation);
        EndianSwap(value.surfaceMaterials, operation);
        EndianSwap(value.surfaceCastsSunShadow, operation);
        const auto usageCount = static_cast<std::uint32_t>(value.usageCount);
        value.usageCount = static_cast<int>(endianness::FromBigEndian(usageCount));
    }

    static inline void EndianSwap(GfxWorldDpvsDynamic& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.dynEntClientWordCount, operation);
        EndianSwap(value.dynEntClientCount, operation);
        EndianSwap(value.dynEntCellBits, operation);
        EndianSwap(value.dynEntVisData, operation);
    }

    static inline void EndianSwap(GfxWorldLodChain& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.origin, operation);
        EndianSwap(value.lastDist, operation);
        EndianSwap(value.firstLodInfo, operation);
        EndianSwap(value.lodInfoCount, operation);
    }

    static inline void EndianSwap(GfxWorldLodInfo& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.dist, operation);
        EndianSwap(value.firstSurf, operation);
        EndianSwap(value.surfCount, operation);
    }

    static inline void EndianSwap(GfxWaterBuffer& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.bufferSize, operation);
        EndianSwap(value.buffer, operation);
    }

    static inline void EndianSwap(Occluder& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.flags, operation);
        EndianSwap(value.points, operation);
    }

    static inline void EndianSwap(GfxOutdoorBounds& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.bounds, operation);
    }

    static inline void EndianSwap(GfxHeroLight& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.color, operation);
        EndianSwap(value.dir, operation);
        EndianSwap(value.origin, operation);
        EndianSwap(value.radius, operation);
        EndianSwap(value.cosHalfFovOuter, operation);
        EndianSwap(value.cosHalfFovInner, operation);
        EndianSwap(value.exponent, operation);
    }

    static inline void EndianSwap(GfxHeroLightTree& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
    }

    static inline void EndianSwap(GfxWorld& value, [[maybe_unused]] const EndianOperation operation)
    {
        EndianSwap(value.name, operation);
        EndianSwap(value.baseName, operation);
        EndianSwap(value.planeCount, operation);
        EndianSwap(value.nodeCount, operation);
        EndianSwap(value.surfaceCount, operation);
        EndianSwap(value.streamInfo, operation);
        EndianSwap(value.xmodelStreamInfo, operation);
        EndianSwap(value.skySurfCount, operation);
        EndianSwap(value.skyStartSurfs, operation);
        EndianSwap(value.skyImage, operation);
        EndianSwap(value.skyBoxModel, operation);
        EndianSwap(value.sunParse, operation);
        EndianSwap(value.sunLight, operation);
        EndianSwap(value.sunColorFromBsp, operation);
        EndianSwap(value.sunPrimaryLightIndex, operation);
        EndianSwap(value.primaryLightCount, operation);
        EndianSwap(value.cullGroupCount, operation);
        EndianSwap(value.coronaCount, operation);
        EndianSwap(value.coronas, operation);
        EndianSwap(value.shadowMapVolumeCount, operation);
        EndianSwap(value.shadowMapVolumes, operation);
        EndianSwap(value.shadowMapVolumePlaneCount, operation);
        EndianSwap(value.shadowMapVolumePlanes, operation);
        EndianSwap(value.exposureVolumeCount, operation);
        EndianSwap(value.exposureVolumes, operation);
        EndianSwap(value.exposureVolumePlaneCount, operation);
        EndianSwap(value.exposureVolumePlanes, operation);
        EndianSwap(value.skyDynIntensity, operation);
        EndianSwap(value.dpvsPlanes, operation);
        EndianSwap(value.cellBitsCount, operation);
        EndianSwap(value.cells, operation);
        EndianSwap(value.draw, operation);
        EndianSwap(value.lightGrid, operation);
        EndianSwap(value.modelCount, operation);
        EndianSwap(value.models, operation);
        EndianSwap(value.mins, operation);
        EndianSwap(value.maxs, operation);
        EndianSwap(value.checksum, operation);
        EndianSwap(value.materialMemoryCount, operation);
        EndianSwap(value.materialMemory, operation);
        EndianSwap(value.sun, operation);
        EndianSwap(value.outdoorLookupMatrix, operation);
        EndianSwap(value.outdoorImage, operation);
        EndianSwap(value.cellCasterBits, operation);
        EndianSwap(value.sceneDynModel, operation);
        EndianSwap(value.sceneDynBrush, operation);
        EndianSwap(value.primaryLightEntityShadowVis, operation);
        EndianSwap(value.primaryLightDynEntShadowVis, operation);
        EndianSwap(value.nonSunPrimaryLightForModelDynEnt, operation);
        EndianSwap(value.shadowGeom, operation);
        EndianSwap(value.lightRegion, operation);
        EndianSwap(value.dpvs, operation);
        EndianSwap(value.dpvsDyn, operation);
        EndianSwap(value.worldLodChainCount, operation);
        EndianSwap(value.worldLodChains, operation);
        EndianSwap(value.worldLodInfoCount, operation);
        EndianSwap(value.worldLodInfos, operation);
        EndianSwap(value.worldLodSurfaceCount, operation);
        EndianSwap(value.worldLodSurfaces, operation);
        EndianSwap(value.waterDirection, operation);
        EndianSwap(value.waterBuffers[0], operation);
        EndianSwap(value.waterBuffers[1], operation);
        EndianSwap(value.waterMaterial, operation);
        EndianSwap(value.coronaMaterial, operation);
        EndianSwap(value.ropeMaterial, operation);
        EndianSwap(value.numOccluders, operation);
        EndianSwap(value.occluders, operation);
        EndianSwap(value.numOutdoorBounds, operation);
        EndianSwap(value.outdoorBounds, operation);
        EndianSwap(value.heroLightCount, operation);
        EndianSwap(value.heroLightTreeCount, operation);
        EndianSwap(value.heroLights, operation);
        EndianSwap(value.heroLightTree, operation);
    }

    static inline void EndianSwapPartial(XAnimPartTrans& value, [[maybe_unused]] size_t loadedSize, EndianOperation operation)
    {
        assert(loadedSize == offsetof(XAnimPartTrans, u));
        EndianSwap(value, operation);
    }

    static inline void EndianSwapPartial(XAnimPartTransFrames& value, [[maybe_unused]] size_t loadedSize, EndianOperation operation)
    {
        assert(loadedSize == offsetof(XAnimPartTransFrames, indices));
        EndianSwap(value, operation);
    }

    static inline void EndianSwapPartial(XAnimDeltaPartQuat& value, [[maybe_unused]] size_t loadedSize, EndianOperation operation)
    {
        assert(loadedSize == offsetof(XAnimDeltaPartQuat, u));
        EndianSwap(value, operation);
    }

    static inline void EndianSwapPartial(XAnimDeltaPartQuatDataFrames& value, [[maybe_unused]] size_t loadedSize, EndianOperation operation)
    {
        assert(loadedSize == offsetof(XAnimDeltaPartQuatDataFrames, indices));
        EndianSwap(value, operation);
    }

    static inline void EndianSwapPartial(MaterialTechnique& value, [[maybe_unused]] size_t loadedSize, EndianOperation operation)
    {
        assert(loadedSize == offsetof(MaterialTechnique, passArray));
        EndianSwap(value, operation);
    }
} // namespace T5Xenon

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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
        rope_t* varrope_t;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_ddlRoot_t final : public AssetLoader
    {
    public:
        Loader_ddlRoot_t(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<ddlRoot_t>* Load(ddlRoot_t** pAsset);
        
    private:
        void LoadArray_ddlStructDef_t(bool atStreamStart, size_t count);
        void LoadArray_ddlMemberDef_t(bool atStreamStart, size_t count);
        void LoadArray_ddlEnumDef_t(bool atStreamStart, size_t count);
        void Load_ddlDef_t(bool atStreamStart);
        void Load_ddlStructDef_t(bool atStreamStart);
        void Load_ddlMemberDef_t(bool atStreamStart);
        void Load_ddlEnumDef_t(bool atStreamStart);
        void Load_ddlRoot_t(bool atStreamStart);
        void LoadPtr_ddlRoot_t(bool atStreamStart);
        void LoadAsset_ddlRoot_t(ddlRoot_t** pAsset);
        
        XAssetInfo<ddlRoot_t>* m_asset_info;
        ddlRoot_t* varddlRoot_t;
        ddlRoot_t** varddlRoot_tPtr;
        
        ddlDef_t* varddlDef_t;
        ddlStructDef_t* varddlStructDef_t;
        ddlMemberDef_t* varddlMemberDef_t;
        ddlEnumDef_t* varddlEnumDef_t;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
{
    class Loader_DestructibleDef final : public AssetLoader
    {
    public:
        Loader_DestructibleDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<DestructibleDef>* Load(DestructibleDef** pAsset);
        
    private:
        void LoadPtrArray_XModel(bool atStreamStart, size_t count);
        void LoadArray_DestructiblePiece(bool atStreamStart, size_t count);
        void LoadArray_DestructibleStage(bool atStreamStart, size_t count);
        void Load_DestructiblePiece(bool atStreamStart);
        void Load_DestructibleStage(bool atStreamStart);
        void Load_DestructibleDef(bool atStreamStart);
        void LoadPtr_DestructibleDef(bool atStreamStart);
        void LoadAsset_DestructibleDef(DestructibleDef** pAsset);
        
        XAssetInfo<DestructibleDef>* m_asset_info;
        DestructibleDef* varDestructibleDef;
        DestructibleDef** varDestructibleDefPtr;
        
        DestructiblePiece* varDestructiblePiece;
        DestructibleStage* varDestructibleStage;
        XModel** varXModelPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
{
    class Loader_EmblemSet final : public AssetLoader
    {
    public:
        Loader_EmblemSet(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<EmblemSet>* Load(EmblemSet** pAsset);
        
    private:
        void LoadArray_EmblemCategory(bool atStreamStart, size_t count);
        void LoadArray_EmblemIcon(bool atStreamStart, size_t count);
        void LoadArray_EmblemBackground(bool atStreamStart, size_t count);
        void Load_EmblemCategory(bool atStreamStart);
        void Load_EmblemIcon(bool atStreamStart);
        void Load_EmblemBackground(bool atStreamStart);
        void Load_EmblemSet(bool atStreamStart);
        void LoadPtr_EmblemSet(bool atStreamStart);
        void LoadAsset_EmblemSet(EmblemSet** pAsset);
        
        XAssetInfo<EmblemSet>* m_asset_info;
        EmblemSet* varEmblemSet;
        EmblemSet** varEmblemSetPtr;
        
        EmblemCategory* varEmblemCategory;
        EmblemIcon* varEmblemIcon;
        EmblemBackground* varEmblemBackground;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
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
        void Load_FxElemSpawnSound(bool atStreamStart);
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
        FxElemSpawnSound* varFxElemSpawnSound;
        Material** varMaterialPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_GfxImage final : public AssetLoader
    {
    public:
        Loader_GfxImage(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GfxImage>* Load(GfxImage** pAsset);
        
    private:
        void Load_GfxImage(bool atStreamStart);
        void LoadPtr_GfxImage(bool atStreamStart);
        void LoadAsset_GfxImage(GfxImage** pAsset);
        
        XAssetInfo<GfxImage>* m_asset_info;
        GfxImage* varGfxImage;
        GfxImage** varGfxImagePtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_GfxWorld final : public AssetLoader
    {
    public:
        Loader_GfxWorld(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GfxWorld>* Load(GfxWorld** pAsset);
        
    private:
        void LoadPtrArray_GfxImage(bool atStreamStart, size_t count);
        void LoadArray_GfxCell(bool atStreamStart, size_t count);
        void LoadArray_GfxAabbTree(bool atStreamStart, size_t count);
        void LoadArray_GfxPortal(bool atStreamStart, size_t count);
        void LoadArray_GfxReflectionProbe(bool atStreamStart, size_t count);
        void LoadArray_GfxLightmapArray(bool atStreamStart, size_t count);
        void LoadArray_MaterialMemory(bool atStreamStart, size_t count);
        void LoadArray_GfxShadowGeometry(bool atStreamStart, size_t count);
        void LoadArray_GfxLightRegion(bool atStreamStart, size_t count);
        void LoadArray_GfxLightRegionHull(bool atStreamStart, size_t count);
        void LoadArray_GfxSurface(bool atStreamStart, size_t count);
        void LoadArray_GfxStaticModelDrawInst(bool atStreamStart, size_t count);
        void LoadArray_GfxWaterBuffer(bool atStreamStart, size_t count);
        void Load_GfxWorldStreamInfo(bool atStreamStart);
        void Load_GfxWorldXModelStreamInfo(bool atStreamStart);
        void Load_GfxLight(bool atStreamStart);
        void Load_GfxWorldDpvsPlanes(bool atStreamStart);
        void Load_GfxCell(bool atStreamStart);
        void Load_GfxAabbTree(bool atStreamStart);
        void Load_GfxPortal(bool atStreamStart);
        void Load_GfxWorldDraw(bool atStreamStart);
        void Load_GfxReflectionProbe(bool atStreamStart);
        void Load_GfxLightmapArray(bool atStreamStart);
        void Load_GfxWorldVertexData(bool atStreamStart);
        void Load_GfxWorldVertexLayerData(bool atStreamStart);
        void Load_GfxLightGrid(bool atStreamStart);
        void Load_MaterialMemory(bool atStreamStart);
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
        GfxWorldXModelStreamInfo* varGfxWorldXModelStreamInfo;
        GfxLight* varGfxLight;
        GfxWorldDpvsPlanes* varGfxWorldDpvsPlanes;
        GfxCell* varGfxCell;
        GfxAabbTree* varGfxAabbTree;
        GfxPortal* varGfxPortal;
        GfxWorldDraw* varGfxWorldDraw;
        GfxReflectionProbe* varGfxReflectionProbe;
        GfxLightmapArray* varGfxLightmapArray;
        GfxWorldVertexData* varGfxWorldVertexData;
        GfxWorldVertexLayerData* varGfxWorldVertexLayerData;
        GfxLightGrid* varGfxLightGrid;
        MaterialMemory* varMaterialMemory;
        sunflare_t* varsunflare_t;
        GfxShadowGeometry* varGfxShadowGeometry;
        GfxLightRegion* varGfxLightRegion;
        GfxLightRegionHull* varGfxLightRegionHull;
        GfxWorldDpvsStatic* varGfxWorldDpvsStatic;
        GfxSurface* varGfxSurface;
        GfxStaticModelDrawInst* varGfxStaticModelDrawInst;
        GfxWorldDpvsDynamic* varGfxWorldDpvsDynamic;
        GfxWaterBuffer* varGfxWaterBuffer;
        GfxImage** varGfxImagePtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
{
    class Loader_Glasses final : public AssetLoader
    {
    public:
        Loader_Glasses(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<Glasses>* Load(Glasses** pAsset);
        
    private:
        void LoadArray_Glass(bool atStreamStart, size_t count);
        void Load_Glass(bool atStreamStart);
        void Load_GlassDef(bool atStreamStart);
        void Load_Glasses(bool atStreamStart);
        void LoadPtr_Glasses(bool atStreamStart);
        void LoadAsset_Glasses(Glasses** pAsset);
        
        XAssetInfo<Glasses>* m_asset_info;
        Glasses* varGlasses;
        Glasses** varGlassesPtr;
        
        Glass* varGlass;
        GlassDef* varGlassDef;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_menuDef_t final : public AssetLoader
    {
    public:
        Loader_menuDef_t(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<menuDef_t>* Load(menuDef_t** pAsset);
        
    private:
        void LoadPtrArray_itemDef_s(bool atStreamStart, size_t count);
        void LoadPtrArray_animParamsDef_t(bool atStreamStart, size_t count);
        void LoadArray_expressionRpn(bool atStreamStart, size_t count);
        void LoadArray_MenuRow(bool atStreamStart, size_t count);
        void LoadArray_MenuCell(bool atStreamStart, size_t count);
        void Load_windowDef_t(bool atStreamStart);
        void Load_GenericEventHandler(bool atStreamStart);
        void Load_GenericEventScript(bool atStreamStart);
        void Load_ScriptCondition(bool atStreamStart);
        void Load_ExpressionStatement(bool atStreamStart);
        void Load_expressionRpn(bool atStreamStart);
        void Load_expressionRpnDataUnion(bool atStreamStart);
        void Load_Operand(bool atStreamStart);
        void Load_operandInternalDataUnion(bool atStreamStart);
        void Load_ItemKeyHandler(bool atStreamStart);
        void Load_itemDef_s(bool atStreamStart);
        void Load_itemDefData_t(bool atStreamStart);
        void Load_textDef_s(bool atStreamStart);
        void Load_textExp_s(bool atStreamStart);
        void Load_textDefData_t(bool atStreamStart);
        void Load_focusItemDef_s(bool atStreamStart);
        void Load_focusDefData_t(bool atStreamStart);
        void Load_listBoxDef_s(bool atStreamStart);
        void Load_MenuRow(bool atStreamStart);
        void Load_MenuCell(bool atStreamStart);
        void Load_multiDef_s(bool atStreamStart);
        void Load_enumDvarDef_s(bool atStreamStart);
        void Load_imageDef_s(bool atStreamStart);
        void Load_ownerDrawDef_s(bool atStreamStart);
        void Load_rectData_s(bool atStreamStart);
        void Load_UIAnimInfo(bool atStreamStart);
        void Load_animParamsDef_t(bool atStreamStart);
        void Load_menuDef_t(bool atStreamStart);
        void LoadPtr_menuDef_t(bool atStreamStart);
        void LoadAsset_menuDef_t(menuDef_t** pAsset);
        
        XAssetInfo<menuDef_t>* m_asset_info;
        menuDef_t* varmenuDef_t;
        menuDef_t** varmenuDef_tPtr;
        
        windowDef_t* varwindowDef_t;
        GenericEventHandler* varGenericEventHandler;
        GenericEventScript* varGenericEventScript;
        ScriptCondition* varScriptCondition;
        ExpressionStatement* varExpressionStatement;
        expressionRpn* varexpressionRpn;
        expressionRpnDataUnion* varexpressionRpnDataUnion;
        Operand* varOperand;
        operandInternalDataUnion* varoperandInternalDataUnion;
        ItemKeyHandler* varItemKeyHandler;
        itemDef_s* varitemDef_s;
        itemDefData_t* varitemDefData_t;
        textDef_s* vartextDef_s;
        textExp_s* vartextExp_s;
        textDefData_t* vartextDefData_t;
        focusItemDef_s* varfocusItemDef_s;
        focusDefData_t* varfocusDefData_t;
        listBoxDef_s* varlistBoxDef_s;
        MenuRow* varMenuRow;
        MenuCell* varMenuCell;
        multiDef_s* varmultiDef_s;
        enumDvarDef_s* varenumDvarDef_s;
        imageDef_s* varimageDef_s;
        ownerDrawDef_s* varownerDrawDef_s;
        rectData_s* varrectData_s;
        UIAnimInfo* varUIAnimInfo;
        animParamsDef_t* varanimParamsDef_t;
        itemDef_s** varitemDef_sPtr;
        animParamsDef_t** varanimParamsDef_tPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_SndBank final : public AssetLoader
    {
    public:
        Loader_SndBank(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<SndBank>* Load(SndBank** pAsset);
        
    private:
        void LoadArray_snd_alias_list_t(bool atStreamStart, size_t count);
        void LoadArray_snd_alias_t(bool atStreamStart, size_t count);
        void Load_snd_alias_list_t(bool atStreamStart);
        void Load_snd_alias_t(bool atStreamStart);
        void Load_SoundFile(bool atStreamStart);
        void Load_SoundFileRef(bool atStreamStart);
        void Load_LoadedSound(bool atStreamStart);
        void Load_snd_asset(bool atStreamStart);
        void Load_StreamedSound(bool atStreamStart);
        void Load_PrimedSound(bool atStreamStart);
        void Load_SndBank(bool atStreamStart);
        void LoadPtr_SndBank(bool atStreamStart);
        void LoadAsset_SndBank(SndBank** pAsset);
        
        XAssetInfo<SndBank>* m_asset_info;
        SndBank* varSndBank;
        SndBank** varSndBankPtr;
        
        snd_alias_list_t* varsnd_alias_list_t;
        snd_alias_t* varsnd_alias_t;
        SoundFile* varSoundFile;
        SoundFileRef* varSoundFileRef;
        LoadedSound* varLoadedSound;
        snd_asset* varsnd_asset;
        StreamedSound* varStreamedSound;
        PrimedSound* varPrimedSound;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_SndPatch final : public AssetLoader
    {
    public:
        Loader_SndPatch(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<SndPatch>* Load(SndPatch** pAsset);
        
    private:
        void LoadArray_SoundFile(bool atStreamStart, size_t count);
        void Load_SoundFile(bool atStreamStart);
        void Load_SoundFileRef(bool atStreamStart);
        void Load_LoadedSound(bool atStreamStart);
        void Load_snd_asset(bool atStreamStart);
        void Load_StreamedSound(bool atStreamStart);
        void Load_PrimedSound(bool atStreamStart);
        void Load_SndPatch(bool atStreamStart);
        void LoadPtr_SndPatch(bool atStreamStart);
        void LoadAsset_SndPatch(SndPatch** pAsset);
        
        XAssetInfo<SndPatch>* m_asset_info;
        SndPatch* varSndPatch;
        SndPatch** varSndPatchPtr;
        
        SoundFile* varSoundFile;
        SoundFileRef* varSoundFileRef;
        LoadedSound* varLoadedSound;
        snd_asset* varsnd_asset;
        StreamedSound* varStreamedSound;
        PrimedSound* varPrimedSound;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
{
    class Loader_StringTable final : public AssetLoader
    {
    public:
        Loader_StringTable(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<StringTable>* Load(StringTable** pAsset);
        
    private:
        void LoadArray_StringTableCell(bool atStreamStart, size_t count);
        void Load_StringTableCell(bool atStreamStart);
        void Load_StringTable(bool atStreamStart);
        void LoadPtr_StringTable(bool atStreamStart);
        void LoadAsset_StringTable(StringTable** pAsset);
        
        XAssetInfo<StringTable>* m_asset_info;
        StringTable* varStringTable;
        StringTable** varStringTablePtr;
        
        StringTableCell* varStringTableCell;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
{
    class Loader_TextureList final : public AssetLoader
    {
    public:
        Loader_TextureList(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<TextureList>* Load(TextureList** pAsset);
        
    private:
        void Load_TextureList(bool atStreamStart);
        void LoadPtr_TextureList(bool atStreamStart);
        void LoadAsset_TextureList(TextureList** pAsset);
        
        XAssetInfo<TextureList>* m_asset_info;
        TextureList* varTextureList;
        TextureList** varTextureListPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
{
    class Loader_WeaponVariantDef final : public AssetLoader
    {
    public:
        Loader_WeaponVariantDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<WeaponVariantDef>* Load(WeaponVariantDef** pAsset);
        
    private:
        void LoadPtrArray_XModel(bool atStreamStart, size_t count);
        void Load_WeaponDef(bool atStreamStart);
        void Load_flameTable(bool atStreamStart);
        void Load_WeaponVariantDef(bool atStreamStart);
        void LoadPtr_WeaponVariantDef(bool atStreamStart);
        void LoadAsset_WeaponVariantDef(WeaponVariantDef** pAsset);
        
        XAssetInfo<WeaponVariantDef>* m_asset_info;
        WeaponVariantDef* varWeaponVariantDef;
        WeaponVariantDef** varWeaponVariantDefPtr;
        
        WeaponDef* varWeaponDef;
        flameTable* varflameTable;
        XModel** varXModelPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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








namespace T5Xenon
{
    class Loader_XGlobals final : public AssetLoader
    {
    public:
        Loader_XGlobals(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<XGlobals>* Load(XGlobals** pAsset);
        
    private:
        void Load_XGlobals(bool atStreamStart);
        void LoadPtr_XGlobals(bool atStreamStart);
        void LoadAsset_XGlobals(XGlobals** pAsset);
        
        XAssetInfo<XGlobals>* m_asset_info;
        XGlobals* varXGlobals;
        XGlobals** varXGlobalsPtr;
        
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5Xenon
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
        void LoadArray_Collmap(bool atStreamStart, size_t count);
        void LoadArray_PhysGeomInfo(bool atStreamStart, size_t count);
        void LoadArray_cbrushside_t(bool atStreamStart, size_t count);
        void Load_XSurface(bool atStreamStart);
        void Load_XSurfaceVertexInfo(bool atStreamStart);
        void Load_GfxPackedVertex0Union(bool atStreamStart);
        void Load_XRigidVertList(bool atStreamStart);
        void Load_XSurfaceCollisionTree(bool atStreamStart);
        void Load_XModelStreamInfo(bool atStreamStart);
        void Load_Collmap(bool atStreamStart);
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
        GfxPackedVertex0Union* varGfxPackedVertex0Union;
        XRigidVertList* varXRigidVertList;
        XSurfaceCollisionTree* varXSurfaceCollisionTree;
        XModelStreamInfo* varXModelStreamInfo;
        Collmap* varCollmap;
        PhysGeomList* varPhysGeomList;
        PhysGeomInfo* varPhysGeomInfo;
        BrushWrapper* varBrushWrapper;
        cbrushside_t* varcbrushside_t;
        Material** varMaterialPtr;
    };
}

using namespace T5Xenon;
// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:










using namespace T5Xenon;

Loader_clipMap_t::Loader_clipMap_t(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetClipMapMp::EnumEntry, zone, stream)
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
    varrope_t = nullptr;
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
            varcLeafBrushNodeLeaf_t->brushes = m_stream.Alloc<std::uint16_t>(2, &(varcLeafBrushNodeLeaf_t->brushes), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varcLeafBrushNode_s->leafBrushCount);
            m_stream.Load<std::uint16_t>(varcLeafBrushNodeLeaf_t->brushes, "std::uint16_t", arrayPointerCount);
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
        m_stream.Load<cbrush_t>(varcbrush_t, "cbrush_t"); // Size: 96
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
    
    if (varcbrush_t->verts)
    {
        const auto zonePtrType = GetZonePointerType(varcbrush_t->verts);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrush_t->verts = m_stream.Alloc<vec3_t>(4, &(varcbrush_t->verts), "vec3_t");
            m_stream.Load<vec3_t>(varcbrush_t->verts, "vec3_t");
            EndianSwap(*varcbrush_t->verts, EndianOperation::Decode);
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
    
    if (varDynEntityDef->destroyedxModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varDynEntityDef->destroyedxModel);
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
        m_stream.Load<PhysConstraint>(varPhysConstraint, "PhysConstraint"); // Size: 168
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
    
    if (varclipMap_t->nodes)
    {
        varclipMap_t->nodes = m_stream.Alloc<cNode_t>(4, &(varclipMap_t->nodes), "cNode_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numNodes);
        varcNode_t = varclipMap_t->nodes;
        LoadArray_cNode_t(true, arrayPointerCount);
    }
    
    if (varclipMap_t->leafs)
    {
        varclipMap_t->leafs = m_stream.Alloc<cLeaf_s>(4, &(varclipMap_t->leafs), "cLeaf_s");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numLeafs);
        m_stream.Load<cLeaf_s>(varclipMap_t->leafs, "cLeaf_s", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->leafs[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->leafbrushes)
    {
        varclipMap_t->leafbrushes = m_stream.Alloc<std::uint16_t>(2, &(varclipMap_t->leafbrushes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numLeafBrushes);
        m_stream.Load<std::uint16_t>(varclipMap_t->leafbrushes, "std::uint16_t", arrayPointerCount);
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
        varclipMap_t->verts = m_stream.Alloc<vec3_t>(4, &(varclipMap_t->verts), "vec3_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->vertCount);
        m_stream.Load<vec3_t>(varclipMap_t->verts, "vec3_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->verts[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->brushVerts)
    {
        varclipMap_t->brushVerts = m_stream.Alloc<vec3_t>(4, &(varclipMap_t->brushVerts), "vec3_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numBrushVerts);
        m_stream.Load<vec3_t>(varclipMap_t->brushVerts, "vec3_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->brushVerts[index], EndianOperation::Decode);
        }
    }
    
    if (varclipMap_t->uinds)
    {
        varclipMap_t->uinds = m_stream.Alloc<std::uint16_t>(2, &(varclipMap_t->uinds), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->nuinds);
        m_stream.Load<std::uint16_t>(varclipMap_t->uinds, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->uinds[index]);
        }
    }
    
    if (varclipMap_t->triIndices)
    {
        varclipMap_t->triIndices = m_stream.Alloc<std::uint16_t>(2, &(varclipMap_t->triIndices), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(3 * varclipMap_t->triCount);
        m_stream.Load<std::uint16_t>(varclipMap_t->triIndices, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->triIndices[index]);
        }
    }
    
    if (varclipMap_t->triEdgeIsWalkable)
    {
        varclipMap_t->triEdgeIsWalkable = m_stream.Alloc<char>(1, &(varclipMap_t->triEdgeIsWalkable), "char");
        const auto arrayPointerCount = static_cast<size_t>((3 * varclipMap_t->triCount + 31) / 32 * 4);
        m_stream.Load<char>(varclipMap_t->triEdgeIsWalkable, "char", arrayPointerCount);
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
        varclipMap_t->visibility = m_stream.Alloc<char>(1, &(varclipMap_t->visibility), "char");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numClusters * varclipMap_t->clusterBytes);
        m_stream.Load<char>(varclipMap_t->visibility, "char", arrayPointerCount);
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
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->ropes)
    {
        varclipMap_t->ropes = m_stream.Alloc<rope_t>(4, &(varclipMap_t->ropes), "rope_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->max_ropes);
        m_stream.Load<rope_t>(varclipMap_t->ropes, "rope_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varclipMap_t->ropes[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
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
    
    finish<AssetClipMapMp>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T5Xenon;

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
        m_stream.Load<ComPrimaryLight>(varComPrimaryLight, "ComPrimaryLight"); // Size: 220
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












using namespace T5Xenon;

Loader_ddlRoot_t::Loader_ddlRoot_t(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetDDL::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varddlRoot_t = nullptr;
    varddlRoot_tPtr = nullptr;
    
    varddlDef_t = nullptr;
    varddlStructDef_t = nullptr;
    varddlMemberDef_t = nullptr;
    varddlEnumDef_t = nullptr;
}

XAssetInfo<ddlRoot_t>* Loader_ddlRoot_t::Load(ddlRoot_t** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varddlRoot_tPtr = pAsset;
    LoadPtr_ddlRoot_t(false);
    

    
    return m_asset_info;
}

void Loader_ddlRoot_t::LoadArray_ddlStructDef_t(const bool atStreamStart, const size_t count)
{
    assert(varddlStructDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlStructDef_t>(varddlStructDef_t, "ddlStructDef_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varddlStructDef_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varddlStructDef_t;
    for (size_t index = 0; index < count; index++)
    {
        varddlStructDef_t = var;
        Load_ddlStructDef_t(false);
        var++;
    }
}

void Loader_ddlRoot_t::LoadArray_ddlMemberDef_t(const bool atStreamStart, const size_t count)
{
    assert(varddlMemberDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlMemberDef_t>(varddlMemberDef_t, "ddlMemberDef_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varddlMemberDef_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varddlMemberDef_t;
    for (size_t index = 0; index < count; index++)
    {
        varddlMemberDef_t = var;
        Load_ddlMemberDef_t(false);
        var++;
    }
}

void Loader_ddlRoot_t::LoadArray_ddlEnumDef_t(const bool atStreamStart, const size_t count)
{
    assert(varddlEnumDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlEnumDef_t>(varddlEnumDef_t, "ddlEnumDef_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varddlEnumDef_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varddlEnumDef_t;
    for (size_t index = 0; index < count; index++)
    {
        varddlEnumDef_t = var;
        Load_ddlEnumDef_t(false);
        var++;
    }
}

void Loader_ddlRoot_t::Load_ddlDef_t(const bool atStreamStart)
{
    assert(varddlDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlDef_t>(varddlDef_t, "ddlDef_t"); // Size: 28
        EndianSwap(*varddlDef_t, EndianOperation::Decode);
    }
    
    if (varddlDef_t->structList)
    {
        varddlDef_t->structList = m_stream.Alloc<ddlStructDef_t>(4, &(varddlDef_t->structList), "ddlStructDef_t");
        const auto arrayPointerCount = static_cast<size_t>(varddlDef_t->structCount);
        varddlStructDef_t = varddlDef_t->structList;
        LoadArray_ddlStructDef_t(true, arrayPointerCount);
    }
    
    if (varddlDef_t->enumList)
    {
        varddlDef_t->enumList = m_stream.Alloc<ddlEnumDef_t>(4, &(varddlDef_t->enumList), "ddlEnumDef_t");
        const auto arrayPointerCount = static_cast<size_t>(varddlDef_t->enumCount);
        varddlEnumDef_t = varddlDef_t->enumList;
        LoadArray_ddlEnumDef_t(true, arrayPointerCount);
    }
    
    if (varddlDef_t->next)
    {
        varddlDef_t->next = m_stream.Alloc<ddlDef_t>(4, &(varddlDef_t->next), "ddlDef_t");
        varddlDef_t = varddlDef_t->next;
        Load_ddlDef_t(true);
    }
}

void Loader_ddlRoot_t::Load_ddlStructDef_t(const bool atStreamStart)
{
    assert(varddlStructDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlStructDef_t>(varddlStructDef_t, "ddlStructDef_t"); // Size: 16
        EndianSwap(*varddlStructDef_t, EndianOperation::Decode);
    }
    
    varXString = &varddlStructDef_t->name;
    LoadXString(false);
    
    if (varddlStructDef_t->members)
    {
        varddlStructDef_t->members = m_stream.Alloc<ddlMemberDef_t>(4, &(varddlStructDef_t->members), "ddlMemberDef_t");
        const auto arrayPointerCount = static_cast<size_t>(varddlStructDef_t->memberCount);
        varddlMemberDef_t = varddlStructDef_t->members;
        LoadArray_ddlMemberDef_t(true, arrayPointerCount);
    }
}

void Loader_ddlRoot_t::Load_ddlMemberDef_t(const bool atStreamStart)
{
    assert(varddlMemberDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlMemberDef_t>(varddlMemberDef_t, "ddlMemberDef_t"); // Size: 48
        EndianSwap(*varddlMemberDef_t, EndianOperation::Decode);
    }
    
    varXString = &varddlMemberDef_t->name;
    LoadXString(false);
}

void Loader_ddlRoot_t::Load_ddlEnumDef_t(const bool atStreamStart)
{
    assert(varddlEnumDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlEnumDef_t>(varddlEnumDef_t, "ddlEnumDef_t"); // Size: 12
        EndianSwap(*varddlEnumDef_t, EndianOperation::Decode);
    }
    
    varXString = &varddlEnumDef_t->name;
    LoadXString(false);
    
    if (varddlEnumDef_t->members)
    {
        varddlEnumDef_t->members = m_stream.Alloc<const char*>(4, &(varddlEnumDef_t->members), "const char*");
        varXString = varddlEnumDef_t->members;
        LoadXStringArray(true, varddlEnumDef_t->memberCount);
    }
}

void Loader_ddlRoot_t::Load_ddlRoot_t(const bool atStreamStart)
{
    assert(varddlRoot_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlRoot_t>(varddlRoot_t, "ddlRoot_t"); // Size: 8
        EndianSwap(*varddlRoot_t, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varddlRoot_t->name;
    LoadXString(false);
    
    if (varddlRoot_t->ddlDef)
    {
        varddlRoot_t->ddlDef = m_stream.Alloc<ddlDef_t>(4, &(varddlRoot_t->ddlDef), "ddlDef_t");
        varddlDef_t = varddlRoot_t->ddlDef;
        Load_ddlDef_t(true);
    }
    
    m_stream.PopBlock();
}

void Loader_ddlRoot_t::LoadPtr_ddlRoot_t(const bool atStreamStart)
{
    assert(varddlRoot_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ddlRoot_t*>(varddlRoot_tPtr, "ddlRoot_t*");
        EndianSwap(*varddlRoot_tPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varddlRoot_tPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varddlRoot_tPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varddlRoot_tPtr = m_stream.Alloc<ddlRoot_t>(4, &(*varddlRoot_tPtr), "ddlRoot_t");
            
            ddlRoot_t** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<ddlRoot_t>();
            
            varddlRoot_t = *varddlRoot_tPtr;
            Load_ddlRoot_t(true);
            
            LoadAsset_ddlRoot_t(varddlRoot_tPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varddlRoot_tPtr;
        }
        else
        {
            *varddlRoot_tPtr = m_stream.ConvertOffsetToAliasNative(*varddlRoot_tPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_ddlRoot_t::LoadAsset_ddlRoot_t(ddlRoot_t** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetDDL>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:









using namespace T5Xenon;

Loader_DestructibleDef::Loader_DestructibleDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetDestructibleDef::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varDestructibleDef = nullptr;
    varDestructibleDefPtr = nullptr;
    
    varDestructiblePiece = nullptr;
    varDestructibleStage = nullptr;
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

void Loader_DestructibleDef::LoadArray_DestructibleStage(const bool atStreamStart, const size_t count)
{
    assert(varDestructibleStage != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleStage>(varDestructibleStage, "DestructibleStage", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varDestructibleStage[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varDestructibleStage;
    for (size_t index = 0; index < count; index++)
    {
        varDestructibleStage = var;
        Load_DestructibleStage(false);
        var++;
    }
}

void Loader_DestructibleDef::Load_DestructiblePiece(const bool atStreamStart)
{
    assert(varDestructiblePiece != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructiblePiece>(varDestructiblePiece, "DestructiblePiece"); // Size: 312
        EndianSwap(*varDestructiblePiece, EndianOperation::Decode);
    }
    
    varDestructibleStage = varDestructiblePiece->stages;
    LoadArray_DestructibleStage(false, 5);
    
    if (varDestructiblePiece->physConstraints)
    {
        Loader_PhysConstraints loader(m_zone, m_stream);
        loader.Load(&varDestructiblePiece->physConstraints);
    }
    
    varXString = &varDestructiblePiece->damageSound;
    LoadXString(false);
    
    if (varDestructiblePiece->burnEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varDestructiblePiece->burnEffect);
    }
    
    varXString = &varDestructiblePiece->burnSound;
    LoadXString(false);
}

void Loader_DestructibleDef::Load_DestructibleStage(const bool atStreamStart)
{
    assert(varDestructibleStage != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleStage>(varDestructibleStage, "DestructibleStage"); // Size: 48
        EndianSwap(*varDestructibleStage, EndianOperation::Decode);
    }
    
    if (varDestructibleStage->breakEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varDestructibleStage->breakEffect);
    }
    
    varXString = &varDestructibleStage->breakSound;
    LoadXString(false);
    
    varXString = &varDestructibleStage->breakNotify;
    LoadXString(false);
    
    varXString = &varDestructibleStage->loopSound;
    LoadXString(false);
    
    varXModelPtr = varDestructibleStage->spawnModel;
    LoadPtrArray_XModel(false, 3);
    
    if (varDestructibleStage->physPreset)
    {
        Loader_PhysPreset loader(m_zone, m_stream);
        loader.Load(&varDestructibleStage->physPreset);
    }
}

void Loader_DestructibleDef::Load_DestructibleDef(const bool atStreamStart)
{
    assert(varDestructibleDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<DestructibleDef>(varDestructibleDef, "DestructibleDef"); // Size: 24
        EndianSwap(*varDestructibleDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varDestructibleDef->name;
    LoadXString(false);
    
    if (varDestructibleDef->model)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varDestructibleDef->model);
    }
    
    if (varDestructibleDef->pristineModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varDestructibleDef->pristineModel);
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







using namespace T5Xenon;

Loader_EmblemSet::Loader_EmblemSet(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetEmblemSet::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varEmblemSet = nullptr;
    varEmblemSetPtr = nullptr;
    
    varEmblemCategory = nullptr;
    varEmblemIcon = nullptr;
    varEmblemBackground = nullptr;
}

XAssetInfo<EmblemSet>* Loader_EmblemSet::Load(EmblemSet** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varEmblemSetPtr = pAsset;
    LoadPtr_EmblemSet(false);
    

    
    return m_asset_info;
}

void Loader_EmblemSet::LoadArray_EmblemCategory(const bool atStreamStart, const size_t count)
{
    assert(varEmblemCategory != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemCategory>(varEmblemCategory, "EmblemCategory", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varEmblemCategory[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varEmblemCategory;
    for (size_t index = 0; index < count; index++)
    {
        varEmblemCategory = var;
        Load_EmblemCategory(false);
        var++;
    }
}

void Loader_EmblemSet::LoadArray_EmblemIcon(const bool atStreamStart, const size_t count)
{
    assert(varEmblemIcon != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemIcon>(varEmblemIcon, "EmblemIcon", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varEmblemIcon[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varEmblemIcon;
    for (size_t index = 0; index < count; index++)
    {
        varEmblemIcon = var;
        Load_EmblemIcon(false);
        var++;
    }
}

void Loader_EmblemSet::LoadArray_EmblemBackground(const bool atStreamStart, const size_t count)
{
    assert(varEmblemBackground != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemBackground>(varEmblemBackground, "EmblemBackground", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varEmblemBackground[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varEmblemBackground;
    for (size_t index = 0; index < count; index++)
    {
        varEmblemBackground = var;
        Load_EmblemBackground(false);
        var++;
    }
}

void Loader_EmblemSet::Load_EmblemCategory(const bool atStreamStart)
{
    assert(varEmblemCategory != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemCategory>(varEmblemCategory, "EmblemCategory"); // Size: 8
        EndianSwap(*varEmblemCategory, EndianOperation::Decode);
    }
    
    varXString = &varEmblemCategory->name;
    LoadXString(false);
    
    varXString = &varEmblemCategory->description;
    LoadXString(false);
}

void Loader_EmblemSet::Load_EmblemIcon(const bool atStreamStart)
{
    assert(varEmblemIcon != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemIcon>(varEmblemIcon, "EmblemIcon"); // Size: 40
        EndianSwap(*varEmblemIcon, EndianOperation::Decode);
    }
    
    if (varEmblemIcon->image)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varEmblemIcon->image);
    }
    
    varXString = &varEmblemIcon->description;
    LoadXString(false);
}

void Loader_EmblemSet::Load_EmblemBackground(const bool atStreamStart)
{
    assert(varEmblemBackground != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemBackground>(varEmblemBackground, "EmblemBackground"); // Size: 24
        EndianSwap(*varEmblemBackground, EndianOperation::Decode);
    }
    
    if (varEmblemBackground->material)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varEmblemBackground->material);
    }
    
    varXString = &varEmblemBackground->description;
    LoadXString(false);
}

void Loader_EmblemSet::Load_EmblemSet(const bool atStreamStart)
{
    assert(varEmblemSet != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemSet>(varEmblemSet, "EmblemSet"); // Size: 44
        EndianSwap(*varEmblemSet, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    if (varEmblemSet->layers)
    {
        varEmblemSet->layers = m_stream.Alloc<EmblemLayer>(4, &(varEmblemSet->layers), "EmblemLayer");
        const auto arrayPointerCount = static_cast<size_t>(varEmblemSet->layerCount);
        m_stream.Load<EmblemLayer>(varEmblemSet->layers, "EmblemLayer", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varEmblemSet->layers[index], EndianOperation::Decode);
        }
    }
    
    if (varEmblemSet->categories)
    {
        varEmblemSet->categories = m_stream.Alloc<EmblemCategory>(4, &(varEmblemSet->categories), "EmblemCategory");
        const auto arrayPointerCount = static_cast<size_t>(varEmblemSet->categoryCount);
        varEmblemCategory = varEmblemSet->categories;
        LoadArray_EmblemCategory(true, arrayPointerCount);
    }
    
    if (varEmblemSet->icons)
    {
        varEmblemSet->icons = m_stream.Alloc<EmblemIcon>(4, &(varEmblemSet->icons), "EmblemIcon");
        const auto arrayPointerCount = static_cast<size_t>(varEmblemSet->iconCount);
        varEmblemIcon = varEmblemSet->icons;
        LoadArray_EmblemIcon(true, arrayPointerCount);
    }
    
    if (varEmblemSet->backgrounds)
    {
        varEmblemSet->backgrounds = m_stream.Alloc<EmblemBackground>(4, &(varEmblemSet->backgrounds), "EmblemBackground");
        const auto arrayPointerCount = static_cast<size_t>(varEmblemSet->backgroundCount);
        varEmblemBackground = varEmblemSet->backgrounds;
        LoadArray_EmblemBackground(true, arrayPointerCount);
    }
    
    if (varEmblemSet->backgroundLookup)
    {
        varEmblemSet->backgroundLookup = m_stream.Alloc<std::int16_t>(2, &(varEmblemSet->backgroundLookup), "std::int16_t");
        const auto arrayPointerCount = static_cast<size_t>(varEmblemSet->backgroundLookupCount);
        m_stream.Load<std::int16_t>(varEmblemSet->backgroundLookup, "std::int16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varEmblemSet->backgroundLookup[index]);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_EmblemSet::LoadPtr_EmblemSet(const bool atStreamStart)
{
    assert(varEmblemSetPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemSet*>(varEmblemSetPtr, "EmblemSet*");
        EndianSwap(*varEmblemSetPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varEmblemSetPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varEmblemSetPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varEmblemSetPtr = m_stream.Alloc<EmblemSet>(4, &(*varEmblemSetPtr), "EmblemSet");
            
            EmblemSet** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<EmblemSet>();
            
            varEmblemSet = *varEmblemSetPtr;
            Load_EmblemSet(true);
            
            LoadAsset_EmblemSet(varEmblemSetPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varEmblemSetPtr;
        }
        else
        {
            *varEmblemSetPtr = m_stream.ConvertOffsetToAliasNative(*varEmblemSetPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_EmblemSet::LoadAsset_EmblemSet(EmblemSet** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetEmblemSet>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:






using namespace T5Xenon;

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







using namespace T5Xenon;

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
    varFxElemSpawnSound = nullptr;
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
        m_stream.Load<FxElemDef>(varFxElemDef, "FxElemDef"); // Size: 292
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
    
    varFxEffectDefRef = &varFxElemDef->effectAttached;
    Load_FxEffectDefRef(false);
    
    if (varFxElemDef->trailDef)
    {
        varFxElemDef->trailDef = m_stream.Alloc<FxTrailDef>(4, &(varFxElemDef->trailDef), "FxTrailDef");
        varFxTrailDef = varFxElemDef->trailDef;
        Load_FxTrailDef(true);
    }
    
    varFxElemSpawnSound = &varFxElemDef->spawnSound;
    Load_FxElemSpawnSound(false);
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
    
    if (varFxElemDef->elemType == FX_ELEM_TYPE_SPRITE_BILLBOARD || varFxElemDef->elemType == FX_ELEM_TYPE_SPRITE_ORIENTED || varFxElemDef->elemType == FX_ELEM_TYPE_SPRITE_ROTATED || varFxElemDef->elemType == FX_ELEM_TYPE_TAIL || varFxElemDef->elemType == FX_ELEM_TYPE_LINE || varFxElemDef->elemType == FX_ELEM_TYPE_TRAIL || varFxElemDef->elemType == FX_ELEM_TYPE_CLOUD)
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
        varFxTrailDef->inds = m_stream.Alloc<std::uint16_t>(2, &(varFxTrailDef->inds), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varFxTrailDef->indCount);
        m_stream.Load<std::uint16_t>(varFxTrailDef->inds, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varFxTrailDef->inds[index]);
        }
    }
}

void Loader_FxEffectDef::Load_FxElemSpawnSound(const bool atStreamStart)
{
    assert(varFxElemSpawnSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemSpawnSound>(varFxElemSpawnSound, "FxElemSpawnSound"); // Size: 4
        EndianSwap(*varFxElemSpawnSound, EndianOperation::Decode);
    }
    
    varXString = &varFxElemSpawnSound->spawnSound;
    LoadXString(false);
}

void Loader_FxEffectDef::Load_FxEffectDef(const bool atStreamStart)
{
    assert(varFxEffectDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxEffectDef>(varFxEffectDef, "FxEffectDef"); // Size: 60
        EndianSwap(*varFxEffectDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varFxEffectDef->name;
    LoadXString(false);
    
    if (varFxEffectDef->elemDefs)
    {
        varFxEffectDef->elemDefs = m_stream.Alloc<FxElemDef>(4, &(varFxEffectDef->elemDefs), "FxElemDef");
        const auto arrayPointerCount = static_cast<size_t>(varFxEffectDef->elemDefCountLooping + varFxEffectDef->elemDefCountOneShot + varFxEffectDef->elemDefCountEmission);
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






using namespace T5Xenon;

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
        const auto arrayPointerCount = static_cast<size_t>(21);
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












using namespace T5Xenon;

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
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount + 128);
        varpathnode_t = varPathData->nodes;
        LoadArray_pathnode_t(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varPathData->basenodes)
    {
        varPathData->basenodes = m_stream.Alloc<pathbasenode_t>(16, &(varPathData->basenodes), "pathbasenode_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount + 128);
        m_stream.Load<pathbasenode_t>(varPathData->basenodes, "pathbasenode_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->basenodes[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varPathData->chainNodeForNode)
    {
        varPathData->chainNodeForNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->chainNodeForNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->chainNodeForNode, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->chainNodeForNode[index]);
        }
    }
    
    if (varPathData->nodeForChainNode)
    {
        varPathData->nodeForChainNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->nodeForChainNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->nodeForChainNode, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->nodeForChainNode[index]);
        }
    }
    
    if (varPathData->pathVis)
    {
        varPathData->pathVis = m_stream.Alloc<char>(1, &(varPathData->pathVis), "char");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->visBytes);
        m_stream.Load<char>(varPathData->pathVis, "char", arrayPointerCount);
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
    
    if (varpathnode_tree_t->axis < 0)
    {
        varpathnode_tree_nodes_t = &varpathnode_tree_info_t->s;
        Load_pathnode_tree_nodes_t(false);
    }
    else
    {
        varpathnode_tree_tPtr = varpathnode_tree_info_t->child;
        LoadPtrArray_pathnode_tree_t(false, 2);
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
        varpathnode_tree_nodes_t->nodes = m_stream.Alloc<std::uint16_t>(2, &(varpathnode_tree_nodes_t->nodes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_tree_nodes_t->nodeCount);
        m_stream.Load<std::uint16_t>(varpathnode_tree_nodes_t->nodes, "std::uint16_t", arrayPointerCount);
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












using namespace T5Xenon;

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
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount + 128);
        varpathnode_t = varPathData->nodes;
        LoadArray_pathnode_t(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varPathData->basenodes)
    {
        varPathData->basenodes = m_stream.Alloc<pathbasenode_t>(16, &(varPathData->basenodes), "pathbasenode_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount + 128);
        m_stream.Load<pathbasenode_t>(varPathData->basenodes, "pathbasenode_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->basenodes[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varPathData->chainNodeForNode)
    {
        varPathData->chainNodeForNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->chainNodeForNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->chainNodeForNode, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->chainNodeForNode[index]);
        }
    }
    
    if (varPathData->nodeForChainNode)
    {
        varPathData->nodeForChainNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->nodeForChainNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->nodeForChainNode, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varPathData->nodeForChainNode[index]);
        }
    }
    
    if (varPathData->pathVis)
    {
        varPathData->pathVis = m_stream.Alloc<char>(1, &(varPathData->pathVis), "char");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->visBytes);
        m_stream.Load<char>(varPathData->pathVis, "char", arrayPointerCount);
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
    
    if (varpathnode_tree_t->axis < 0)
    {
        varpathnode_tree_nodes_t = &varpathnode_tree_info_t->s;
        Load_pathnode_tree_nodes_t(false);
    }
    else
    {
        varpathnode_tree_tPtr = varpathnode_tree_info_t->child;
        LoadPtrArray_pathnode_tree_t(false, 2);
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
        varpathnode_tree_nodes_t->nodes = m_stream.Alloc<std::uint16_t>(2, &(varpathnode_tree_nodes_t->nodes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_tree_nodes_t->nodeCount);
        m_stream.Load<std::uint16_t>(varpathnode_tree_nodes_t->nodes, "std::uint16_t", arrayPointerCount);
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












using namespace T5Xenon;

Loader_GfxImage::Loader_GfxImage(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetImage::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxImage = nullptr;
    varGfxImagePtr = nullptr;
    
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

void Loader_GfxImage::Load_GfxImage(const bool atStreamStart)
{
    assert(varGfxImage != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImage>(varGfxImage, "GfxImage"); // Size: 156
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






using namespace T5Xenon;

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









using namespace T5Xenon;

Loader_GfxWorld::Loader_GfxWorld(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetGfxWorld::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxWorld = nullptr;
    varGfxWorldPtr = nullptr;
    
    varGfxWorldStreamInfo = nullptr;
    varGfxWorldXModelStreamInfo = nullptr;
    varGfxLight = nullptr;
    varGfxWorldDpvsPlanes = nullptr;
    varGfxCell = nullptr;
    varGfxAabbTree = nullptr;
    varGfxPortal = nullptr;
    varGfxWorldDraw = nullptr;
    varGfxReflectionProbe = nullptr;
    varGfxLightmapArray = nullptr;
    varGfxWorldVertexData = nullptr;
    varGfxWorldVertexLayerData = nullptr;
    varGfxLightGrid = nullptr;
    varMaterialMemory = nullptr;
    varsunflare_t = nullptr;
    varGfxShadowGeometry = nullptr;
    varGfxLightRegion = nullptr;
    varGfxLightRegionHull = nullptr;
    varGfxWorldDpvsStatic = nullptr;
    varGfxSurface = nullptr;
    varGfxStaticModelDrawInst = nullptr;
    varGfxWorldDpvsDynamic = nullptr;
    varGfxWaterBuffer = nullptr;
    varGfxImagePtr = nullptr;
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

void Loader_GfxWorld::LoadPtrArray_GfxImage(const bool atStreamStart, const size_t count)
{
    assert(varGfxImagePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImage*>(varGfxImagePtr, "GfxImage*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGfxImagePtr[index]);
        }
    }
    
    GfxImage** var = varGfxImagePtr;
    for (size_t index = 0; index < count; index++)
    {
        varGfxImagePtr = var;
        if (*varGfxImagePtr)
        {
            Loader_GfxImage loader(m_zone, m_stream);
            loader.Load(varGfxImagePtr);
        }
        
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

void Loader_GfxWorld::Load_GfxWorldXModelStreamInfo(const bool atStreamStart)
{
    assert(varGfxWorldXModelStreamInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldXModelStreamInfo>(varGfxWorldXModelStreamInfo, "GfxWorldXModelStreamInfo"); // Size: 20
        EndianSwap(*varGfxWorldXModelStreamInfo, EndianOperation::Decode);
    }
    
    if (varGfxWorldXModelStreamInfo->aabbTrees)
    {
        varGfxWorldXModelStreamInfo->aabbTrees = m_stream.Alloc<GfxStreamingAabbTree>(4, &(varGfxWorldXModelStreamInfo->aabbTrees), "GfxStreamingAabbTree");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldXModelStreamInfo->aabbTreeCount);
        m_stream.Load<GfxStreamingAabbTree>(varGfxWorldXModelStreamInfo->aabbTrees, "GfxStreamingAabbTree", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldXModelStreamInfo->aabbTrees[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorldXModelStreamInfo->smodelIndices)
    {
        varGfxWorldXModelStreamInfo->smodelIndices = m_stream.Alloc<std::uint16_t>(2, &(varGfxWorldXModelStreamInfo->smodelIndices), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldXModelStreamInfo->smodelIndexCount);
        m_stream.Load<std::uint16_t>(varGfxWorldXModelStreamInfo->smodelIndices, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldXModelStreamInfo->smodelIndices[index]);
        }
    }
}

void Loader_GfxWorld::Load_GfxLight(const bool atStreamStart)
{
    assert(varGfxLight != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLight>(varGfxLight, "GfxLight"); // Size: 368
        EndianSwap(*varGfxLight, EndianOperation::Decode);
    }
    
    if (varGfxLight->def)
    {
        Loader_GfxLightDef loader(m_zone, m_stream);
        loader.Load(&varGfxLight->def);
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
        varGfxWorldDpvsPlanes->nodes = m_stream.Alloc<std::uint16_t>(2, &(varGfxWorldDpvsPlanes->nodes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->nodeCount);
        m_stream.Load<std::uint16_t>(varGfxWorldDpvsPlanes->nodes, "std::uint16_t", arrayPointerCount);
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
        varGfxCell->reflectionProbes = m_stream.Alloc<char>(1, &(varGfxCell->reflectionProbes), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxCell->reflectionProbeCount);
        m_stream.Load<char>(varGfxCell->reflectionProbes, "char", arrayPointerCount);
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
            varGfxAabbTree->smodelIndexes = m_stream.Alloc<std::uint16_t>(2, &(varGfxAabbTree->smodelIndexes), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varGfxAabbTree->smodelIndexCount);
            m_stream.Load<std::uint16_t>(varGfxAabbTree->smodelIndexes, "std::uint16_t", arrayPointerCount);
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

void Loader_GfxWorld::Load_GfxWorldDraw(const bool atStreamStart)
{
    assert(varGfxWorldDraw != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldDraw>(varGfxWorldDraw, "GfxWorldDraw"); // Size: 280
        EndianSwap(*varGfxWorldDraw, EndianOperation::Decode);
    }
    
    if (varGfxWorldDraw->reflectionProbes)
    {
        varGfxWorldDraw->reflectionProbes = m_stream.Alloc<GfxReflectionProbe>(4, &(varGfxWorldDraw->reflectionProbes), "GfxReflectionProbe");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->reflectionProbeCount);
        varGfxReflectionProbe = varGfxWorldDraw->reflectionProbes;
        LoadArray_GfxReflectionProbe(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDraw->reflectionProbeTextures)
    {
        varGfxWorldDraw->reflectionProbeTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorldDraw->reflectionProbeTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->reflectionProbeCount);
        m_stream.Load<GfxTexture>(varGfxWorldDraw->reflectionProbeTextures, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDraw->reflectionProbeTextures[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    if (varGfxWorldDraw->lightmaps)
    {
        varGfxWorldDraw->lightmaps = m_stream.Alloc<GfxLightmapArray>(4, &(varGfxWorldDraw->lightmaps), "GfxLightmapArray");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->lightmapCount);
        varGfxLightmapArray = varGfxWorldDraw->lightmaps;
        LoadArray_GfxLightmapArray(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDraw->lightmapPrimaryTextures)
    {
        varGfxWorldDraw->lightmapPrimaryTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorldDraw->lightmapPrimaryTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorldDraw->lightmapPrimaryTextures, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDraw->lightmapPrimaryTextures[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDraw->lightmapSecondaryTextures)
    {
        varGfxWorldDraw->lightmapSecondaryTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorldDraw->lightmapSecondaryTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorldDraw->lightmapSecondaryTextures, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDraw->lightmapSecondaryTextures[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDraw->lightmapSecondaryTexturesB)
    {
        varGfxWorldDraw->lightmapSecondaryTexturesB = m_stream.Alloc<GfxTexture>(4, &(varGfxWorldDraw->lightmapSecondaryTexturesB), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorldDraw->lightmapSecondaryTexturesB, "GfxTexture", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDraw->lightmapSecondaryTexturesB[index], EndianOperation::Decode);
        }
    }
    m_stream.PopBlock();
    
    varGfxImagePtr = varGfxWorldDraw->terrainScorchImages;
    LoadPtrArray_GfxImage(false, 31);
    
    varGfxWorldVertexData = &varGfxWorldDraw->vd;
    Load_GfxWorldVertexData(false);
    
    varGfxWorldVertexLayerData = &varGfxWorldDraw->vld;
    Load_GfxWorldVertexLayerData(false);
    
    if (varGfxWorldDraw->indices)
    {
        varGfxWorldDraw->indices = m_stream.Alloc<std::uint16_t>(2, &(varGfxWorldDraw->indices), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->indexCount);
        m_stream.Load<std::uint16_t>(varGfxWorldDraw->indices, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDraw->indices[index]);
        }
    }
}

void Loader_GfxWorld::Load_GfxReflectionProbe(const bool atStreamStart)
{
    assert(varGfxReflectionProbe != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxReflectionProbe>(varGfxReflectionProbe, "GfxReflectionProbe"); // Size: 24
        EndianSwap(*varGfxReflectionProbe, EndianOperation::Decode);
    }
    
    if (varGfxReflectionProbe->reflectionImage)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxReflectionProbe->reflectionImage);
    }
    
    if (varGfxReflectionProbe->probeVolumes)
    {
        varGfxReflectionProbe->probeVolumes = m_stream.Alloc<GfxReflectionProbeVolumeData>(4, &(varGfxReflectionProbe->probeVolumes), "GfxReflectionProbeVolumeData");
        const auto arrayPointerCount = static_cast<size_t>(varGfxReflectionProbe->probeVolumeCount);
        m_stream.Load<GfxReflectionProbeVolumeData>(varGfxReflectionProbe->probeVolumes, "GfxReflectionProbeVolumeData", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxReflectionProbe->probeVolumes[index], EndianOperation::Decode);
        }
    }
}

void Loader_GfxWorld::Load_GfxLightmapArray(const bool atStreamStart)
{
    assert(varGfxLightmapArray != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightmapArray>(varGfxLightmapArray, "GfxLightmapArray"); // Size: 12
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
    
    if (varGfxLightmapArray->secondaryB)
    {
        Loader_GfxImage loader(m_zone, m_stream);
        loader.Load(&varGfxLightmapArray->secondaryB);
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
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->vertexCount);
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
        varGfxWorldVertexLayerData->data = m_stream.Alloc<char>(1, &(varGfxWorldVertexLayerData->data), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->vertexLayerDataSize);
        m_stream.Load<char>(varGfxWorldVertexLayerData->data, "char", arrayPointerCount);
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
        varGfxLightGrid->rowDataStart = m_stream.Alloc<std::uint16_t>(2, &(varGfxLightGrid->rowDataStart), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->maxs[varGfxLightGrid->rowAxis] - varGfxLightGrid->mins[varGfxLightGrid->rowAxis] + 1);
        m_stream.Load<std::uint16_t>(varGfxLightGrid->rowDataStart, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxLightGrid->rowDataStart[index]);
        }
    }
    
    if (varGfxLightGrid->rawRowData)
    {
        varGfxLightGrid->rawRowData = m_stream.Alloc<aligned_byte_pointer>(4, &(varGfxLightGrid->rawRowData), "aligned_byte_pointer");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->rawRowDataSize);
        m_stream.Load<aligned_byte_pointer>(varGfxLightGrid->rawRowData, "aligned_byte_pointer", arrayPointerCount);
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
        varGfxLightGrid->colors = m_stream.Alloc<GfxCompressedLightGridColors>(4, &(varGfxLightGrid->colors), "GfxCompressedLightGridColors");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->colorCount);
        m_stream.Load<GfxCompressedLightGridColors>(varGfxLightGrid->colors, "GfxCompressedLightGridColors", arrayPointerCount);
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
        varGfxShadowGeometry->sortedSurfIndex = m_stream.Alloc<std::uint16_t>(2, &(varGfxShadowGeometry->sortedSurfIndex), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxShadowGeometry->surfaceCount);
        m_stream.Load<std::uint16_t>(varGfxShadowGeometry->sortedSurfIndex, "std::uint16_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxShadowGeometry->sortedSurfIndex[index]);
        }
    }
    
    if (varGfxShadowGeometry->smodelIndex)
    {
        varGfxShadowGeometry->smodelIndex = m_stream.Alloc<std::uint16_t>(2, &(varGfxShadowGeometry->smodelIndex), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxShadowGeometry->smodelCount);
        m_stream.Load<std::uint16_t>(varGfxShadowGeometry->smodelIndex, "std::uint16_t", arrayPointerCount);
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
        m_stream.Load<GfxWorldDpvsStatic>(varGfxWorldDpvsStatic, "GfxWorldDpvsStatic"); // Size: 112
        EndianSwap(*varGfxWorldDpvsStatic, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[0])
    {
        varGfxWorldDpvsStatic->smodelVisData[0] = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->smodelVisData[0]), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->smodelVisData[0], "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->smodelVisData[0][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[1])
    {
        varGfxWorldDpvsStatic->smodelVisData[1] = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->smodelVisData[1]), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->smodelVisData[1], "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->smodelVisData[1][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[2])
    {
        varGfxWorldDpvsStatic->smodelVisData[2] = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->smodelVisData[2]), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->smodelVisData[2], "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->smodelVisData[2][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[0])
    {
        varGfxWorldDpvsStatic->surfaceVisData[0] = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->surfaceVisData[0]), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->surfaceVisData[0], "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->surfaceVisData[0][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[1])
    {
        varGfxWorldDpvsStatic->surfaceVisData[1] = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->surfaceVisData[1]), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->surfaceVisData[1], "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->surfaceVisData[1][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[2])
    {
        varGfxWorldDpvsStatic->surfaceVisData[2] = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->surfaceVisData[2]), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->surfaceVisData[2], "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->surfaceVisData[2][index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisDataCameraSaved)
    {
        varGfxWorldDpvsStatic->smodelVisDataCameraSaved = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->smodelVisDataCameraSaved), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->smodelVisDataCameraSaved, "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->smodelVisDataCameraSaved[index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisDataCameraSaved)
    {
        varGfxWorldDpvsStatic->surfaceVisDataCameraSaved = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->surfaceVisDataCameraSaved), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->surfaceVisDataCameraSaved, "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->surfaceVisDataCameraSaved[index]);
        }
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->lodData)
    {
        varGfxWorldDpvsStatic->lodData = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->lodData), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(2 * varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->lodData, "raw_uint128", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorldDpvsStatic->lodData[index]);
        }
    }
    m_stream.PopBlock();
    
    if (varGfxWorldDpvsStatic->sortedSurfIndex)
    {
        varGfxWorldDpvsStatic->sortedSurfIndex = m_stream.Alloc<std::uint16_t>(2, &(varGfxWorldDpvsStatic->sortedSurfIndex), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<std::uint16_t>(varGfxWorldDpvsStatic->sortedSurfIndex, "std::uint16_t", arrayPointerCount);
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
        varGfxWorldDpvsStatic->surfaces = m_stream.Alloc<GfxSurface>(16, &(varGfxWorldDpvsStatic->surfaces), "GfxSurface");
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
        varGfxWorldDpvsStatic->surfaceCastsSunShadow = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->surfaceCastsSunShadow), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->surfaceCastsSunShadow, "raw_uint128", arrayPointerCount);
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
        m_stream.Load<GfxSurface>(varGfxSurface, "GfxSurface"); // Size: 80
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
        m_stream.Load<GfxStaticModelDrawInst>(varGfxStaticModelDrawInst, "GfxStaticModelDrawInst"); // Size: 44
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
        varGfxWorldDpvsDynamic->dynEntVisData[0][0] = m_stream.Alloc<char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][0]), "char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<char>(varGfxWorldDpvsDynamic->dynEntVisData[0][0], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][1])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][1] = m_stream.Alloc<char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][1]), "char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<char>(varGfxWorldDpvsDynamic->dynEntVisData[0][1], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][2])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][2] = m_stream.Alloc<char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][2]), "char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<char>(varGfxWorldDpvsDynamic->dynEntVisData[0][2], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][0])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][0] = m_stream.Alloc<char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][0]), "char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<char>(varGfxWorldDpvsDynamic->dynEntVisData[1][0], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][1])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][1] = m_stream.Alloc<char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][1]), "char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<char>(varGfxWorldDpvsDynamic->dynEntVisData[1][1], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][2])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][2] = m_stream.Alloc<char>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][2]), "char");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<char>(varGfxWorldDpvsDynamic->dynEntVisData[1][2], "char", arrayPointerCount);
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
        m_stream.Load<GfxWorld>(varGfxWorld, "GfxWorld"); // Size: 1192
        EndianSwap(*varGfxWorld, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGfxWorld->name;
    LoadXString(false);
    
    varXString = &varGfxWorld->baseName;
    LoadXString(false);
    
    varGfxWorldStreamInfo = &varGfxWorld->streamInfo;
    Load_GfxWorldStreamInfo(false);
    
    varGfxWorldXModelStreamInfo = &varGfxWorld->xmodelStreamInfo;
    Load_GfxWorldXModelStreamInfo(false);
    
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
            varGfxWorld->sunLight = m_stream.Alloc<GfxLight>(16, &(varGfxWorld->sunLight), "GfxLight");
            varGfxLight = varGfxWorld->sunLight;
            Load_GfxLight(true);
        }
        else
        {
            varGfxWorld->sunLight = m_stream.ConvertOffsetToPointerNative(varGfxWorld->sunLight);
        }
    }
    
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
    
    if (varGfxWorld->shadowMapVolumes)
    {
        varGfxWorld->shadowMapVolumes = m_stream.Alloc<GfxShadowMapVolume>(4, &(varGfxWorld->shadowMapVolumes), "GfxShadowMapVolume");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->shadowMapVolumeCount);
        m_stream.Load<GfxShadowMapVolume>(varGfxWorld->shadowMapVolumes, "GfxShadowMapVolume", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->shadowMapVolumes[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->shadowMapVolumePlanes)
    {
        varGfxWorld->shadowMapVolumePlanes = m_stream.Alloc<GfxVolumePlane>(4, &(varGfxWorld->shadowMapVolumePlanes), "GfxVolumePlane");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->shadowMapVolumePlaneCount);
        m_stream.Load<GfxVolumePlane>(varGfxWorld->shadowMapVolumePlanes, "GfxVolumePlane", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->shadowMapVolumePlanes[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->exposureVolumes)
    {
        varGfxWorld->exposureVolumes = m_stream.Alloc<GfxExposureVolume>(4, &(varGfxWorld->exposureVolumes), "GfxExposureVolume");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->exposureVolumeCount);
        m_stream.Load<GfxExposureVolume>(varGfxWorld->exposureVolumes, "GfxExposureVolume", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->exposureVolumes[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->exposureVolumePlanes)
    {
        varGfxWorld->exposureVolumePlanes = m_stream.Alloc<GfxVolumePlane>(4, &(varGfxWorld->exposureVolumePlanes), "GfxVolumePlane");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->exposureVolumePlaneCount);
        m_stream.Load<GfxVolumePlane>(varGfxWorld->exposureVolumePlanes, "GfxVolumePlane", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->exposureVolumePlanes[index], EndianOperation::Decode);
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
    
    varGfxWorldDraw = &varGfxWorld->draw;
    Load_GfxWorldDraw(false);
    
    varGfxLightGrid = &varGfxWorld->lightGrid;
    Load_GfxLightGrid(false);
    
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
        varGfxWorld->nonSunPrimaryLightForModelDynEnt = m_stream.Alloc<char>(1, &(varGfxWorld->nonSunPrimaryLightForModelDynEnt), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[0]);
        m_stream.Load<char>(varGfxWorld->nonSunPrimaryLightForModelDynEnt, "char", arrayPointerCount);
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
    
    if (varGfxWorld->coronaMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGfxWorld->coronaMaterial);
    }
    
    if (varGfxWorld->ropeMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGfxWorld->ropeMaterial);
    }
    
    if (varGfxWorld->occluders)
    {
        varGfxWorld->occluders = m_stream.Alloc<Occluder>(4, &(varGfxWorld->occluders), "Occluder");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->numOccluders);
        m_stream.Load<Occluder>(varGfxWorld->occluders, "Occluder", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->occluders[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->outdoorBounds)
    {
        varGfxWorld->outdoorBounds = m_stream.Alloc<GfxOutdoorBounds>(4, &(varGfxWorld->outdoorBounds), "GfxOutdoorBounds");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->numOutdoorBounds);
        m_stream.Load<GfxOutdoorBounds>(varGfxWorld->outdoorBounds, "GfxOutdoorBounds", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->outdoorBounds[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->heroLights)
    {
        varGfxWorld->heroLights = m_stream.Alloc<GfxHeroLight>(4, &(varGfxWorld->heroLights), "GfxHeroLight");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->heroLightCount);
        m_stream.Load<GfxHeroLight>(varGfxWorld->heroLights, "GfxHeroLight", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->heroLights[index], EndianOperation::Decode);
        }
    }
    
    if (varGfxWorld->heroLightTree)
    {
        varGfxWorld->heroLightTree = m_stream.Alloc<GfxHeroLightTree>(4, &(varGfxWorld->heroLightTree), "GfxHeroLightTree");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->heroLightTreeCount);
        m_stream.Load<GfxHeroLightTree>(varGfxWorld->heroLightTree, "GfxHeroLightTree", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGfxWorld->heroLightTree[index], EndianOperation::Decode);
        }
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








// Referenced Assets:







using namespace T5Xenon;

Loader_Glasses::Loader_Glasses(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetGlasses::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGlasses = nullptr;
    varGlassesPtr = nullptr;
    
    varGlass = nullptr;
    varGlassDef = nullptr;
}

XAssetInfo<Glasses>* Loader_Glasses::Load(Glasses** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varGlassesPtr = pAsset;
    LoadPtr_Glasses(false);
    

    
    return m_asset_info;
}

void Loader_Glasses::LoadArray_Glass(const bool atStreamStart, const size_t count)
{
    assert(varGlass != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Glass>(varGlass, "Glass", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varGlass[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varGlass;
    for (size_t index = 0; index < count; index++)
    {
        varGlass = var;
        Load_Glass(false);
        var++;
    }
}

void Loader_Glasses::Load_Glass(const bool atStreamStart)
{
    assert(varGlass != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Glass>(varGlass, "Glass"); // Size: 124
        EndianSwap(*varGlass, EndianOperation::Decode);
    }
    
    if (varGlass->glassDef)
    {
        const auto zonePtrType = GetZonePointerType(varGlass->glassDef);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGlass->glassDef = m_stream.Alloc<GlassDef>(4, &(varGlass->glassDef), "GlassDef");
            varGlassDef = varGlass->glassDef;
            Load_GlassDef(true);
        }
        else
        {
            varGlass->glassDef = m_stream.ConvertOffsetToPointerNative(varGlass->glassDef);
        }
    }
    
    if (varGlass->outline)
    {
        varGlass->outline = m_stream.Alloc<vec2_t>(4, &(varGlass->outline), "vec2_t");
        const auto arrayPointerCount = static_cast<size_t>(varGlass->numOutlineVerts);
        m_stream.Load<vec2_t>(varGlass->outline, "vec2_t", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varGlass->outline[index], EndianOperation::Decode);
        }
    }
}

void Loader_Glasses::Load_GlassDef(const bool atStreamStart)
{
    assert(varGlassDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GlassDef>(varGlassDef, "GlassDef"); // Size: 60
        EndianSwap(*varGlassDef, EndianOperation::Decode);
    }
    
    varXString = &varGlassDef->name;
    LoadXString(false);
    
    if (varGlassDef->pristineMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGlassDef->pristineMaterial);
    }
    
    if (varGlassDef->crackedMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGlassDef->crackedMaterial);
    }
    
    if (varGlassDef->shardMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varGlassDef->shardMaterial);
    }
    
    varXString = &varGlassDef->crackSound;
    LoadXString(false);
    
    varXString = &varGlassDef->shatterShound;
    LoadXString(false);
    
    varXString = &varGlassDef->autoShatterShound;
    LoadXString(false);
    
    if (varGlassDef->crackEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varGlassDef->crackEffect);
    }
    
    if (varGlassDef->shatterEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varGlassDef->shatterEffect);
    }
}

void Loader_Glasses::Load_Glasses(const bool atStreamStart)
{
    assert(varGlasses != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Glasses>(varGlasses, "Glasses"); // Size: 56
        EndianSwap(*varGlasses, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGlasses->name;
    LoadXString(false);
    
    if (varGlasses->glasses)
    {
        varGlasses->glasses = m_stream.Alloc<Glass>(4, &(varGlasses->glasses), "Glass");
        const auto arrayPointerCount = static_cast<size_t>(varGlasses->numGlasses);
        varGlass = varGlasses->glasses;
        LoadArray_Glass(true, arrayPointerCount);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGlasses->workMemory)
    {
        varGlasses->workMemory = m_stream.Alloc<unsigned char>(32, &(varGlasses->workMemory), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varGlasses->workMemorySize);
        m_stream.Load<unsigned char>(varGlasses->workMemory, "unsigned char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PopBlock();
}

void Loader_Glasses::LoadPtr_Glasses(const bool atStreamStart)
{
    assert(varGlassesPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Glasses*>(varGlassesPtr, "Glasses*");
        EndianSwap(*varGlassesPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varGlassesPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varGlassesPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varGlassesPtr = m_stream.Alloc<Glasses>(4, &(*varGlassesPtr), "Glasses");
            
            Glasses** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<Glasses>();
            
            varGlasses = *varGlassesPtr;
            Load_Glasses(true);
            
            LoadAsset_Glasses(varGlassesPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varGlassesPtr;
        }
        else
        {
            *varGlassesPtr = m_stream.ConvertOffsetToAliasNative(*varGlassesPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_Glasses::LoadAsset_Glasses(Glasses** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetGlasses>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T5Xenon;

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












using namespace T5Xenon;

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







using namespace T5Xenon;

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
        m_stream.Load<MaterialInfo>(varMaterialInfo, "MaterialInfo"); // Size: 32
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
        m_stream.Load<Material>(varMaterial, "Material"); // Size: 128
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












using namespace T5Xenon;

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






using namespace T5Xenon;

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
        m_stream.Load<MaterialPass>(varMaterialPass, "MaterialPass"); // Size: 92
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
    LoadPtrArray_MaterialVertexShader(false, 17);
    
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
        m_stream.Load<MaterialTechniqueSet>(varMaterialTechniqueSet, "MaterialTechniqueSet"); // Size: 292
        EndianSwap(*varMaterialTechniqueSet, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varMaterialTechniqueSet->name;
    LoadXString(false);
    
    varMaterialTechniquePtr = varMaterialTechniqueSet->techniques;
    LoadPtrArray_MaterialTechnique(false, 71);
    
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






using namespace T5Xenon;

Loader_menuDef_t::Loader_menuDef_t(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetMenu::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varmenuDef_t = nullptr;
    varmenuDef_tPtr = nullptr;
    
    varwindowDef_t = nullptr;
    varGenericEventHandler = nullptr;
    varGenericEventScript = nullptr;
    varScriptCondition = nullptr;
    varExpressionStatement = nullptr;
    varexpressionRpn = nullptr;
    varexpressionRpnDataUnion = nullptr;
    varOperand = nullptr;
    varoperandInternalDataUnion = nullptr;
    varItemKeyHandler = nullptr;
    varitemDef_s = nullptr;
    varitemDefData_t = nullptr;
    vartextDef_s = nullptr;
    vartextExp_s = nullptr;
    vartextDefData_t = nullptr;
    varfocusItemDef_s = nullptr;
    varfocusDefData_t = nullptr;
    varlistBoxDef_s = nullptr;
    varMenuRow = nullptr;
    varMenuCell = nullptr;
    varmultiDef_s = nullptr;
    varenumDvarDef_s = nullptr;
    varimageDef_s = nullptr;
    varownerDrawDef_s = nullptr;
    varrectData_s = nullptr;
    varUIAnimInfo = nullptr;
    varanimParamsDef_t = nullptr;
    varitemDef_sPtr = nullptr;
    varanimParamsDef_tPtr = nullptr;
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
            *varitemDef_sPtr = m_stream.Alloc<itemDef_s>(8, &(*varitemDef_sPtr), "itemDef_s");
            varitemDef_s = *varitemDef_sPtr;
            Load_itemDef_s(true);
        }
        
        var++;
    }
}

void Loader_menuDef_t::LoadPtrArray_animParamsDef_t(const bool atStreamStart, const size_t count)
{
    assert(varanimParamsDef_tPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<animParamsDef_t*>(varanimParamsDef_tPtr, "animParamsDef_t*", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varanimParamsDef_tPtr[index]);
        }
    }
    
    animParamsDef_t** var = varanimParamsDef_tPtr;
    for (size_t index = 0; index < count; index++)
    {
        varanimParamsDef_tPtr = var;
        if (*varanimParamsDef_tPtr)
        {
            *varanimParamsDef_tPtr = m_stream.Alloc<animParamsDef_t>(4, &(*varanimParamsDef_tPtr), "animParamsDef_t");
            varanimParamsDef_t = *varanimParamsDef_tPtr;
            Load_animParamsDef_t(true);
        }
        
        var++;
    }
}

void Loader_menuDef_t::LoadArray_expressionRpn(const bool atStreamStart, const size_t count)
{
    assert(varexpressionRpn != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<expressionRpn>(varexpressionRpn, "expressionRpn", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varexpressionRpn[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varexpressionRpn;
    for (size_t index = 0; index < count; index++)
    {
        varexpressionRpn = var;
        Load_expressionRpn(false);
        var++;
    }
}

void Loader_menuDef_t::LoadArray_MenuRow(const bool atStreamStart, const size_t count)
{
    assert(varMenuRow != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MenuRow>(varMenuRow, "MenuRow", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMenuRow[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varMenuRow;
    for (size_t index = 0; index < count; index++)
    {
        varMenuRow = var;
        Load_MenuRow(false);
        var++;
    }
}

void Loader_menuDef_t::LoadArray_MenuCell(const bool atStreamStart, const size_t count)
{
    assert(varMenuCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MenuCell>(varMenuCell, "MenuCell", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varMenuCell[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varMenuCell;
    for (size_t index = 0; index < count; index++)
    {
        varMenuCell = var;
        Load_MenuCell(false);
        var++;
    }
}

void Loader_menuDef_t::Load_windowDef_t(const bool atStreamStart)
{
    assert(varwindowDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<windowDef_t>(varwindowDef_t, "windowDef_t"); // Size: 176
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

void Loader_menuDef_t::Load_GenericEventHandler(const bool atStreamStart)
{
    assert(varGenericEventHandler != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GenericEventHandler>(varGenericEventHandler, "GenericEventHandler"); // Size: 12
        EndianSwap(*varGenericEventHandler, EndianOperation::Decode);
    }
    
    varXString = &varGenericEventHandler->name;
    LoadXString(false);
    
    if (varGenericEventHandler->eventScript)
    {
        varGenericEventHandler->eventScript = m_stream.Alloc<GenericEventScript>(4, &(varGenericEventHandler->eventScript), "GenericEventScript");
        varGenericEventScript = varGenericEventHandler->eventScript;
        Load_GenericEventScript(true);
    }
    
    if (varGenericEventHandler->next)
    {
        varGenericEventHandler->next = m_stream.Alloc<GenericEventHandler>(4, &(varGenericEventHandler->next), "GenericEventHandler");
        varGenericEventHandler = varGenericEventHandler->next;
        Load_GenericEventHandler(true);
    }
}

void Loader_menuDef_t::Load_GenericEventScript(const bool atStreamStart)
{
    assert(varGenericEventScript != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GenericEventScript>(varGenericEventScript, "GenericEventScript"); // Size: 44
        EndianSwap(*varGenericEventScript, EndianOperation::Decode);
    }
    
    if (varGenericEventScript->prerequisites)
    {
        varGenericEventScript->prerequisites = m_stream.Alloc<ScriptCondition>(4, &(varGenericEventScript->prerequisites), "ScriptCondition");
        varScriptCondition = varGenericEventScript->prerequisites;
        Load_ScriptCondition(true);
    }
    
    varExpressionStatement = &varGenericEventScript->condition;
    Load_ExpressionStatement(false);
    
    varXString = &varGenericEventScript->action;
    LoadXString(false);
    
    if (varGenericEventScript->next)
    {
        varGenericEventScript->next = m_stream.Alloc<GenericEventScript>(4, &(varGenericEventScript->next), "GenericEventScript");
        varGenericEventScript = varGenericEventScript->next;
        Load_GenericEventScript(true);
    }
}

void Loader_menuDef_t::Load_ScriptCondition(const bool atStreamStart)
{
    assert(varScriptCondition != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ScriptCondition>(varScriptCondition, "ScriptCondition"); // Size: 16
        EndianSwap(*varScriptCondition, EndianOperation::Decode);
    }
    
    if (varScriptCondition->next)
    {
        varScriptCondition->next = m_stream.Alloc<ScriptCondition>(4, &(varScriptCondition->next), "ScriptCondition");
        varScriptCondition = varScriptCondition->next;
        Load_ScriptCondition(true);
    }
}

void Loader_menuDef_t::Load_ExpressionStatement(const bool atStreamStart)
{
    assert(varExpressionStatement != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ExpressionStatement>(varExpressionStatement, "ExpressionStatement"); // Size: 16
        EndianSwap(*varExpressionStatement, EndianOperation::Decode);
    }
    
    varXString = const_cast<const char**>(&varExpressionStatement->filename);
    LoadXString(false);
    
    if (varExpressionStatement->rpn)
    {
        const auto zonePtrType = GetZonePointerType(varExpressionStatement->rpn);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varExpressionStatement->rpn = m_stream.Alloc<expressionRpn>(4, &(varExpressionStatement->rpn), "expressionRpn");
            const auto arrayPointerCount = static_cast<size_t>(varExpressionStatement->numRpn);
            varexpressionRpn = varExpressionStatement->rpn;
            LoadArray_expressionRpn(true, arrayPointerCount);
        }
        else
        {
            varExpressionStatement->rpn = m_stream.ConvertOffsetToPointerNative(varExpressionStatement->rpn);
        }
    }
}

void Loader_menuDef_t::Load_expressionRpn(const bool atStreamStart)
{
    assert(varexpressionRpn != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<expressionRpn>(varexpressionRpn, "expressionRpn"); // Size: 12
        EndianSwap(*varexpressionRpn, EndianOperation::Decode);
    }
    
    varexpressionRpnDataUnion = &varexpressionRpn->data;
    Load_expressionRpnDataUnion(false);
}

void Loader_menuDef_t::Load_expressionRpnDataUnion(const bool atStreamStart)
{
    assert(varexpressionRpnDataUnion != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<expressionRpnDataUnion>(varexpressionRpnDataUnion, "expressionRpnDataUnion"); // Size: 8
        EndianSwap(*varexpressionRpnDataUnion, EndianOperation::Decode);
    }
    
    if (varexpressionRpn->type == RPN_CONSTANT)
    {
        varOperand = &varexpressionRpnDataUnion->constant;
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
        varXString = &varoperandInternalDataUnion->string;
        LoadXString(false);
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
    
    if (varItemKeyHandler->keyScript)
    {
        varItemKeyHandler->keyScript = m_stream.Alloc<GenericEventScript>(4, &(varItemKeyHandler->keyScript), "GenericEventScript");
        varGenericEventScript = varItemKeyHandler->keyScript;
        Load_GenericEventScript(true);
    }
    
    if (varItemKeyHandler->next)
    {
        varItemKeyHandler->next = m_stream.Alloc<ItemKeyHandler>(4, &(varItemKeyHandler->next), "ItemKeyHandler");
        varItemKeyHandler = varItemKeyHandler->next;
        Load_ItemKeyHandler(true);
    }
}

void Loader_menuDef_t::Load_itemDef_s(const bool atStreamStart)
{
    assert(varitemDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<itemDef_s>(varitemDef_s, "itemDef_s"); // Size: 280
        EndianSwap(*varitemDef_s, EndianOperation::Decode);
    }
    
    varwindowDef_t = &varitemDef_s->window;
    Load_windowDef_t(false);
    
    varXString = &varitemDef_s->dvar;
    LoadXString(false);
    
    varXString = &varitemDef_s->dvarTest;
    LoadXString(false);
    
    varXString = &varitemDef_s->enableDvar;
    LoadXString(false);
    
    varitemDefData_t = &varitemDef_s->typeData;
    Load_itemDefData_t(false);
    
    if (varitemDef_s->rectExpData)
    {
        varitemDef_s->rectExpData = m_stream.Alloc<rectData_s>(4, &(varitemDef_s->rectExpData), "rectData_s");
        varrectData_s = varitemDef_s->rectExpData;
        Load_rectData_s(true);
    }
    
    varExpressionStatement = &varitemDef_s->visibleExp;
    Load_ExpressionStatement(false);
    
    varExpressionStatement = &varitemDef_s->forecolorAExp;
    Load_ExpressionStatement(false);
    
    if (varitemDef_s->onEvent)
    {
        varitemDef_s->onEvent = m_stream.Alloc<GenericEventHandler>(4, &(varitemDef_s->onEvent), "GenericEventHandler");
        varGenericEventHandler = varitemDef_s->onEvent;
        Load_GenericEventHandler(true);
    }
    
    if (varitemDef_s->animInfo)
    {
        varitemDef_s->animInfo = m_stream.Alloc<UIAnimInfo>(4, &(varitemDef_s->animInfo), "UIAnimInfo");
        varUIAnimInfo = varitemDef_s->animInfo;
        Load_UIAnimInfo(true);
    }
}

void Loader_menuDef_t::Load_itemDefData_t(const bool atStreamStart)
{
    assert(varitemDefData_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<itemDefData_t>(varitemDefData_t, "itemDefData_t"); // Size: 4
        EndianSwap(*varitemDefData_t, EndianOperation::Decode);
    }
    
    if (varitemDef_s->type == ITEM_TYPE_TEXT || varitemDef_s->type == ITEM_TYPE_BUTTON || varitemDef_s->type == ITEM_TYPE_LISTBOX || varitemDef_s->type == ITEM_TYPE_EDITFIELD || varitemDef_s->type == ITEM_TYPE_NUMERICFIELD || varitemDef_s->type == ITEM_TYPE_SLIDER || varitemDef_s->type == ITEM_TYPE_YESNO || varitemDef_s->type == ITEM_TYPE_MULTI || varitemDef_s->type == ITEM_TYPE_DVARENUM || varitemDef_s->type == ITEM_TYPE_BIND || varitemDef_s->type == ITEM_TYPE_VALIDFILEFIELD || varitemDef_s->type == ITEM_TYPE_UPREDITFIELD || varitemDef_s->type == ITEM_TYPE_GAME_MESSAGE_WINDOW || varitemDef_s->type == ITEM_TYPE_BIND2 || varitemDef_s->type == ITEM_TYPE_OWNERDRAW_TEXT || varitemDef_s->type == ITEM_TYPE_OD_TEXT_BUTTON || varitemDef_s->type == ITEM_TYPE_ALPHANUMERICFIELD)
    {
        if (varitemDefData_t->textDef)
        {
            varitemDefData_t->textDef = m_stream.Alloc<textDef_s>(4, &(varitemDefData_t->textDef), "textDef_s");
            vartextDef_s = varitemDefData_t->textDef;
            Load_textDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_IMAGE)
    {
        if (varitemDefData_t->imageDef)
        {
            varitemDefData_t->imageDef = m_stream.Alloc<imageDef_s>(4, &(varitemDefData_t->imageDef), "imageDef_s");
            varimageDef_s = varitemDefData_t->imageDef;
            Load_imageDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_OD_BUTTON || varitemDef_s->type == ITEM_TYPE_BUTTON_NO_TEXT)
    {
        if (varitemDefData_t->blankButtonDef)
        {
            varitemDefData_t->blankButtonDef = m_stream.Alloc<focusItemDef_s>(4, &(varitemDefData_t->blankButtonDef), "focusItemDef_s");
            varfocusItemDef_s = varitemDefData_t->blankButtonDef;
            Load_focusItemDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_OWNERDRAW)
    {
        if (varitemDefData_t->ownerDrawDef)
        {
            varitemDefData_t->ownerDrawDef = m_stream.Alloc<ownerDrawDef_s>(4, &(varitemDefData_t->ownerDrawDef), "ownerDrawDef_s");
            varownerDrawDef_s = varitemDefData_t->ownerDrawDef;
            Load_ownerDrawDef_s(true);
        }
    }
}

void Loader_menuDef_t::Load_textDef_s(const bool atStreamStart)
{
    assert(vartextDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<textDef_s>(vartextDef_s, "textDef_s"); // Size: 140
        EndianSwap(*vartextDef_s, EndianOperation::Decode);
    }
    
    varXString = &vartextDef_s->text;
    LoadXString(false);
    
    if (vartextDef_s->textExpData)
    {
        vartextDef_s->textExpData = m_stream.Alloc<textExp_s>(4, &(vartextDef_s->textExpData), "textExp_s");
        vartextExp_s = vartextDef_s->textExpData;
        Load_textExp_s(true);
    }
    
    vartextDefData_t = &vartextDef_s->textTypeData;
    Load_textDefData_t(false);
}

void Loader_menuDef_t::Load_textExp_s(const bool atStreamStart)
{
    assert(vartextExp_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<textExp_s>(vartextExp_s, "textExp_s"); // Size: 16
        EndianSwap(*vartextExp_s, EndianOperation::Decode);
    }
    
    varExpressionStatement = &vartextExp_s->textExp;
    Load_ExpressionStatement(false);
}

void Loader_menuDef_t::Load_textDefData_t(const bool atStreamStart)
{
    assert(vartextDefData_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<textDefData_t>(vartextDefData_t, "textDefData_t"); // Size: 4
        EndianSwap(*vartextDefData_t, EndianOperation::Decode);
    }
    
    if (varitemDef_s->type == ITEM_TYPE_BUTTON || varitemDef_s->type == ITEM_TYPE_LISTBOX || varitemDef_s->type == ITEM_TYPE_EDITFIELD || varitemDef_s->type == ITEM_TYPE_NUMERICFIELD || varitemDef_s->type == ITEM_TYPE_SLIDER || varitemDef_s->type == ITEM_TYPE_YESNO || varitemDef_s->type == ITEM_TYPE_MULTI || varitemDef_s->type == ITEM_TYPE_DVARENUM || varitemDef_s->type == ITEM_TYPE_BIND || varitemDef_s->type == ITEM_TYPE_VALIDFILEFIELD || varitemDef_s->type == ITEM_TYPE_UPREDITFIELD || varitemDef_s->type == ITEM_TYPE_BIND2 || varitemDef_s->type == ITEM_TYPE_OD_TEXT_BUTTON || varitemDef_s->type == ITEM_TYPE_BUTTON_NO_TEXT || varitemDef_s->type == ITEM_TYPE_ALPHANUMERICFIELD || varitemDef_s->type == ITEM_TYPE_DECIMALFIELD)
    {
        if (vartextDefData_t->focusItemDef)
        {
            vartextDefData_t->focusItemDef = m_stream.Alloc<focusItemDef_s>(4, &(vartextDefData_t->focusItemDef), "focusItemDef_s");
            varfocusItemDef_s = vartextDefData_t->focusItemDef;
            Load_focusItemDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_GAME_MESSAGE_WINDOW)
    {
        if (vartextDefData_t->gameMsgDef)
        {
            vartextDefData_t->gameMsgDef = m_stream.Alloc<gameMsgDef_s>(4, &(vartextDefData_t->gameMsgDef), "gameMsgDef_s");
            m_stream.Load<gameMsgDef_s>(vartextDefData_t->gameMsgDef, "gameMsgDef_s");
            EndianSwap(*vartextDefData_t->gameMsgDef, EndianOperation::Decode);
        }
    }
}

void Loader_menuDef_t::Load_focusItemDef_s(const bool atStreamStart)
{
    assert(varfocusItemDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<focusItemDef_s>(varfocusItemDef_s, "focusItemDef_s"); // Size: 8
        EndianSwap(*varfocusItemDef_s, EndianOperation::Decode);
    }
    
    if (varfocusItemDef_s->onKey)
    {
        varfocusItemDef_s->onKey = m_stream.Alloc<ItemKeyHandler>(4, &(varfocusItemDef_s->onKey), "ItemKeyHandler");
        varItemKeyHandler = varfocusItemDef_s->onKey;
        Load_ItemKeyHandler(true);
    }
    
    varfocusDefData_t = &varfocusItemDef_s->focusTypeData;
    Load_focusDefData_t(false);
}

void Loader_menuDef_t::Load_focusDefData_t(const bool atStreamStart)
{
    assert(varfocusDefData_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<focusDefData_t>(varfocusDefData_t, "focusDefData_t"); // Size: 4
        EndianSwap(*varfocusDefData_t, EndianOperation::Decode);
    }
    
    if (varitemDef_s->type == ITEM_TYPE_LISTBOX)
    {
        if (varfocusDefData_t->listBox)
        {
            varfocusDefData_t->listBox = m_stream.Alloc<listBoxDef_s>(4, &(varfocusDefData_t->listBox), "listBoxDef_s");
            varlistBoxDef_s = varfocusDefData_t->listBox;
            Load_listBoxDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_MULTI)
    {
        if (varfocusDefData_t->multi)
        {
            varfocusDefData_t->multi = m_stream.Alloc<multiDef_s>(4, &(varfocusDefData_t->multi), "multiDef_s");
            varmultiDef_s = varfocusDefData_t->multi;
            Load_multiDef_s(true);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_EDITFIELD || varitemDef_s->type == ITEM_TYPE_NUMERICFIELD || varitemDef_s->type == ITEM_TYPE_SLIDER || varitemDef_s->type == ITEM_TYPE_YESNO || varitemDef_s->type == ITEM_TYPE_BIND || varitemDef_s->type == ITEM_TYPE_VALIDFILEFIELD || varitemDef_s->type == ITEM_TYPE_UPREDITFIELD || varitemDef_s->type == ITEM_TYPE_BIND2 || varitemDef_s->type == ITEM_TYPE_ALPHANUMERICFIELD || varitemDef_s->type == ITEM_TYPE_DECIMALFIELD)
    {
        if (varfocusDefData_t->editField)
        {
            varfocusDefData_t->editField = m_stream.Alloc<editFieldDef_s>(4, &(varfocusDefData_t->editField), "editFieldDef_s");
            m_stream.Load<editFieldDef_s>(varfocusDefData_t->editField, "editFieldDef_s");
            EndianSwap(*varfocusDefData_t->editField, EndianOperation::Decode);
        }
    }
    else if (varitemDef_s->type == ITEM_TYPE_DVARENUM)
    {
        if (varfocusDefData_t->enumDvar)
        {
            varfocusDefData_t->enumDvar = m_stream.Alloc<enumDvarDef_s>(4, &(varfocusDefData_t->enumDvar), "enumDvarDef_s");
            varenumDvarDef_s = varfocusDefData_t->enumDvar;
            Load_enumDvarDef_s(true);
        }
    }
}

void Loader_menuDef_t::Load_listBoxDef_s(const bool atStreamStart)
{
    assert(varlistBoxDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<listBoxDef_s>(varlistBoxDef_s, "listBoxDef_s"); // Size: 700
        EndianSwap(*varlistBoxDef_s, EndianOperation::Decode);
    }
    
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
    
    if (varlistBoxDef_s->rows)
    {
        varlistBoxDef_s->rows = m_stream.Alloc<MenuRow>(4, &(varlistBoxDef_s->rows), "MenuRow");
        const auto arrayPointerCount = static_cast<size_t>(varlistBoxDef_s->maxRows);
        varMenuRow = varlistBoxDef_s->rows;
        LoadArray_MenuRow(true, arrayPointerCount);
    }
}

void Loader_menuDef_t::Load_MenuRow(const bool atStreamStart)
{
    assert(varMenuRow != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MenuRow>(varMenuRow, "MenuRow"); // Size: 24
        EndianSwap(*varMenuRow, EndianOperation::Decode);
    }
    
    if (varMenuRow->cells)
    {
        varMenuRow->cells = m_stream.Alloc<MenuCell>(4, &(varMenuRow->cells), "MenuCell");
        const auto arrayPointerCount = static_cast<size_t>(varlistBoxDef_s->numColumns);
        varMenuCell = varMenuRow->cells;
        LoadArray_MenuCell(true, arrayPointerCount);
    }
    
    if (varMenuRow->eventName)
    {
        varMenuRow->eventName = m_stream.Alloc<char>(1, &(varMenuRow->eventName), "char");
        const auto arrayPointerCount = static_cast<size_t>(32);
        m_stream.Load<char>(varMenuRow->eventName, "char", arrayPointerCount);
    }
    
    if (varMenuRow->onFocusEventName)
    {
        varMenuRow->onFocusEventName = m_stream.Alloc<char>(1, &(varMenuRow->onFocusEventName), "char");
        const auto arrayPointerCount = static_cast<size_t>(32);
        m_stream.Load<char>(varMenuRow->onFocusEventName, "char", arrayPointerCount);
    }
}

void Loader_menuDef_t::Load_MenuCell(const bool atStreamStart)
{
    assert(varMenuCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MenuCell>(varMenuCell, "MenuCell"); // Size: 12
        EndianSwap(*varMenuCell, EndianOperation::Decode);
    }
    
    if (varMenuCell->stringValue)
    {
        varMenuCell->stringValue = m_stream.Alloc<char>(1, &(varMenuCell->stringValue), "char");
        const auto arrayPointerCount = static_cast<size_t>(varMenuCell->maxChars);
        m_stream.Load<char>(varMenuCell->stringValue, "char", arrayPointerCount);
    }
}

void Loader_menuDef_t::Load_multiDef_s(const bool atStreamStart)
{
    assert(varmultiDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<multiDef_s>(varmultiDef_s, "multiDef_s"); // Size: 396
        EndianSwap(*varmultiDef_s, EndianOperation::Decode);
    }
    
    varXString = varmultiDef_s->dvarList;
    LoadXStringArray(false, 32);
    
    varXString = varmultiDef_s->dvarStr;
    LoadXStringArray(false, 32);
}

void Loader_menuDef_t::Load_enumDvarDef_s(const bool atStreamStart)
{
    assert(varenumDvarDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<enumDvarDef_s>(varenumDvarDef_s, "enumDvarDef_s"); // Size: 4
        EndianSwap(*varenumDvarDef_s, EndianOperation::Decode);
    }
    
    varXString = &varenumDvarDef_s->enumDvarName;
    LoadXString(false);
}

void Loader_menuDef_t::Load_imageDef_s(const bool atStreamStart)
{
    assert(varimageDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<imageDef_s>(varimageDef_s, "imageDef_s"); // Size: 16
        EndianSwap(*varimageDef_s, EndianOperation::Decode);
    }
    
    varExpressionStatement = &varimageDef_s->materialExp;
    Load_ExpressionStatement(false);
}

void Loader_menuDef_t::Load_ownerDrawDef_s(const bool atStreamStart)
{
    assert(varownerDrawDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<ownerDrawDef_s>(varownerDrawDef_s, "ownerDrawDef_s"); // Size: 16
        EndianSwap(*varownerDrawDef_s, EndianOperation::Decode);
    }
    
    varExpressionStatement = &varownerDrawDef_s->dataExp;
    Load_ExpressionStatement(false);
}

void Loader_menuDef_t::Load_rectData_s(const bool atStreamStart)
{
    assert(varrectData_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<rectData_s>(varrectData_s, "rectData_s"); // Size: 64
        EndianSwap(*varrectData_s, EndianOperation::Decode);
    }
    
    varExpressionStatement = &varrectData_s->rectXExp;
    Load_ExpressionStatement(false);
    
    varExpressionStatement = &varrectData_s->rectYExp;
    Load_ExpressionStatement(false);
    
    varExpressionStatement = &varrectData_s->rectWExp;
    Load_ExpressionStatement(false);
    
    varExpressionStatement = &varrectData_s->rectHExp;
    Load_ExpressionStatement(false);
}

void Loader_menuDef_t::Load_UIAnimInfo(const bool atStreamStart)
{
    assert(varUIAnimInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<UIAnimInfo>(varUIAnimInfo, "UIAnimInfo"); // Size: 236
        EndianSwap(*varUIAnimInfo, EndianOperation::Decode);
    }
    
    if (varUIAnimInfo->animStates)
    {
        varUIAnimInfo->animStates = m_stream.Alloc<animParamsDef_t*>(4, &(varUIAnimInfo->animStates), "animParamsDef_t*");
        varanimParamsDef_tPtr = varUIAnimInfo->animStates;
        LoadPtrArray_animParamsDef_t(true, varUIAnimInfo->animStateCount);
    }
}

void Loader_menuDef_t::Load_animParamsDef_t(const bool atStreamStart)
{
    assert(varanimParamsDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<animParamsDef_t>(varanimParamsDef_t, "animParamsDef_t"); // Size: 108
        EndianSwap(*varanimParamsDef_t, EndianOperation::Decode);
    }
    
    varXString = &varanimParamsDef_t->name;
    LoadXString(false);
    
    if (varanimParamsDef_t->onEvent)
    {
        varanimParamsDef_t->onEvent = m_stream.Alloc<GenericEventHandler>(4, &(varanimParamsDef_t->onEvent), "GenericEventHandler");
        varGenericEventHandler = varanimParamsDef_t->onEvent;
        Load_GenericEventHandler(true);
    }
}

void Loader_menuDef_t::Load_menuDef_t(const bool atStreamStart)
{
    assert(varmenuDef_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<menuDef_t>(varmenuDef_t, "menuDef_t"); // Size: 424
        EndianSwap(*varmenuDef_t, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varwindowDef_t = &varmenuDef_t->window;
    Load_windowDef_t(false);
    
    varXString = &varmenuDef_t->font;
    LoadXString(false);
    
    if (varmenuDef_t->onEvent)
    {
        varmenuDef_t->onEvent = m_stream.Alloc<GenericEventHandler>(4, &(varmenuDef_t->onEvent), "GenericEventHandler");
        varGenericEventHandler = varmenuDef_t->onEvent;
        Load_GenericEventHandler(true);
    }
    
    if (varmenuDef_t->onKey)
    {
        varmenuDef_t->onKey = m_stream.Alloc<ItemKeyHandler>(4, &(varmenuDef_t->onKey), "ItemKeyHandler");
        varItemKeyHandler = varmenuDef_t->onKey;
        Load_ItemKeyHandler(true);
    }
    
    varExpressionStatement = &varmenuDef_t->visibleExp;
    Load_ExpressionStatement(false);
    
    varXString = &varmenuDef_t->allowedBinding;
    LoadXString(false);
    
    varXString = &varmenuDef_t->soundName;
    LoadXString(false);
    
    varExpressionStatement = &varmenuDef_t->rectXExp;
    Load_ExpressionStatement(false);
    
    varExpressionStatement = &varmenuDef_t->rectYExp;
    Load_ExpressionStatement(false);
    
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
            *varmenuDef_tPtr = m_stream.Alloc<menuDef_t>(8, &(*varmenuDef_tPtr), "menuDef_t");
            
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






using namespace T5Xenon;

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












using namespace T5Xenon;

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
        m_stream.Load<PackIndex>(varPackIndex, "PackIndex"); // Size: 12
        EndianSwap(*varPackIndex, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varPackIndex->name;
    LoadXString(false);
    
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






using namespace T5Xenon;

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
        m_stream.Load<PhysConstraint>(varPhysConstraint, "PhysConstraint"); // Size: 168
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
        m_stream.Load<PhysConstraints>(varPhysConstraints, "PhysConstraints"); // Size: 2696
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












using namespace T5Xenon;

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
        m_stream.Load<PhysPreset>(varPhysPreset, "PhysPreset"); // Size: 84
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












using namespace T5Xenon;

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












using namespace T5Xenon;

Loader_SndBank::Loader_SndBank(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetSoundBank::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varSndBank = nullptr;
    varSndBankPtr = nullptr;
    
    varsnd_alias_list_t = nullptr;
    varsnd_alias_t = nullptr;
    varSoundFile = nullptr;
    varSoundFileRef = nullptr;
    varLoadedSound = nullptr;
    varsnd_asset = nullptr;
    varStreamedSound = nullptr;
    varPrimedSound = nullptr;
}

XAssetInfo<SndBank>* Loader_SndBank::Load(SndBank** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varSndBankPtr = pAsset;
    LoadPtr_SndBank(false);
    

    
    return m_asset_info;
}

void Loader_SndBank::LoadArray_snd_alias_list_t(const bool atStreamStart, const size_t count)
{
    assert(varsnd_alias_list_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_list_t>(varsnd_alias_list_t, "snd_alias_list_t", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varsnd_alias_list_t[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varsnd_alias_list_t;
    for (size_t index = 0; index < count; index++)
    {
        varsnd_alias_list_t = var;
        Load_snd_alias_list_t(false);
        var++;
    }
}

void Loader_SndBank::LoadArray_snd_alias_t(const bool atStreamStart, const size_t count)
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

void Loader_SndBank::Load_snd_alias_list_t(const bool atStreamStart)
{
    assert(varsnd_alias_list_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_list_t>(varsnd_alias_list_t, "snd_alias_list_t"); // Size: 20
        EndianSwap(*varsnd_alias_list_t, EndianOperation::Decode);
    }
    
    varXString = &varsnd_alias_list_t->name;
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
}

void Loader_SndBank::Load_snd_alias_t(const bool atStreamStart)
{
    assert(varsnd_alias_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_alias_t>(varsnd_alias_t, "snd_alias_t"); // Size: 84
        EndianSwap(*varsnd_alias_t, EndianOperation::Decode);
    }
    
    varXString = &varsnd_alias_t->name;
    LoadXString(false);
    
    varXString = &varsnd_alias_t->subtitle;
    LoadXString(false);
    
    varXString = &varsnd_alias_t->secondaryname;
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

void Loader_SndBank::Load_SoundFile(const bool atStreamStart)
{
    assert(varSoundFile != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFile>(varSoundFile, "SoundFile"); // Size: 8
        EndianSwap(*varSoundFile, EndianOperation::Decode);
    }
    
    varSoundFileRef = &varSoundFile->u;
    Load_SoundFileRef(false);
}

void Loader_SndBank::Load_SoundFileRef(const bool atStreamStart)
{
    assert(varSoundFileRef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFileRef>(varSoundFileRef, "SoundFileRef"); // Size: 4
        EndianSwap(*varSoundFileRef, EndianOperation::Decode);
    }
    
    if (varSoundFile->type == SAT_LOADED)
    {
        if (varSoundFileRef->loadSnd)
        {
            const auto zonePtrType = GetZonePointerType(varSoundFileRef->loadSnd);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varSoundFileRef->loadSnd = m_stream.Alloc<LoadedSound>(4, &(varSoundFileRef->loadSnd), "LoadedSound");
                varLoadedSound = varSoundFileRef->loadSnd;
                Load_LoadedSound(true);
            }
            else
            {
                varSoundFileRef->loadSnd = m_stream.ConvertOffsetToPointerNative(varSoundFileRef->loadSnd);
            }
        }
    }
    else
    {
        if (varSoundFileRef->streamSnd)
        {
            const auto zonePtrType = GetZonePointerType(varSoundFileRef->streamSnd);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varSoundFileRef->streamSnd = m_stream.Alloc<StreamedSound>(4, &(varSoundFileRef->streamSnd), "StreamedSound");
                varStreamedSound = varSoundFileRef->streamSnd;
                Load_StreamedSound(true);
            }
            else
            {
                varSoundFileRef->streamSnd = m_stream.ConvertOffsetToPointerNative(varSoundFileRef->streamSnd);
            }
        }
    }
}

void Loader_SndBank::Load_LoadedSound(const bool atStreamStart)
{
    assert(varLoadedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<LoadedSound>(varLoadedSound, "LoadedSound"); // Size: 60
        EndianSwap(*varLoadedSound, EndianOperation::Decode);
    }
    
    varXString = &varLoadedSound->name;
    LoadXString(false);
    
    varsnd_asset = &varLoadedSound->sound;
    Load_snd_asset(false);
}

void Loader_SndBank::Load_snd_asset(const bool atStreamStart)
{
    assert(varsnd_asset != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_asset>(varsnd_asset, "snd_asset"); // Size: 56
        EndianSwap(*varsnd_asset, EndianOperation::Decode);
    }
    
    if (varsnd_asset->seek_table)
    {
        varsnd_asset->seek_table = m_stream.Alloc<unsigned int>(4, &(varsnd_asset->seek_table), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varsnd_asset->seek_table_count);
        m_stream.Load<unsigned int>(varsnd_asset->seek_table, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varsnd_asset->seek_table[index]);
        }
    }
    
    m_stream.PushBlock(XFILE_BLOCK_PHYSICAL);
    if (varsnd_asset->data)
    {
        varsnd_asset->data = m_stream.Alloc<snd_align_char>(2048, &(varsnd_asset->data), "snd_align_char");
        const auto arrayPointerCount = static_cast<size_t>(varsnd_asset->data_size);
        m_stream.Load<snd_align_char>(varsnd_asset->data, "snd_align_char", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_SndBank::Load_StreamedSound(const bool atStreamStart)
{
    assert(varStreamedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StreamedSound>(varStreamedSound, "StreamedSound"); // Size: 24
        EndianSwap(*varStreamedSound, EndianOperation::Decode);
    }
    
    varXString = const_cast<const char**>(&varStreamedSound->filename);
    LoadXString(false);
    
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

void Loader_SndBank::Load_PrimedSound(const bool atStreamStart)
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
        varPrimedSound->buffer = m_stream.Alloc<char_align_2048>(2048, &(varPrimedSound->buffer), "char_align_2048");
        const auto arrayPointerCount = static_cast<size_t>(varPrimedSound->size);
        m_stream.Load<char_align_2048>(varPrimedSound->buffer, "char_align_2048", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_SndBank::Load_SndBank(const bool atStreamStart)
{
    assert(varSndBank != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndBank>(varSndBank, "SndBank"); // Size: 40
        EndianSwap(*varSndBank, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varSndBank->name;
    LoadXString(false);
    
    if (varSndBank->alias)
    {
        varSndBank->alias = m_stream.Alloc<snd_alias_list_t>(4, &(varSndBank->alias), "snd_alias_list_t");
        const auto arrayPointerCount = static_cast<size_t>(varSndBank->aliasCount);
        varsnd_alias_list_t = varSndBank->alias;
        LoadArray_snd_alias_list_t(true, arrayPointerCount);
    }
    
    if (varSndBank->aliasIndex)
    {
        varSndBank->aliasIndex = m_stream.Alloc<SndIndexEntry>(4, &(varSndBank->aliasIndex), "SndIndexEntry");
        const auto arrayPointerCount = static_cast<size_t>(varSndBank->aliasCount);
        m_stream.Load<SndIndexEntry>(varSndBank->aliasIndex, "SndIndexEntry", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndBank->aliasIndex[index], EndianOperation::Decode);
        }
    }
    
    if (varSndBank->radverbs)
    {
        varSndBank->radverbs = m_stream.Alloc<snd_radverb>(4, &(varSndBank->radverbs), "snd_radverb");
        const auto arrayPointerCount = static_cast<size_t>(varSndBank->radverbCount);
        m_stream.Load<snd_radverb>(varSndBank->radverbs, "snd_radverb", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndBank->radverbs[index], EndianOperation::Decode);
        }
    }
    
    if (varSndBank->snapshots)
    {
        varSndBank->snapshots = m_stream.Alloc<snd_snapshot>(4, &(varSndBank->snapshots), "snd_snapshot");
        const auto arrayPointerCount = static_cast<size_t>(varSndBank->snapshotCount);
        m_stream.Load<snd_snapshot>(varSndBank->snapshots, "snd_snapshot", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndBank->snapshots[index], EndianOperation::Decode);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_SndBank::LoadPtr_SndBank(const bool atStreamStart)
{
    assert(varSndBankPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndBank*>(varSndBankPtr, "SndBank*");
        EndianSwap(*varSndBankPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varSndBankPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varSndBankPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varSndBankPtr = m_stream.Alloc<SndBank>(4, &(*varSndBankPtr), "SndBank");
            
            SndBank** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<SndBank>();
            
            varSndBank = *varSndBankPtr;
            Load_SndBank(true);
            
            LoadAsset_SndBank(varSndBankPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varSndBankPtr;
        }
        else
        {
            *varSndBankPtr = m_stream.ConvertOffsetToAliasNative(*varSndBankPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_SndBank::LoadAsset_SndBank(SndBank** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetSoundBank>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T5Xenon;

Loader_SndDriverGlobals::Loader_SndDriverGlobals(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetSoundDriverGlobals::EnumEntry, zone, stream)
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
        m_stream.Load<SndDriverGlobals>(varSndDriverGlobals, "SndDriverGlobals"); // Size: 52
        EndianSwap(*varSndDriverGlobals, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varSndDriverGlobals->name;
    LoadXString(false);
    
    if (varSndDriverGlobals->groups)
    {
        varSndDriverGlobals->groups = m_stream.Alloc<snd_group>(4, &(varSndDriverGlobals->groups), "snd_group");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->groupCount);
        m_stream.Load<snd_group>(varSndDriverGlobals->groups, "snd_group", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndDriverGlobals->groups[index], EndianOperation::Decode);
        }
    }
    
    if (varSndDriverGlobals->curves)
    {
        varSndDriverGlobals->curves = m_stream.Alloc<snd_curve>(4, &(varSndDriverGlobals->curves), "snd_curve");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->curveCount);
        m_stream.Load<snd_curve>(varSndDriverGlobals->curves, "snd_curve", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndDriverGlobals->curves[index], EndianOperation::Decode);
        }
    }
    
    if (varSndDriverGlobals->pans)
    {
        varSndDriverGlobals->pans = m_stream.Alloc<snd_pan>(4, &(varSndDriverGlobals->pans), "snd_pan");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->panCount);
        m_stream.Load<snd_pan>(varSndDriverGlobals->pans, "snd_pan", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndDriverGlobals->pans[index], EndianOperation::Decode);
        }
    }
    
    if (varSndDriverGlobals->snapshotGroups)
    {
        varSndDriverGlobals->snapshotGroups = m_stream.Alloc<snd_snapshot_group>(4, &(varSndDriverGlobals->snapshotGroups), "snd_snapshot_group");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->snapshotGroupCount);
        m_stream.Load<snd_snapshot_group>(varSndDriverGlobals->snapshotGroups, "snd_snapshot_group", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndDriverGlobals->snapshotGroups[index], EndianOperation::Decode);
        }
    }
    
    if (varSndDriverGlobals->contexts)
    {
        varSndDriverGlobals->contexts = m_stream.Alloc<snd_context>(4, &(varSndDriverGlobals->contexts), "snd_context");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->contextCount);
        m_stream.Load<snd_context>(varSndDriverGlobals->contexts, "snd_context", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndDriverGlobals->contexts[index], EndianOperation::Decode);
        }
    }
    
    if (varSndDriverGlobals->masters)
    {
        varSndDriverGlobals->masters = m_stream.Alloc<snd_master>(4, &(varSndDriverGlobals->masters), "snd_master");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->masterCount);
        m_stream.Load<snd_master>(varSndDriverGlobals->masters, "snd_master", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndDriverGlobals->masters[index], EndianOperation::Decode);
        }
    }
    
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
    
    finish<AssetSoundDriverGlobals>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T5Xenon;

Loader_SndPatch::Loader_SndPatch(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetSoundPatch::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varSndPatch = nullptr;
    varSndPatchPtr = nullptr;
    
    varSoundFile = nullptr;
    varSoundFileRef = nullptr;
    varLoadedSound = nullptr;
    varsnd_asset = nullptr;
    varStreamedSound = nullptr;
    varPrimedSound = nullptr;
}

XAssetInfo<SndPatch>* Loader_SndPatch::Load(SndPatch** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varSndPatchPtr = pAsset;
    LoadPtr_SndPatch(false);
    

    
    return m_asset_info;
}

void Loader_SndPatch::LoadArray_SoundFile(const bool atStreamStart, const size_t count)
{
    assert(varSoundFile != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFile>(varSoundFile, "SoundFile", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varSoundFile[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varSoundFile;
    for (size_t index = 0; index < count; index++)
    {
        varSoundFile = var;
        Load_SoundFile(false);
        var++;
    }
}

void Loader_SndPatch::Load_SoundFile(const bool atStreamStart)
{
    assert(varSoundFile != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFile>(varSoundFile, "SoundFile"); // Size: 8
        EndianSwap(*varSoundFile, EndianOperation::Decode);
    }
    
    varSoundFileRef = &varSoundFile->u;
    Load_SoundFileRef(false);
}

void Loader_SndPatch::Load_SoundFileRef(const bool atStreamStart)
{
    assert(varSoundFileRef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SoundFileRef>(varSoundFileRef, "SoundFileRef"); // Size: 4
        EndianSwap(*varSoundFileRef, EndianOperation::Decode);
    }
    
    if (varSoundFile->type == SAT_LOADED)
    {
        if (varSoundFileRef->loadSnd)
        {
            const auto zonePtrType = GetZonePointerType(varSoundFileRef->loadSnd);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varSoundFileRef->loadSnd = m_stream.Alloc<LoadedSound>(4, &(varSoundFileRef->loadSnd), "LoadedSound");
                varLoadedSound = varSoundFileRef->loadSnd;
                Load_LoadedSound(true);
            }
            else
            {
                varSoundFileRef->loadSnd = m_stream.ConvertOffsetToPointerNative(varSoundFileRef->loadSnd);
            }
        }
    }
    else
    {
        if (varSoundFileRef->streamSnd)
        {
            const auto zonePtrType = GetZonePointerType(varSoundFileRef->streamSnd);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varSoundFileRef->streamSnd = m_stream.Alloc<StreamedSound>(4, &(varSoundFileRef->streamSnd), "StreamedSound");
                varStreamedSound = varSoundFileRef->streamSnd;
                Load_StreamedSound(true);
            }
            else
            {
                varSoundFileRef->streamSnd = m_stream.ConvertOffsetToPointerNative(varSoundFileRef->streamSnd);
            }
        }
    }
}

void Loader_SndPatch::Load_LoadedSound(const bool atStreamStart)
{
    assert(varLoadedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<LoadedSound>(varLoadedSound, "LoadedSound"); // Size: 60
        EndianSwap(*varLoadedSound, EndianOperation::Decode);
    }
    
    varXString = &varLoadedSound->name;
    LoadXString(false);
    
    varsnd_asset = &varLoadedSound->sound;
    Load_snd_asset(false);
}

void Loader_SndPatch::Load_snd_asset(const bool atStreamStart)
{
    assert(varsnd_asset != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<snd_asset>(varsnd_asset, "snd_asset"); // Size: 56
        EndianSwap(*varsnd_asset, EndianOperation::Decode);
    }
    
    if (varsnd_asset->seek_table)
    {
        varsnd_asset->seek_table = m_stream.Alloc<unsigned int>(4, &(varsnd_asset->seek_table), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varsnd_asset->seek_table_count);
        m_stream.Load<unsigned int>(varsnd_asset->seek_table, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varsnd_asset->seek_table[index]);
        }
    }
    
    m_stream.PushBlock(XFILE_BLOCK_PHYSICAL);
    if (varsnd_asset->data)
    {
        varsnd_asset->data = m_stream.Alloc<snd_align_char>(2048, &(varsnd_asset->data), "snd_align_char");
        const auto arrayPointerCount = static_cast<size_t>(varsnd_asset->data_size);
        m_stream.Load<snd_align_char>(varsnd_asset->data, "snd_align_char", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_SndPatch::Load_StreamedSound(const bool atStreamStart)
{
    assert(varStreamedSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StreamedSound>(varStreamedSound, "StreamedSound"); // Size: 24
        EndianSwap(*varStreamedSound, EndianOperation::Decode);
    }
    
    varXString = const_cast<const char**>(&varStreamedSound->filename);
    LoadXString(false);
    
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

void Loader_SndPatch::Load_PrimedSound(const bool atStreamStart)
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
        varPrimedSound->buffer = m_stream.Alloc<char_align_2048>(2048, &(varPrimedSound->buffer), "char_align_2048");
        const auto arrayPointerCount = static_cast<size_t>(varPrimedSound->size);
        m_stream.Load<char_align_2048>(varPrimedSound->buffer, "char_align_2048", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_SndPatch::Load_SndPatch(const bool atStreamStart)
{
    assert(varSndPatch != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndPatch>(varSndPatch, "SndPatch"); // Size: 20
        EndianSwap(*varSndPatch, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varSndPatch->name;
    LoadXString(false);
    
    if (varSndPatch->elements)
    {
        varSndPatch->elements = m_stream.Alloc<unsigned int>(4, &(varSndPatch->elements), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varSndPatch->elementCount);
        m_stream.Load<unsigned int>(varSndPatch->elements, "unsigned int", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varSndPatch->elements[index]);
        }
    }
    
    if (varSndPatch->files)
    {
        const auto zonePtrType = GetZonePointerType(varSndPatch->files);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varSndPatch->files = m_stream.Alloc<SoundFile>(4, &(varSndPatch->files), "SoundFile");
            const auto arrayPointerCount = static_cast<size_t>(varSndPatch->fileCount);
            varSoundFile = varSndPatch->files;
            LoadArray_SoundFile(true, arrayPointerCount);
        }
        else
        {
            varSndPatch->files = m_stream.ConvertOffsetToPointerNative(varSndPatch->files);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_SndPatch::LoadPtr_SndPatch(const bool atStreamStart)
{
    assert(varSndPatchPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndPatch*>(varSndPatchPtr, "SndPatch*");
        EndianSwap(*varSndPatchPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varSndPatchPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varSndPatchPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varSndPatchPtr = m_stream.Alloc<SndPatch>(4, &(*varSndPatchPtr), "SndPatch");
            
            SndPatch** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<SndPatch>();
            
            varSndPatch = *varSndPatchPtr;
            Load_SndPatch(true);
            
            LoadAsset_SndPatch(varSndPatchPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varSndPatchPtr;
        }
        else
        {
            *varSndPatchPtr = m_stream.ConvertOffsetToAliasNative(*varSndPatchPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_SndPatch::LoadAsset_SndPatch(SndPatch** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetSoundPatch>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T5Xenon;

Loader_StringTable::Loader_StringTable(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetStringTable::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varStringTable = nullptr;
    varStringTablePtr = nullptr;
    
    varStringTableCell = nullptr;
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

void Loader_StringTable::LoadArray_StringTableCell(const bool atStreamStart, const size_t count)
{
    assert(varStringTableCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StringTableCell>(varStringTableCell, "StringTableCell", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varStringTableCell[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varStringTableCell;
    for (size_t index = 0; index < count; index++)
    {
        varStringTableCell = var;
        Load_StringTableCell(false);
        var++;
    }
}

void Loader_StringTable::Load_StringTableCell(const bool atStreamStart)
{
    assert(varStringTableCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StringTableCell>(varStringTableCell, "StringTableCell"); // Size: 8
        EndianSwap(*varStringTableCell, EndianOperation::Decode);
    }
    
    varXString = &varStringTableCell->string;
    LoadXString(false);
}

void Loader_StringTable::Load_StringTable(const bool atStreamStart)
{
    assert(varStringTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StringTable>(varStringTable, "StringTable"); // Size: 20
        EndianSwap(*varStringTable, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varStringTable->name;
    LoadXString(false);
    
    if (varStringTable->values)
    {
        varStringTable->values = m_stream.Alloc<StringTableCell>(4, &(varStringTable->values), "StringTableCell");
        const auto arrayPointerCount = static_cast<size_t>(varStringTable->columnCount * varStringTable->rowCount);
        varStringTableCell = varStringTable->values;
        LoadArray_StringTableCell(true, arrayPointerCount);
    }
    
    if (varStringTable->cellIndex)
    {
        varStringTable->cellIndex = m_stream.Alloc<short>(2, &(varStringTable->cellIndex), "short");
        const auto arrayPointerCount = static_cast<size_t>(varStringTable->columnCount * varStringTable->rowCount);
        m_stream.Load<short>(varStringTable->cellIndex, "short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varStringTable->cellIndex[index]);
        }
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
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varStringTablePtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varStringTablePtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varStringTablePtr = m_stream.Alloc<StringTable>(4, &(*varStringTablePtr), "StringTable");
            
            StringTable** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<StringTable>();
            
            varStringTable = *varStringTablePtr;
            Load_StringTable(true);
            
            LoadAsset_StringTable(varStringTablePtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varStringTablePtr;
        }
        else
        {
            *varStringTablePtr = m_stream.ConvertOffsetToAliasNative(*varStringTablePtr);
        }
    }
    
    m_stream.PopBlock();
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












using namespace T5Xenon;

Loader_TextureList::Loader_TextureList(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetTextureList::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varTextureList = nullptr;
    varTextureListPtr = nullptr;
    
}

XAssetInfo<TextureList>* Loader_TextureList::Load(TextureList** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varTextureListPtr = pAsset;
    LoadPtr_TextureList(false);
    

    
    return m_asset_info;
}

void Loader_TextureList::Load_TextureList(const bool atStreamStart)
{
    assert(varTextureList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<TextureList>(varTextureList, "TextureList"); // Size: 8
        EndianSwap(*varTextureList, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    if (varTextureList->elements)
    {
        varTextureList->elements = m_stream.Alloc<TextureListElement>(4, &(varTextureList->elements), "TextureListElement");
        const auto arrayPointerCount = static_cast<size_t>(varTextureList->count);
        m_stream.Load<TextureListElement>(varTextureList->elements, "TextureListElement", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varTextureList->elements[index], EndianOperation::Decode);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_TextureList::LoadPtr_TextureList(const bool atStreamStart)
{
    assert(varTextureListPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<TextureList*>(varTextureListPtr, "TextureList*");
        EndianSwap(*varTextureListPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varTextureListPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varTextureListPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varTextureListPtr = m_stream.Alloc<TextureList>(4, &(*varTextureListPtr), "TextureList");
            
            TextureList** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<TextureList>();
            
            varTextureList = *varTextureListPtr;
            Load_TextureList(true);
            
            LoadAsset_TextureList(varTextureListPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varTextureListPtr;
        }
        else
        {
            *varTextureListPtr = m_stream.ConvertOffsetToAliasNative(*varTextureListPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_TextureList::LoadAsset_TextureList(TextureList** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetTextureList>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:








using namespace T5Xenon;

Loader_WeaponVariantDef::Loader_WeaponVariantDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetWeapon::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varWeaponVariantDef = nullptr;
    varWeaponVariantDefPtr = nullptr;
    
    varWeaponDef = nullptr;
    varflameTable = nullptr;
    varXModelPtr = nullptr;
}

XAssetInfo<WeaponVariantDef>* Loader_WeaponVariantDef::Load(WeaponVariantDef** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varWeaponVariantDefPtr = pAsset;
    LoadPtr_WeaponVariantDef(false);
    

    
    return m_asset_info;
}

void Loader_WeaponVariantDef::LoadPtrArray_XModel(const bool atStreamStart, const size_t count)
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

void Loader_WeaponVariantDef::Load_WeaponDef(const bool atStreamStart)
{
    assert(varWeaponDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<WeaponDef>(varWeaponDef, "WeaponDef"); // Size: 2056
        EndianSwap(*varWeaponDef, EndianOperation::Decode);
    }
    
    varXString = &varWeaponDef->szOverlayName;
    LoadXString(false);
    
    if (varWeaponDef->gunXModel)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->gunXModel);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->gunXModel = m_stream.Alloc<XModel*>(4, &(varWeaponDef->gunXModel), "XModel*");
            varXModelPtr = varWeaponDef->gunXModel;
            LoadPtrArray_XModel(true, 16);
        }
        else
        {
            varWeaponDef->gunXModel = m_stream.ConvertOffsetToPointerNative(varWeaponDef->gunXModel);
        }
    }
    
    if (varWeaponDef->handXModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->handXModel);
    }
    
    varXString = &varWeaponDef->szModeName;
    LoadXString(false);
    
    if (varWeaponDef->notetrackSoundMapKeys)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->notetrackSoundMapKeys);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->notetrackSoundMapKeys = m_stream.Alloc<std::uint16_t>(2, &(varWeaponDef->notetrackSoundMapKeys), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(20);
            m_stream.Load<std::uint16_t>(varWeaponDef->notetrackSoundMapKeys, "std::uint16_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->notetrackSoundMapKeys[index]);
            }
        }
        else
        {
            varWeaponDef->notetrackSoundMapKeys = m_stream.ConvertOffsetToPointerNative(varWeaponDef->notetrackSoundMapKeys);
        }
    }
    
    if (varWeaponDef->notetrackSoundMapValues)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->notetrackSoundMapValues);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->notetrackSoundMapValues = m_stream.Alloc<std::uint16_t>(2, &(varWeaponDef->notetrackSoundMapValues), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(20);
            m_stream.Load<std::uint16_t>(varWeaponDef->notetrackSoundMapValues, "std::uint16_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->notetrackSoundMapValues[index]);
            }
        }
        else
        {
            varWeaponDef->notetrackSoundMapValues = m_stream.ConvertOffsetToPointerNative(varWeaponDef->notetrackSoundMapValues);
        }
    }
    
    varXString = &varWeaponDef->parentWeaponName;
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
    
    varXString = &varWeaponDef->pickupSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->pickupSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->ammoPickupSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->ammoPickupSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->projectileSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->pullbackSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->pullbackSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireLoopSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireLoopSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireLoopEndSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireLoopEndSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireStopSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireStopSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireLastSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->fireLastSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->emptyFireSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->emptyFireSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->crackSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->whizbySound;
    LoadXString(false);
    
    varXString = &varWeaponDef->meleeSwipeSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->meleeSwipeSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->meleeHitSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->meleeMissSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->rechamberSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->rechamberSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadEmptySound;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadEmptySoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadStartSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadStartSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadEndSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadEndSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->rotateLoopSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->rotateLoopSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->deploySound;
    LoadXString(false);
    
    varXString = &varWeaponDef->deploySoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->finishDeploySound;
    LoadXString(false);
    
    varXString = &varWeaponDef->finishDeploySoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->breakdownSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->breakdownSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->finishBreakdownSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->finishBreakdownSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->detonateSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->detonateSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->nightVisionWearSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->nightVisionWearSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->nightVisionRemoveSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->nightVisionRemoveSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->altSwitchSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->altSwitchSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->raiseSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->raiseSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->firstRaiseSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->firstRaiseSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->putawaySound;
    LoadXString(false);
    
    varXString = &varWeaponDef->putawaySoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->overheatSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->overheatSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->adsZoomSound;
    LoadXString(false);
    
    if (varWeaponDef->bounceSound)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->bounceSound);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->bounceSound = m_stream.Alloc<const char*>(4, &(varWeaponDef->bounceSound), "const char*");
            varXString = varWeaponDef->bounceSound;
            LoadXStringArray(true, 31);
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
    
    if (varWeaponDef->worldModel)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->worldModel);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->worldModel = m_stream.Alloc<XModel*>(4, &(varWeaponDef->worldModel), "XModel*");
            varXModelPtr = varWeaponDef->worldModel;
            LoadPtrArray_XModel(true, 16);
        }
        else
        {
            varWeaponDef->worldModel = m_stream.ConvertOffsetToPointerNative(varWeaponDef->worldModel);
        }
    }
    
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
    
    if (varWeaponDef->mountedModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->mountedModel);
    }
    
    if (varWeaponDef->additionalMeleeModel)
    {
        Loader_XModel loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->additionalMeleeModel);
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
    
    varXString = &varWeaponDef->szSharedAmmoCapName;
    LoadXString(false);
    
    varXString = &varWeaponDef->spinLoopSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->spinLoopSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->startSpinSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->startSpinSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->stopSpinSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->stopSpinSoundPlayer;
    LoadXString(false);
    
    varXString = &varWeaponDef->stackSound;
    LoadXString(false);
    
    if (varWeaponDef->killIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->killIcon);
    }
    
    if (varWeaponDef->indicatorIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->indicatorIcon);
    }
    
    varXString = &varWeaponDef->szSpawnedGrenadeWeaponName;
    LoadXString(false);
    
    varXString = &varWeaponDef->szDualWieldWeaponName;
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
    
    if (varWeaponDef->projExplosionEffect2)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projExplosionEffect2);
    }
    
    if (varWeaponDef->projExplosionEffect3)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projExplosionEffect3);
    }
    
    if (varWeaponDef->projExplosionEffect4)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projExplosionEffect4);
    }
    
    if (varWeaponDef->projExplosionEffect5)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projExplosionEffect5);
    }
    
    if (varWeaponDef->projDudEffect)
    {
        Loader_FxEffectDef loader(m_zone, m_stream);
        loader.Load(&varWeaponDef->projDudEffect);
    }
    
    varXString = &varWeaponDef->projExplosionSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->projDudSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->mortarShellSound;
    LoadXString(false);
    
    varXString = &varWeaponDef->tankShellSound;
    LoadXString(false);
    
    if (varWeaponDef->parallelBounce)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->parallelBounce);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->parallelBounce = m_stream.Alloc<float>(4, &(varWeaponDef->parallelBounce), "float");
            const auto arrayPointerCount = static_cast<size_t>(31);
            m_stream.Load<float>(varWeaponDef->parallelBounce, "float", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->parallelBounce[index]);
            }
        }
        else
        {
            varWeaponDef->parallelBounce = m_stream.ConvertOffsetToPointerNative(varWeaponDef->parallelBounce);
        }
    }
    
    if (varWeaponDef->perpendicularBounce)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->perpendicularBounce);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->perpendicularBounce = m_stream.Alloc<float>(4, &(varWeaponDef->perpendicularBounce), "float");
            const auto arrayPointerCount = static_cast<size_t>(31);
            m_stream.Load<float>(varWeaponDef->perpendicularBounce, "float", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->perpendicularBounce[index]);
            }
        }
        else
        {
            varWeaponDef->perpendicularBounce = m_stream.ConvertOffsetToPointerNative(varWeaponDef->perpendicularBounce);
        }
    }
    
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
    
    varXString = &varWeaponDef->projIgnitionSound;
    LoadXString(false);
    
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
    
    if (varWeaponDef->locationDamageMultipliers)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponDef->locationDamageMultipliers);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponDef->locationDamageMultipliers = m_stream.Alloc<float>(4, &(varWeaponDef->locationDamageMultipliers), "float");
            const auto arrayPointerCount = static_cast<size_t>(19);
            m_stream.Load<float>(varWeaponDef->locationDamageMultipliers, "float", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponDef->locationDamageMultipliers[index]);
            }
        }
        else
        {
            varWeaponDef->locationDamageMultipliers = m_stream.ConvertOffsetToPointerNative(varWeaponDef->locationDamageMultipliers);
        }
    }
    
    varXString = &varWeaponDef->fireRumble;
    LoadXString(false);
    
    varXString = &varWeaponDef->meleeImpactRumble;
    LoadXString(false);
    
    varXString = &varWeaponDef->reloadRumble;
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
            varWeaponDef->flameTableFirstPersonPtr = m_stream.Alloc<flameTable>(4, &(varWeaponDef->flameTableFirstPersonPtr), "flameTable");
            varflameTable = varWeaponDef->flameTableFirstPersonPtr;
            Load_flameTable(true);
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
            varWeaponDef->flameTableThirdPersonPtr = m_stream.Alloc<flameTable>(4, &(varWeaponDef->flameTableThirdPersonPtr), "flameTable");
            varflameTable = varWeaponDef->flameTableThirdPersonPtr;
            Load_flameTable(true);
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
}

void Loader_WeaponVariantDef::Load_flameTable(const bool atStreamStart)
{
    assert(varflameTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<flameTable>(varflameTable, "flameTable"); // Size: 476
        EndianSwap(*varflameTable, EndianOperation::Decode);
    }
    
    varXString = &varflameTable->name;
    LoadXString(false);
    
    if (varflameTable->fire)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->fire);
    }
    
    if (varflameTable->smoke)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->smoke);
    }
    
    if (varflameTable->heat)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->heat);
    }
    
    if (varflameTable->drips)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->drips);
    }
    
    if (varflameTable->streamFuel)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->streamFuel);
    }
    
    if (varflameTable->streamFuel2)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->streamFuel2);
    }
    
    if (varflameTable->streamFlame)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->streamFlame);
    }
    
    if (varflameTable->streamFlame2)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varflameTable->streamFlame2);
    }
    
    varXString = &varflameTable->flameOffLoopSound;
    LoadXString(false);
    
    varXString = &varflameTable->flameIgniteSound;
    LoadXString(false);
    
    varXString = &varflameTable->flameOnLoopSound;
    LoadXString(false);
    
    varXString = &varflameTable->flameCooldownSound;
    LoadXString(false);
}

void Loader_WeaponVariantDef::Load_WeaponVariantDef(const bool atStreamStart)
{
    assert(varWeaponVariantDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<WeaponVariantDef>(varWeaponVariantDef, "WeaponVariantDef"); // Size: 228
        EndianSwap(*varWeaponVariantDef, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varWeaponVariantDef->szInternalName;
    LoadXString(false);
    
    if (varWeaponVariantDef->weapDef)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponVariantDef->weapDef);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponVariantDef->weapDef = m_stream.Alloc<WeaponDef>(4, &(varWeaponVariantDef->weapDef), "WeaponDef");
            varWeaponDef = varWeaponVariantDef->weapDef;
            Load_WeaponDef(true);
        }
        else
        {
            varWeaponVariantDef->weapDef = m_stream.ConvertOffsetToPointerNative(varWeaponVariantDef->weapDef);
        }
    }
    
    varXString = &varWeaponVariantDef->szDisplayName;
    LoadXString(false);
    
    varXString = &varWeaponVariantDef->szAltWeaponName;
    LoadXString(false);
    
    if (varWeaponVariantDef->szXAnims)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponVariantDef->szXAnims);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponVariantDef->szXAnims = m_stream.Alloc<const char*>(4, &(varWeaponVariantDef->szXAnims), "const char*");
            varXString = varWeaponVariantDef->szXAnims;
            LoadXStringArray(true, 66);
        }
        else
        {
            varWeaponVariantDef->szXAnims = m_stream.ConvertOffsetToPointerNative(varWeaponVariantDef->szXAnims);
        }
    }
    
    if (varWeaponVariantDef->hideTags)
    {
        const auto zonePtrType = GetZonePointerType(varWeaponVariantDef->hideTags);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varWeaponVariantDef->hideTags = m_stream.Alloc<std::uint16_t>(2, &(varWeaponVariantDef->hideTags), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(32);
            m_stream.Load<std::uint16_t>(varWeaponVariantDef->hideTags, "std::uint16_t", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varWeaponVariantDef->hideTags[index]);
            }
        }
        else
        {
            varWeaponVariantDef->hideTags = m_stream.ConvertOffsetToPointerNative(varWeaponVariantDef->hideTags);
        }
    }
    
    varXString = &varWeaponVariantDef->szAmmoName;
    LoadXString(false);
    
    varXString = &varWeaponVariantDef->szClipName;
    LoadXString(false);
    
    if (varWeaponVariantDef->overlayMaterial)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponVariantDef->overlayMaterial);
    }
    
    if (varWeaponVariantDef->overlayMaterialLowRes)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponVariantDef->overlayMaterialLowRes);
    }
    
    if (varWeaponVariantDef->dpadIcon)
    {
        Loader_Material loader(m_zone, m_stream);
        loader.Load(&varWeaponVariantDef->dpadIcon);
    }
    
    m_stream.PopBlock();
}

void Loader_WeaponVariantDef::LoadPtr_WeaponVariantDef(const bool atStreamStart)
{
    assert(varWeaponVariantDefPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<WeaponVariantDef*>(varWeaponVariantDefPtr, "WeaponVariantDef*");
        EndianSwap(*varWeaponVariantDefPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varWeaponVariantDefPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varWeaponVariantDefPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varWeaponVariantDefPtr = m_stream.Alloc<WeaponVariantDef>(4, &(*varWeaponVariantDefPtr), "WeaponVariantDef");
            
            WeaponVariantDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<WeaponVariantDef>();
            
            varWeaponVariantDef = *varWeaponVariantDefPtr;
            Load_WeaponVariantDef(true);
            
            LoadAsset_WeaponVariantDef(varWeaponVariantDefPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varWeaponVariantDefPtr;
        }
        else
        {
            *varWeaponVariantDefPtr = m_stream.ConvertOffsetToAliasNative(*varWeaponVariantDefPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_WeaponVariantDef::LoadAsset_WeaponVariantDef(WeaponVariantDef** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetWeapon>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================












using namespace T5Xenon;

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
        m_stream.Load<float>(varXAnimPartTransData->frame0, "float", 3);
        for (size_t index = 0; index < static_cast<size_t>(3); index++)
        {
            EndianSwap(varXAnimPartTransData->frame0[index]);
        }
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
        m_stream.Load<unsigned char>(varXAnimDynamicIndicesTrans->_1, "unsigned char", varXAnimPartTrans->size + 1);
    }
    else
    {
        m_stream.Load<unsigned short>(varXAnimDynamicIndicesTrans->_2, "unsigned short", varXAnimPartTrans->size + 1);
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
            varXAnimDynamicFrames->_1 = m_stream.Alloc<unsigned char[3]>(1, &(varXAnimDynamicFrames->_1), "unsigned char[3]");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimPartTrans->size + 1);
            m_stream.Load<unsigned char[3]>(varXAnimDynamicFrames->_1, "unsigned char[3]", arrayPointerCount);
        }
    }
    else
    {
        if (varXAnimDynamicFrames->_2)
        {
            varXAnimDynamicFrames->_2 = m_stream.Alloc<unsigned short[3]>(4, &(varXAnimDynamicFrames->_2), "unsigned short[3]");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimPartTrans->size + 1);
            m_stream.Load<unsigned short[3]>(varXAnimDynamicFrames->_2, "unsigned short[3]", arrayPointerCount);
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
        m_stream.Load<short>(varXAnimDeltaPartQuatData->frame0, "short", 2);
        for (size_t index = 0; index < static_cast<size_t>(2); index++)
        {
            EndianSwap(varXAnimDeltaPartQuatData->frame0[index]);
        }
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
        varXAnimDeltaPartQuatDataFrames->frames = m_stream.Alloc<short[2]>(4, &(varXAnimDeltaPartQuatDataFrames->frames), "short[2]");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimDeltaPartQuat->size + 1);
        m_stream.Load<short[2]>(varXAnimDeltaPartQuatDataFrames->frames, "short[2]", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimDeltaPartQuatDataFrames->frames[index]);
        }
    }
}

void Loader_XAnimParts::Load_XAnimDynamicIndicesQuat(const bool atStreamStart)
{
    assert(varXAnimDynamicIndicesQuat != nullptr);
    assert(atStreamStart);
    
    if (varXAnimParts->numframes < 256)
    {
        m_stream.Load<unsigned char>(varXAnimDynamicIndicesQuat->_1, "unsigned char", varXAnimDeltaPartQuat->size + 1);
    }
    else
    {
        m_stream.Load<unsigned short>(varXAnimDynamicIndicesQuat->_2, "unsigned short", varXAnimDeltaPartQuat->size + 1);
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
            varXAnimIndices->_1 = m_stream.Alloc<unsigned char>(1, &(varXAnimIndices->_1), "unsigned char");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->indexCount);
            m_stream.Load<unsigned char>(varXAnimIndices->_1, "unsigned char", arrayPointerCount);
        }
    }
    else
    {
        if (varXAnimIndices->_2)
        {
            varXAnimIndices->_2 = m_stream.Alloc<unsigned short>(2, &(varXAnimIndices->_2), "unsigned short");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->indexCount);
            m_stream.Load<unsigned short>(varXAnimIndices->_2, "unsigned short", arrayPointerCount);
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
        m_stream.Load<XAnimParts>(varXAnimParts, "XAnimParts"); // Size: 104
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
        varXAnimParts->dataByte = m_stream.Alloc<unsigned char>(1, &(varXAnimParts->dataByte), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataByteCount);
        m_stream.Load<unsigned char>(varXAnimParts->dataByte, "unsigned char", arrayPointerCount);
    }
    
    if (varXAnimParts->dataShort)
    {
        varXAnimParts->dataShort = m_stream.Alloc<short>(2, &(varXAnimParts->dataShort), "short");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataShortCount);
        m_stream.Load<short>(varXAnimParts->dataShort, "short", arrayPointerCount);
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
        varXAnimParts->randomDataShort = m_stream.Alloc<short>(2, &(varXAnimParts->randomDataShort), "short");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->randomDataShortCount);
        m_stream.Load<short>(varXAnimParts->randomDataShort, "short", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXAnimParts->randomDataShort[index]);
        }
    }
    
    if (varXAnimParts->randomDataByte)
    {
        varXAnimParts->randomDataByte = m_stream.Alloc<unsigned char>(1, &(varXAnimParts->randomDataByte), "unsigned char");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->randomDataByteCount);
        m_stream.Load<unsigned char>(varXAnimParts->randomDataByte, "unsigned char", arrayPointerCount);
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












using namespace T5Xenon;

Loader_XGlobals::Loader_XGlobals(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetXGlobals::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varXGlobals = nullptr;
    varXGlobalsPtr = nullptr;
    
}

XAssetInfo<XGlobals>* Loader_XGlobals::Load(XGlobals** pAsset)
{
    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);
    assert(pAsset != nullptr);
    
    m_asset_info = nullptr;
    
    varXGlobalsPtr = pAsset;
    LoadPtr_XGlobals(false);
    

    
    return m_asset_info;
}

void Loader_XGlobals::Load_XGlobals(const bool atStreamStart)
{
    assert(varXGlobals != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XGlobals>(varXGlobals, "XGlobals"); // Size: 40
        EndianSwap(*varXGlobals, EndianOperation::Decode);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varXGlobals->name;
    LoadXString(false);
    
    m_stream.PopBlock();
}

void Loader_XGlobals::LoadPtr_XGlobals(const bool atStreamStart)
{
    assert(varXGlobalsPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XGlobals*>(varXGlobalsPtr, "XGlobals*");
        EndianSwap(*varXGlobalsPtr);
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    
    if (*varXGlobalsPtr != nullptr)
    {
        const auto zonePtrType = GetZonePointerType(*varXGlobalsPtr);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            *varXGlobalsPtr = m_stream.Alloc<XGlobals>(4, &(*varXGlobalsPtr), "XGlobals");
            
            XGlobals** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<XGlobals>();
            
            varXGlobals = *varXGlobalsPtr;
            Load_XGlobals(true);
            
            LoadAsset_XGlobals(varXGlobalsPtr);
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = *varXGlobalsPtr;
        }
        else
        {
            *varXGlobalsPtr = m_stream.ConvertOffsetToAliasNative(*varXGlobalsPtr);
        }
    }
    
    m_stream.PopBlock();
}

void Loader_XGlobals::LoadAsset_XGlobals(XGlobals** pAsset)
{
    assert(pAsset != nullptr);
    
    finish<AssetXGlobals>(pAsset);
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








// Referenced Assets:








using namespace T5Xenon;

Loader_XModel::Loader_XModel(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetXModel::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varXModel = nullptr;
    varXModelPtr = nullptr;
    
    varXSurface = nullptr;
    varXSurfaceVertexInfo = nullptr;
    varGfxPackedVertex0Union = nullptr;
    varXRigidVertList = nullptr;
    varXSurfaceCollisionTree = nullptr;
    varXModelStreamInfo = nullptr;
    varCollmap = nullptr;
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

void Loader_XModel::LoadArray_Collmap(const bool atStreamStart, const size_t count)
{
    assert(varCollmap != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Collmap>(varCollmap, "Collmap", count);
        for (size_t index = 0; index < count; index++)
        {
            EndianSwap(varCollmap[index], EndianOperation::Decode);
        }
    }
    
    auto* var = varCollmap;
    for (size_t index = 0; index < count; index++)
    {
        varCollmap = var;
        Load_Collmap(false);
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
        m_stream.Load<XSurface>(varXSurface, "XSurface"); // Size: 136
        EndianSwap(*varXSurface, EndianOperation::Decode);
    }
    
    varXSurfaceVertexInfo = &varXSurface->vertInfo;
    Load_XSurfaceVertexInfo(false);
    
    varGfxPackedVertex0Union = &varXSurface->verts0;
    Load_GfxPackedVertex0Union(false);
    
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
            varXSurface->triIndices = m_stream.Alloc<unsigned short>(16, &(varXSurface->triIndices), "unsigned short");
            const auto arrayPointerCount = static_cast<size_t>(varXSurface->triCount * 3);
            m_stream.Load<unsigned short>(varXSurface->triIndices, "unsigned short", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXSurface->triIndices[index]);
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
        m_stream.Load<XSurfaceVertexInfo>(varXSurfaceVertexInfo, "XSurfaceVertexInfo"); // Size: 16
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
    
    if (varXSurfaceVertexInfo->tensionData)
    {
        const auto zonePtrType = GetZonePointerType(varXSurfaceVertexInfo->tensionData);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXSurfaceVertexInfo->tensionData = m_stream.Alloc<float>(4, &(varXSurfaceVertexInfo->tensionData), "float");
            const auto arrayPointerCount = static_cast<size_t>(12 * (varXSurfaceVertexInfo->vertCount[0] + varXSurfaceVertexInfo->vertCount[1] + varXSurfaceVertexInfo->vertCount[2] + varXSurfaceVertexInfo->vertCount[3]));
            m_stream.Load<float>(varXSurfaceVertexInfo->tensionData, "float", arrayPointerCount);
            for (size_t index = 0; index < arrayPointerCount; index++)
            {
                EndianSwap(varXSurfaceVertexInfo->tensionData[index]);
            }
        }
        else
        {
            varXSurfaceVertexInfo->tensionData = m_stream.ConvertOffsetToPointerNative(varXSurfaceVertexInfo->tensionData);
        }
    }
}

void Loader_XModel::Load_GfxPackedVertex0Union(const bool atStreamStart)
{
    assert(varGfxPackedVertex0Union != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxPackedVertex0Union>(varGfxPackedVertex0Union, "GfxPackedVertex0Union"); // Size: 4
        EndianSwap(*varGfxPackedVertex0Union, EndianOperation::Decode);
    }
    
    if ((varXSurface->flags & XSURFACE_FLAG_QUANTIZED) == 0)
    {
        if (varGfxPackedVertex0Union->packed)
        {
            const auto zonePtrType = GetZonePointerType(varGfxPackedVertex0Union->packed);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varGfxPackedVertex0Union->packed = m_stream.Alloc<GfxPackedVertex>(16, &(varGfxPackedVertex0Union->packed), "GfxPackedVertex");
                const auto arrayPointerCount = static_cast<size_t>(varXSurface->vertCount);
                m_stream.Load<GfxPackedVertex>(varGfxPackedVertex0Union->packed, "GfxPackedVertex", arrayPointerCount);
                for (size_t index = 0; index < arrayPointerCount; index++)
                {
                    EndianSwap(varGfxPackedVertex0Union->packed[index], EndianOperation::Decode);
                }
            }
            else
            {
                varGfxPackedVertex0Union->packed = m_stream.ConvertOffsetToPointerNative(varGfxPackedVertex0Union->packed);
            }
        }
    }
    else if (varXSurface->flags & XSURFACE_FLAG_QUANTIZED)
    {
        if (varGfxPackedVertex0Union->quantized)
        {
            const auto zonePtrType = GetZonePointerType(varGfxPackedVertex0Union->quantized);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varGfxPackedVertex0Union->quantized = m_stream.Alloc<GfxPackedVertexQuant>(8, &(varGfxPackedVertex0Union->quantized), "GfxPackedVertexQuant");
                const auto arrayPointerCount = static_cast<size_t>(varXSurface->vertCount);
                m_stream.Load<GfxPackedVertexQuant>(varGfxPackedVertex0Union->quantized, "GfxPackedVertexQuant", arrayPointerCount);
                for (size_t index = 0; index < arrayPointerCount; index++)
                {
                    EndianSwap(varGfxPackedVertex0Union->quantized[index], EndianOperation::Decode);
                }
            }
            else
            {
                varGfxPackedVertex0Union->quantized = m_stream.ConvertOffsetToPointerNative(varGfxPackedVertex0Union->quantized);
            }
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
        m_stream.Load<XModelStreamInfo>(varXModelStreamInfo, "XModelStreamInfo"); // Size: 16
        EndianSwap(*varXModelStreamInfo, EndianOperation::Decode);
    }
    
    if (varXModelStreamInfo->highMipBounds)
    {
        varXModelStreamInfo->highMipBounds = m_stream.Alloc<XModelHighMipBounds>(4, &(varXModelStreamInfo->highMipBounds), "XModelHighMipBounds");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numsurfs);
        m_stream.Load<XModelHighMipBounds>(varXModelStreamInfo->highMipBounds, "XModelHighMipBounds", arrayPointerCount);
        for (size_t index = 0; index < arrayPointerCount; index++)
        {
            EndianSwap(varXModelStreamInfo->highMipBounds[index], EndianOperation::Decode);
        }
    }
}

void Loader_XModel::Load_Collmap(const bool atStreamStart)
{
    assert(varCollmap != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Collmap>(varCollmap, "Collmap"); // Size: 4
        EndianSwap(*varCollmap, EndianOperation::Decode);
    }
    
    if (varCollmap->geomList)
    {
        varCollmap->geomList = m_stream.Alloc<PhysGeomList>(4, &(varCollmap->geomList), "PhysGeomList");
        varPhysGeomList = varCollmap->geomList;
        Load_PhysGeomList(true);
    }
}

void Loader_XModel::Load_PhysGeomList(const bool atStreamStart)
{
    assert(varPhysGeomList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysGeomList>(varPhysGeomList, "PhysGeomList"); // Size: 12
        EndianSwap(*varPhysGeomList, EndianOperation::Decode);
    }
    
    if (varPhysGeomList->geoms)
    {
        varPhysGeomList->geoms = m_stream.Alloc<PhysGeomInfo>(16, &(varPhysGeomList->geoms), "PhysGeomInfo");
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
            varPhysGeomInfo->brush = m_stream.Alloc<BrushWrapper>(16, &(varPhysGeomInfo->brush), "BrushWrapper");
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
        m_stream.Load<XModel>(varXModel, "XModel"); // Size: 248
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
    
    if (varXModel->collmaps)
    {
        varXModel->collmaps = m_stream.Alloc<Collmap>(4, &(varXModel->collmaps), "Collmap");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numCollmaps);
        varCollmap = varXModel->collmaps;
        LoadArray_Collmap(true, arrayPointerCount);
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
case ASSET_TYPE_PIXEL_SHADER: Loader_MaterialPixelShader(z,stream).Load(&a->header.pixelShader);break;
case ASSET_TYPE_TECHNIQUE_SET: Loader_MaterialTechniqueSet(z,stream).Load(&a->header.techniqueSet);break;
case ASSET_TYPE_IMAGE: Loader_GfxImage(z,stream).Load(&a->header.image);break;
case ASSET_TYPE_SOUND: Loader_SndBank(z,stream).Load(&a->header.sound);break;
case ASSET_TYPE_SOUND_PATCH: Loader_SndPatch(z,stream).Load(&a->header.soundPatch);break;
case ASSET_TYPE_CLIPMAP_MP: Loader_clipMap_t(z,stream).Load(&a->header.clipMap);break;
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
case ASSET_TYPE_WEAPON: Loader_WeaponVariantDef(z,stream).Load(&a->header.weapon);break;
case ASSET_TYPE_SNDDRIVER_GLOBALS: Loader_SndDriverGlobals(z,stream).Load(&a->header.sndDriverGlobals);break;
case ASSET_TYPE_FX: Loader_FxEffectDef(z,stream).Load(&a->header.fx);break;
case ASSET_TYPE_IMPACT_FX: Loader_FxImpactTable(z,stream).Load(&a->header.impactFx);break;
case ASSET_TYPE_RAWFILE: Loader_RawFile(z,stream).Load(&a->header.rawfile);break;
case ASSET_TYPE_STRINGTABLE: Loader_StringTable(z,stream).Load(&a->header.stringTable);break;
case ASSET_TYPE_PACK_INDEX: Loader_PackIndex(z,stream).Load(&a->header.packIndex);break;
case ASSET_TYPE_XGLOBALS: Loader_XGlobals(z,stream).Load(&a->header.xGlobals);break;
case ASSET_TYPE_TEXTURE_LIST: Loader_TextureList(z,stream).Load(&a->header.textureList);break;
case ASSET_TYPE_DDL: Loader_ddlRoot_t(z,stream).Load(&a->header.ddlRoot);break;
case ASSET_TYPE_GLASSES: Loader_Glasses(z,stream).Load(&a->header.glasses);break;
case ASSET_TYPE_EMBLEMSET: Loader_EmblemSet(z,stream).Load(&a->header.emblemSet);break;
case ASSET_TYPE_CLIPMAP_SP: Loader_clipMap_t(z,stream).Load(&a->header.clipMap);break;
    default: require(false,i,a->type);
   }
   require(depth==1&&active==4,depth,active);
 }
 stream.PopBlock();
 for(u n=0;n<7;n++)event(11,n,pos[n],peak[n],limit[n],0,0);
 event(12,idx,delayed,high,0,0,0);
 return idx;
}
