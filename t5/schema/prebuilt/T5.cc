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

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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









namespace T5
{
    class Loader_GfxImage final : public AssetLoader
    {
    public:
        Loader_GfxImage(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<GfxImage>* Load(GfxImage** pAsset);
        
    private:
        void Load_GfxTexture(bool atStreamStart);
        void Load_GfxImageLoadDef(bool atStreamStart);
        void Load_GfxImage(bool atStreamStart);
        void LoadPtr_GfxImage(bool atStreamStart);
        void LoadAsset_GfxImage(GfxImage** pAsset);
        
        XAssetInfo<GfxImage>* m_asset_info;
        
        GfxImage* varGfxImage;
        GfxImage** varGfxImagePtr;
        
        GfxTexture* varGfxTexture;
        GfxImageLoadDef* varGfxImageLoadDef;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5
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








namespace T5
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
        GfxLight* varGfxLight;
        GfxWorldDpvsPlanes* varGfxWorldDpvsPlanes;
        GfxCell* varGfxCell;
        GfxAabbTree* varGfxAabbTree;
        GfxPortal* varGfxPortal;
        GfxWorldDraw* varGfxWorldDraw;
        GfxReflectionProbe* varGfxReflectionProbe;
        GfxTexture* varGfxTexture;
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
{
    class Loader_MaterialTechniqueSet final : public AssetLoader
    {
    public:
        Loader_MaterialTechniqueSet(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<MaterialTechniqueSet>* Load(MaterialTechniqueSet** pAsset);
        
    private:
        void LoadPtrArray_MaterialTechnique(bool atStreamStart, size_t count);
        void LoadArray_MaterialPass(bool atStreamStart, size_t count);
        void LoadArray_MaterialShaderArgument(bool atStreamStart, size_t count);
        void Load_MaterialTechnique(bool atStreamStart);
        void Load_MaterialPass(bool atStreamStart);
        void Load_MaterialVertexShader(bool atStreamStart);
        void Load_MaterialVertexShaderProgram(bool atStreamStart);
        void Load_GfxVertexShaderLoadDef(bool atStreamStart);
        void Load_MaterialPixelShader(bool atStreamStart);
        void Load_MaterialPixelShaderProgram(bool atStreamStart);
        void Load_GfxPixelShaderLoadDef(bool atStreamStart);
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
        MaterialPixelShader* varMaterialPixelShader;
        MaterialPixelShaderProgram* varMaterialPixelShaderProgram;
        GfxPixelShaderLoadDef* varGfxPixelShaderLoadDef;
        MaterialShaderArgument* varMaterialShaderArgument;
        MaterialArgumentDef* varMaterialArgumentDef;
        MaterialTechnique** varMaterialTechniquePtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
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








namespace T5
{
    class Loader_WeaponVariantDef final : public AssetLoader
    {
    public:
        Loader_WeaponVariantDef(Zone& zone, ZoneInputStream& stream);
        XAssetInfo<WeaponVariantDef>* Load(WeaponVariantDef** pAsset);
        
    private:
        void LoadPtrArray_XModel(bool atStreamStart, size_t count);
        void Load_WeaponDef(bool atStreamStart);
        void Load_FlameTable(bool atStreamStart);
        void Load_WeaponVariantDef(bool atStreamStart);
        void LoadPtr_WeaponVariantDef(bool atStreamStart);
        void LoadAsset_WeaponVariantDef(WeaponVariantDef** pAsset);
        
        XAssetInfo<WeaponVariantDef>* m_asset_info;
        WeaponVariantDef* varWeaponVariantDef;
        WeaponVariantDef** varWeaponVariantDefPtr;
        
        WeaponDef* varWeaponDef;
        FlameTable* varFlameTable;
        XModel** varXModelPtr;
    };
}

// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================








namespace T5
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








namespace T5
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








namespace T5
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
        void LoadArray_XModelCollSurf_s(bool atStreamStart, size_t count);
        void LoadArray_Collmap(bool atStreamStart, size_t count);
        void LoadArray_PhysGeomInfo16(bool atStreamStart, size_t count);
        void LoadArray_cbrushside_t(bool atStreamStart, size_t count);
        void Load_XSurface(bool atStreamStart);
        void Load_XSurfaceVertexInfo(bool atStreamStart);
        void Load_XRigidVertList(bool atStreamStart);
        void Load_XSurfaceCollisionTree(bool atStreamStart);
        void Load_XModelCollSurf_s(bool atStreamStart);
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
        XRigidVertList* varXRigidVertList;
        XSurfaceCollisionTree* varXSurfaceCollisionTree;
        XModelCollSurf_s* varXModelCollSurf_s;
        XModelStreamInfo* varXModelStreamInfo;
        Collmap* varCollmap;
        PhysGeomList* varPhysGeomList;
        PhysGeomInfo16* varPhysGeomInfo16;
        PhysGeomInfo* varPhysGeomInfo;
        BrushWrapper* varBrushWrapper;
        cbrushside_t* varcbrushside_t;
        Material** varMaterialPtr;
    };
}

using namespace T5;
// ====================================================================
// This file has been generated by ZoneCodeGenerator.
// Do not modify.
// Any changes will be discarded when regenerating.
// ====================================================================







// Referenced Assets:










using namespace T5;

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
    }
    
    if (varcbrushside_t->plane)
    {
        const auto zonePtrType = GetZonePointerType(varcbrushside_t->plane);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrushside_t->plane = m_stream.Alloc<cplane_s>(4, &(varcbrushside_t->plane), "cplane_s");
            m_stream.Load<cplane_s>(varcbrushside_t->plane, "cplane_s");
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
    }
    
    if (varcNode_t->plane)
    {
        const auto zonePtrType = GetZonePointerType(varcNode_t->plane);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcNode_t->plane = m_stream.Alloc<cplane_s>(4, &(varcNode_t->plane), "cplane_s");
            m_stream.Load<cplane_s>(varcNode_t->plane, "cplane_s");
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
    }
    
    if (varcLeafBrushNodeLeaf_t->brushes)
    {
        const auto zonePtrType = GetZonePointerType(varcLeafBrushNodeLeaf_t->brushes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcLeafBrushNodeLeaf_t->brushes = m_stream.Alloc<std::uint16_t>(2, &(varcLeafBrushNodeLeaf_t->brushes), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varcLeafBrushNode_s->leafBrushCount);
            m_stream.Load<std::uint16_t>(varcLeafBrushNodeLeaf_t->brushes, "std::uint16_t", arrayPointerCount);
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
    }
    
    if (varCollisionPartition->borders)
    {
        const auto zonePtrType = GetZonePointerType(varCollisionPartition->borders);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varCollisionPartition->borders = m_stream.Alloc<CollisionBorder>(4, &(varCollisionPartition->borders), "CollisionBorder");
            m_stream.Load<CollisionBorder>(varCollisionPartition->borders, "CollisionBorder");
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
    }
    
    if (varclipMap_t->leafbrushes)
    {
        varclipMap_t->leafbrushes = m_stream.Alloc<std::uint16_t>(2, &(varclipMap_t->leafbrushes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numLeafBrushes);
        m_stream.Load<std::uint16_t>(varclipMap_t->leafbrushes, "std::uint16_t", arrayPointerCount);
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
    }
    
    if (varclipMap_t->verts)
    {
        varclipMap_t->verts = m_stream.Alloc<vec3_t>(4, &(varclipMap_t->verts), "vec3_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->vertCount);
        m_stream.Load<vec3_t>(varclipMap_t->verts, "vec3_t", arrayPointerCount);
    }
    
    if (varclipMap_t->brushVerts)
    {
        varclipMap_t->brushVerts = m_stream.Alloc<vec3_t>(4, &(varclipMap_t->brushVerts), "vec3_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numBrushVerts);
        m_stream.Load<vec3_t>(varclipMap_t->brushVerts, "vec3_t", arrayPointerCount);
    }
    
    if (varclipMap_t->uinds)
    {
        varclipMap_t->uinds = m_stream.Alloc<std::uint16_t>(2, &(varclipMap_t->uinds), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->nuinds);
        m_stream.Load<std::uint16_t>(varclipMap_t->uinds, "std::uint16_t", arrayPointerCount);
    }
    
    if (varclipMap_t->triIndices)
    {
        varclipMap_t->triIndices = m_stream.Alloc<std::uint16_t>(2, &(varclipMap_t->triIndices), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(3 * varclipMap_t->triCount);
        m_stream.Load<std::uint16_t>(varclipMap_t->triIndices, "std::uint16_t", arrayPointerCount);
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
    }
    
    if (varclipMap_t->cmodels)
    {
        varclipMap_t->cmodels = m_stream.Alloc<cmodel_t>(4, &(varclipMap_t->cmodels), "cmodel_t");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->numSubModels);
        m_stream.Load<cmodel_t>(varclipMap_t->cmodels, "cmodel_t", arrayPointerCount);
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
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntPoseList[1])
    {
        varclipMap_t->dynEntPoseList[1] = m_stream.Alloc<DynEntityPose>(4, &(varclipMap_t->dynEntPoseList[1]), "DynEntityPose");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        m_stream.Load<DynEntityPose>(varclipMap_t->dynEntPoseList[1], "DynEntityPose", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntClientList[0])
    {
        varclipMap_t->dynEntClientList[0] = m_stream.Alloc<DynEntityClient>(4, &(varclipMap_t->dynEntClientList[0]), "DynEntityClient");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[0]);
        m_stream.Load<DynEntityClient>(varclipMap_t->dynEntClientList[0], "DynEntityClient", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntClientList[1])
    {
        varclipMap_t->dynEntClientList[1] = m_stream.Alloc<DynEntityClient>(4, &(varclipMap_t->dynEntClientList[1]), "DynEntityClient");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        m_stream.Load<DynEntityClient>(varclipMap_t->dynEntClientList[1], "DynEntityClient", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntServerList[0])
    {
        varclipMap_t->dynEntServerList[0] = m_stream.Alloc<DynEntityServer>(4, &(varclipMap_t->dynEntServerList[0]), "DynEntityServer");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[2]);
        m_stream.Load<DynEntityServer>(varclipMap_t->dynEntServerList[0], "DynEntityServer", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntServerList[1])
    {
        varclipMap_t->dynEntServerList[1] = m_stream.Alloc<DynEntityServer>(4, &(varclipMap_t->dynEntServerList[1]), "DynEntityServer");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[3]);
        m_stream.Load<DynEntityServer>(varclipMap_t->dynEntServerList[1], "DynEntityServer", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[0])
    {
        varclipMap_t->dynEntCollList[0] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[0]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[0]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[0], "DynEntityColl", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[1])
    {
        varclipMap_t->dynEntCollList[1] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[1]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[1]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[1], "DynEntityColl", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[2])
    {
        varclipMap_t->dynEntCollList[2] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[2]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[2]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[2], "DynEntityColl", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varclipMap_t->dynEntCollList[3])
    {
        varclipMap_t->dynEntCollList[3] = m_stream.Alloc<DynEntityColl>(4, &(varclipMap_t->dynEntCollList[3]), "DynEntityColl");
        const auto arrayPointerCount = static_cast<size_t>(varclipMap_t->dynEntCount[3]);
        m_stream.Load<DynEntityColl>(varclipMap_t->dynEntCollList[3], "DynEntityColl", arrayPointerCount);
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











using namespace T5;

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











using namespace T5;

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









using namespace T5;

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







using namespace T5;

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
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    if (varEmblemSet->layers)
    {
        varEmblemSet->layers = m_stream.Alloc<EmblemLayer>(4, &(varEmblemSet->layers), "EmblemLayer");
        const auto arrayPointerCount = static_cast<size_t>(varEmblemSet->layerCount);
        m_stream.Load<EmblemLayer>(varEmblemSet->layers, "EmblemLayer", arrayPointerCount);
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
    }
    
    m_stream.PopBlock();
}

void Loader_EmblemSet::LoadPtr_EmblemSet(const bool atStreamStart)
{
    assert(varEmblemSetPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<EmblemSet*>(varEmblemSetPtr, "EmblemSet*");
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






using namespace T5;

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







using namespace T5;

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
    }
    
    if (varFxElemDef->velSamples)
    {
        varFxElemDef->velSamples = m_stream.Alloc<FxElemVelStateSample>(4, &(varFxElemDef->velSamples), "FxElemVelStateSample");
        const auto arrayPointerCount = static_cast<size_t>(varFxElemDef->velIntervalCount + 1);
        m_stream.Load<FxElemVelStateSample>(varFxElemDef->velSamples, "FxElemVelStateSample", arrayPointerCount);
    }
    
    if (varFxElemDef->visSamples)
    {
        varFxElemDef->visSamples = m_stream.Alloc<FxElemVisStateSample>(4, &(varFxElemDef->visSamples), "FxElemVisStateSample");
        const auto arrayPointerCount = static_cast<size_t>(varFxElemDef->visStateIntervalCount + 1);
        m_stream.Load<FxElemVisStateSample>(varFxElemDef->visSamples, "FxElemVisStateSample", arrayPointerCount);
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
    }
    
    if (varFxTrailDef->verts)
    {
        varFxTrailDef->verts = m_stream.Alloc<FxTrailVertex>(4, &(varFxTrailDef->verts), "FxTrailVertex");
        const auto arrayPointerCount = static_cast<size_t>(varFxTrailDef->vertCount);
        m_stream.Load<FxTrailVertex>(varFxTrailDef->verts, "FxTrailVertex", arrayPointerCount);
    }
    
    if (varFxTrailDef->inds)
    {
        varFxTrailDef->inds = m_stream.Alloc<std::uint16_t>(2, &(varFxTrailDef->inds), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varFxTrailDef->indCount);
        m_stream.Load<std::uint16_t>(varFxTrailDef->inds, "std::uint16_t", arrayPointerCount);
    }
}

void Loader_FxEffectDef::Load_FxElemSpawnSound(const bool atStreamStart)
{
    assert(varFxElemSpawnSound != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FxElemSpawnSound>(varFxElemSpawnSound, "FxElemSpawnSound"); // Size: 4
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






using namespace T5;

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











using namespace T5;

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
    }
    m_stream.PopBlock();
    
    if (varPathData->chainNodeForNode)
    {
        varPathData->chainNodeForNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->chainNodeForNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->chainNodeForNode, "std::uint16_t", arrayPointerCount);
    }
    
    if (varPathData->nodeForChainNode)
    {
        varPathData->nodeForChainNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->nodeForChainNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->nodeForChainNode, "std::uint16_t", arrayPointerCount);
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
    }
    
    if (varpathnode_constant_t->Links)
    {
        varpathnode_constant_t->Links = m_stream.Alloc<pathlink_s>(4, &(varpathnode_constant_t->Links), "pathlink_s");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_constant_t->totalLinkCount);
        m_stream.Load<pathlink_s>(varpathnode_constant_t->Links, "pathlink_s", arrayPointerCount);
    }
}

void Loader_GameWorldMp::Load_pathnode_tree_t(const bool atStreamStart)
{
    assert(varpathnode_tree_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t>(varpathnode_tree_t, "pathnode_tree_t"); // Size: 16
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
    }
    
    if (varpathnode_tree_nodes_t->nodes)
    {
        varpathnode_tree_nodes_t->nodes = m_stream.Alloc<std::uint16_t>(2, &(varpathnode_tree_nodes_t->nodes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_tree_nodes_t->nodeCount);
        m_stream.Load<std::uint16_t>(varpathnode_tree_nodes_t->nodes, "std::uint16_t", arrayPointerCount);
    }
}

void Loader_GameWorldMp::Load_GameWorldMp(const bool atStreamStart)
{
    assert(varGameWorldMp != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GameWorldMp>(varGameWorldMp, "GameWorldMp"); // Size: 44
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











using namespace T5;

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
    }
    m_stream.PopBlock();
    
    if (varPathData->chainNodeForNode)
    {
        varPathData->chainNodeForNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->chainNodeForNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->chainNodeForNode, "std::uint16_t", arrayPointerCount);
    }
    
    if (varPathData->nodeForChainNode)
    {
        varPathData->nodeForChainNode = m_stream.Alloc<std::uint16_t>(2, &(varPathData->nodeForChainNode), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varPathData->nodeCount);
        m_stream.Load<std::uint16_t>(varPathData->nodeForChainNode, "std::uint16_t", arrayPointerCount);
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
    }
    
    if (varpathnode_constant_t->Links)
    {
        varpathnode_constant_t->Links = m_stream.Alloc<pathlink_s>(4, &(varpathnode_constant_t->Links), "pathlink_s");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_constant_t->totalLinkCount);
        m_stream.Load<pathlink_s>(varpathnode_constant_t->Links, "pathlink_s", arrayPointerCount);
    }
}

void Loader_GameWorldSp::Load_pathnode_tree_t(const bool atStreamStart)
{
    assert(varpathnode_tree_t != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<pathnode_tree_t>(varpathnode_tree_t, "pathnode_tree_t"); // Size: 16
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
    }
    
    if (varpathnode_tree_nodes_t->nodes)
    {
        varpathnode_tree_nodes_t->nodes = m_stream.Alloc<std::uint16_t>(2, &(varpathnode_tree_nodes_t->nodes), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varpathnode_tree_nodes_t->nodeCount);
        m_stream.Load<std::uint16_t>(varpathnode_tree_nodes_t->nodes, "std::uint16_t", arrayPointerCount);
    }
}

void Loader_GameWorldSp::Load_GameWorldSp(const bool atStreamStart)
{
    assert(varGameWorldSp != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GameWorldSp>(varGameWorldSp, "GameWorldSp"); // Size: 44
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











using namespace T5;

Loader_GfxImage::Loader_GfxImage(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetImage::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxImage = nullptr;
    varGfxImagePtr = nullptr;
    
    varGfxTexture = nullptr;
    varGfxImageLoadDef = nullptr;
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

void Loader_GfxImage::Load_GfxTexture(const bool atStreamStart)
{
    assert(varGfxTexture != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxTexture>(varGfxTexture, "GfxTexture"); // Size: 4
    }
    
    m_stream.PushBlock(XFILE_BLOCK_TEMP);
    if (varGfxTexture->loadDef)
    {
        const auto zonePtrType = GetZonePointerType(varGfxTexture->loadDef);
        if (zonePtrType == ZonePointerType::FOLLOWING || zonePtrType == ZonePointerType::INSERT)
        {
            varGfxTexture->loadDef = m_stream.Alloc<GfxImageLoadDef>(4, &(varGfxTexture->loadDef), "GfxImageLoadDef");
            
            GfxImageLoadDef** toInsert = nullptr;
            if (zonePtrType == ZonePointerType::INSERT)
                toInsert = m_stream.InsertPointerNative<GfxImageLoadDef>();
            
            varGfxImageLoadDef = varGfxTexture->loadDef;
            Load_GfxImageLoadDef(true);
            
 
            
            if (zonePtrType == ZonePointerType::INSERT)
                *toInsert = varGfxTexture->loadDef;
        }
        else
        {
            varGfxTexture->loadDef = m_stream.ConvertOffsetToAliasNative(varGfxTexture->loadDef);
        }
    }
    m_stream.PopBlock();
}

void Loader_GfxImage::Load_GfxImageLoadDef(const bool atStreamStart)
{
    assert(varGfxImageLoadDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<GfxImageLoadDef>(varGfxImageLoadDef, "GfxImageLoadDef", offsetof(GfxImageLoadDef, data));
    }
    
    m_stream.Load<char>(varGfxImageLoadDef->data, "char", varGfxImageLoadDef->resourceSize);
}

void Loader_GfxImage::Load_GfxImage(const bool atStreamStart)
{
    assert(varGfxImage != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImage>(varGfxImage, "GfxImage"); // Size: 52
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGfxImage->name;
    LoadXString(false);
    
    varGfxTexture = &varGfxImage->texture;
    Load_GfxTexture(false);
    
    m_stream.PopBlock();
}

void Loader_GfxImage::LoadPtr_GfxImage(const bool atStreamStart)
{
    assert(varGfxImagePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxImage*>(varGfxImagePtr, "GfxImage*");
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






using namespace T5;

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









using namespace T5;

Loader_GfxWorld::Loader_GfxWorld(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetGfxWorld::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varGfxWorld = nullptr;
    varGfxWorldPtr = nullptr;
    
    varGfxWorldStreamInfo = nullptr;
    varGfxLight = nullptr;
    varGfxWorldDpvsPlanes = nullptr;
    varGfxCell = nullptr;
    varGfxAabbTree = nullptr;
    varGfxPortal = nullptr;
    varGfxWorldDraw = nullptr;
    varGfxReflectionProbe = nullptr;
    varGfxTexture = nullptr;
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
    }
    
    if (varGfxWorldStreamInfo->aabbTrees)
    {
        varGfxWorldStreamInfo->aabbTrees = m_stream.Alloc<GfxStreamingAabbTree>(4, &(varGfxWorldStreamInfo->aabbTrees), "GfxStreamingAabbTree");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldStreamInfo->aabbTreeCount);
        m_stream.Load<GfxStreamingAabbTree>(varGfxWorldStreamInfo->aabbTrees, "GfxStreamingAabbTree", arrayPointerCount);
    }
    
    if (varGfxWorldStreamInfo->leafRefs)
    {
        varGfxWorldStreamInfo->leafRefs = m_stream.Alloc<int>(4, &(varGfxWorldStreamInfo->leafRefs), "int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldStreamInfo->leafRefCount);
        m_stream.Load<int>(varGfxWorldStreamInfo->leafRefs, "int", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxLight(const bool atStreamStart)
{
    assert(varGfxLight != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLight>(varGfxLight, "GfxLight"); // Size: 368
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
    }
    
    if (varGfxWorldDpvsPlanes->planes)
    {
        const auto zonePtrType = GetZonePointerType(varGfxWorldDpvsPlanes->planes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGfxWorldDpvsPlanes->planes = m_stream.Alloc<cplane_s>(4, &(varGfxWorldDpvsPlanes->planes), "cplane_s");
            const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->planeCount);
            m_stream.Load<cplane_s>(varGfxWorldDpvsPlanes->planes, "cplane_s", arrayPointerCount);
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
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsPlanes->sceneEntCellBits)
    {
        varGfxWorldDpvsPlanes->sceneEntCellBits = m_stream.Alloc<unsigned int>(4, &(varGfxWorldDpvsPlanes->sceneEntCellBits), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsPlanes->cellCount * 512);
        m_stream.Load<unsigned int>(varGfxWorldDpvsPlanes->sceneEntCellBits, "unsigned int", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_GfxWorld::Load_GfxCell(const bool atStreamStart)
{
    assert(varGfxCell != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxCell>(varGfxCell, "GfxCell"); // Size: 56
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
    }
    
    if (varGfxAabbTree->smodelIndexes)
    {
        const auto zonePtrType = GetZonePointerType(varGfxAabbTree->smodelIndexes);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varGfxAabbTree->smodelIndexes = m_stream.Alloc<std::uint16_t>(2, &(varGfxAabbTree->smodelIndexes), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varGfxAabbTree->smodelIndexCount);
            m_stream.Load<std::uint16_t>(varGfxAabbTree->smodelIndexes, "std::uint16_t", arrayPointerCount);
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
        varGfxPortal->vertices = m_stream.Alloc<vec3_t>(4, &(varGfxPortal->vertices), "vec3_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxPortal->vertexCount);
        m_stream.Load<vec3_t>(varGfxPortal->vertices, "vec3_t", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxWorldDraw(const bool atStreamStart)
{
    assert(varGfxWorldDraw != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldDraw>(varGfxWorldDraw, "GfxWorldDraw"); // Size: 192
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
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDraw->lightmapSecondaryTextures)
    {
        varGfxWorldDraw->lightmapSecondaryTextures = m_stream.Alloc<GfxTexture>(4, &(varGfxWorldDraw->lightmapSecondaryTextures), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorldDraw->lightmapSecondaryTextures, "GfxTexture", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDraw->lightmapSecondaryTexturesB)
    {
        varGfxWorldDraw->lightmapSecondaryTexturesB = m_stream.Alloc<GfxTexture>(4, &(varGfxWorldDraw->lightmapSecondaryTexturesB), "GfxTexture");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->lightmapCount);
        m_stream.Load<GfxTexture>(varGfxWorldDraw->lightmapSecondaryTexturesB, "GfxTexture", arrayPointerCount);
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
    }
}

void Loader_GfxWorld::Load_GfxReflectionProbe(const bool atStreamStart)
{
    assert(varGfxReflectionProbe != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxReflectionProbe>(varGfxReflectionProbe, "GfxReflectionProbe"); // Size: 24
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
    }
}

void Loader_GfxWorld::Load_GfxLightmapArray(const bool atStreamStart)
{
    assert(varGfxLightmapArray != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightmapArray>(varGfxLightmapArray, "GfxLightmapArray"); // Size: 12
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
        m_stream.Load<GfxWorldVertexData>(varGfxWorldVertexData, "GfxWorldVertexData"); // Size: 8
    }
    
    if (varGfxWorldVertexData->vertices)
    {
        varGfxWorldVertexData->vertices = m_stream.Alloc<GfxWorldVertex>(4, &(varGfxWorldVertexData->vertices), "GfxWorldVertex");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDraw->vertexCount);
        m_stream.Load<GfxWorldVertex>(varGfxWorldVertexData->vertices, "GfxWorldVertex", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxWorldVertexLayerData(const bool atStreamStart)
{
    assert(varGfxWorldVertexLayerData != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldVertexLayerData>(varGfxWorldVertexLayerData, "GfxWorldVertexLayerData"); // Size: 8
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
    }
    
    if (varGfxLightGrid->rowDataStart)
    {
        varGfxLightGrid->rowDataStart = m_stream.Alloc<std::uint16_t>(2, &(varGfxLightGrid->rowDataStart), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->maxs[varGfxLightGrid->rowAxis] - varGfxLightGrid->mins[varGfxLightGrid->rowAxis] + 1);
        m_stream.Load<std::uint16_t>(varGfxLightGrid->rowDataStart, "std::uint16_t", arrayPointerCount);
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
    }
    
    if (varGfxLightGrid->colors)
    {
        varGfxLightGrid->colors = m_stream.Alloc<GfxCompressedLightGridColors>(4, &(varGfxLightGrid->colors), "GfxCompressedLightGridColors");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightGrid->colorCount);
        m_stream.Load<GfxCompressedLightGridColors>(varGfxLightGrid->colors, "GfxCompressedLightGridColors", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_MaterialMemory(const bool atStreamStart)
{
    assert(varMaterialMemory != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialMemory>(varMaterialMemory, "MaterialMemory"); // Size: 8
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
    }
    
    if (varGfxShadowGeometry->sortedSurfIndex)
    {
        varGfxShadowGeometry->sortedSurfIndex = m_stream.Alloc<std::uint16_t>(2, &(varGfxShadowGeometry->sortedSurfIndex), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxShadowGeometry->surfaceCount);
        m_stream.Load<std::uint16_t>(varGfxShadowGeometry->sortedSurfIndex, "std::uint16_t", arrayPointerCount);
    }
    
    if (varGfxShadowGeometry->smodelIndex)
    {
        varGfxShadowGeometry->smodelIndex = m_stream.Alloc<std::uint16_t>(2, &(varGfxShadowGeometry->smodelIndex), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxShadowGeometry->smodelCount);
        m_stream.Load<std::uint16_t>(varGfxShadowGeometry->smodelIndex, "std::uint16_t", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxLightRegion(const bool atStreamStart)
{
    assert(varGfxLightRegion != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxLightRegion>(varGfxLightRegion, "GfxLightRegion"); // Size: 8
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
    }
    
    if (varGfxLightRegionHull->axis)
    {
        varGfxLightRegionHull->axis = m_stream.Alloc<GfxLightRegionAxis>(4, &(varGfxLightRegionHull->axis), "GfxLightRegionAxis");
        const auto arrayPointerCount = static_cast<size_t>(varGfxLightRegionHull->axisCount);
        m_stream.Load<GfxLightRegionAxis>(varGfxLightRegionHull->axis, "GfxLightRegionAxis", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxWorldDpvsStatic(const bool atStreamStart)
{
    assert(varGfxWorldDpvsStatic != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorldDpvsStatic>(varGfxWorldDpvsStatic, "GfxWorldDpvsStatic"); // Size: 112
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[0])
    {
        varGfxWorldDpvsStatic->smodelVisData[0] = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->smodelVisData[0]), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->smodelVisData[0], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[1])
    {
        varGfxWorldDpvsStatic->smodelVisData[1] = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->smodelVisData[1]), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->smodelVisData[1], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisData[2])
    {
        varGfxWorldDpvsStatic->smodelVisData[2] = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->smodelVisData[2]), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->smodelVisData[2], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[0])
    {
        varGfxWorldDpvsStatic->surfaceVisData[0] = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->surfaceVisData[0]), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->surfaceVisData[0], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[1])
    {
        varGfxWorldDpvsStatic->surfaceVisData[1] = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->surfaceVisData[1]), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->surfaceVisData[1], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisData[2])
    {
        varGfxWorldDpvsStatic->surfaceVisData[2] = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->surfaceVisData[2]), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->surfaceVisData[2], "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->smodelVisDataCameraSaved)
    {
        varGfxWorldDpvsStatic->smodelVisDataCameraSaved = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->smodelVisDataCameraSaved), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->smodelVisDataCameraSaved, "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceVisDataCameraSaved)
    {
        varGfxWorldDpvsStatic->surfaceVisDataCameraSaved = m_stream.Alloc<char>(1, &(varGfxWorldDpvsStatic->surfaceVisDataCameraSaved), "char");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<char>(varGfxWorldDpvsStatic->surfaceVisDataCameraSaved, "char", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->lodData)
    {
        varGfxWorldDpvsStatic->lodData = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->lodData), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(2 * varGfxWorldDpvsStatic->smodelVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->lodData, "raw_uint128", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    if (varGfxWorldDpvsStatic->sortedSurfIndex)
    {
        varGfxWorldDpvsStatic->sortedSurfIndex = m_stream.Alloc<std::uint16_t>(2, &(varGfxWorldDpvsStatic->sortedSurfIndex), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->staticSurfaceCount);
        m_stream.Load<std::uint16_t>(varGfxWorldDpvsStatic->sortedSurfIndex, "std::uint16_t", arrayPointerCount);
    }
    
    if (varGfxWorldDpvsStatic->smodelInsts)
    {
        varGfxWorldDpvsStatic->smodelInsts = m_stream.Alloc<GfxStaticModelInst>(4, &(varGfxWorldDpvsStatic->smodelInsts), "GfxStaticModelInst");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->smodelCount);
        m_stream.Load<GfxStaticModelInst>(varGfxWorldDpvsStatic->smodelInsts, "GfxStaticModelInst", arrayPointerCount);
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
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsStatic->surfaceCastsSunShadow)
    {
        varGfxWorldDpvsStatic->surfaceCastsSunShadow = m_stream.Alloc<raw_uint128>(128, &(varGfxWorldDpvsStatic->surfaceCastsSunShadow), "raw_uint128");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsStatic->surfaceVisDataCount);
        m_stream.Load<raw_uint128>(varGfxWorldDpvsStatic->surfaceCastsSunShadow, "raw_uint128", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_GfxWorld::Load_GfxSurface(const bool atStreamStart)
{
    assert(varGfxSurface != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxSurface>(varGfxSurface, "GfxSurface"); // Size: 80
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
        m_stream.Load<GfxStaticModelDrawInst>(varGfxStaticModelDrawInst, "GfxStaticModelDrawInst"); // Size: 76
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
    }
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntCellBits[0])
    {
        varGfxWorldDpvsDynamic->dynEntCellBits[0] = m_stream.Alloc<unsigned int>(4, &(varGfxWorldDpvsDynamic->dynEntCellBits[0]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsDynamic->dynEntClientWordCount[0] * varGfxWorld->dpvsPlanes.cellCount);
        m_stream.Load<unsigned int>(varGfxWorldDpvsDynamic->dynEntCellBits[0], "unsigned int", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntCellBits[1])
    {
        varGfxWorldDpvsDynamic->dynEntCellBits[1] = m_stream.Alloc<unsigned int>(4, &(varGfxWorldDpvsDynamic->dynEntCellBits[1]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorldDpvsDynamic->dynEntClientWordCount[1] * varGfxWorld->dpvsPlanes.cellCount);
        m_stream.Load<unsigned int>(varGfxWorldDpvsDynamic->dynEntCellBits[1], "unsigned int", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][0])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][0] = m_stream.Alloc<raw_byte16>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][0]), "raw_byte16");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<raw_byte16>(varGfxWorldDpvsDynamic->dynEntVisData[0][0], "raw_byte16", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][1])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][1] = m_stream.Alloc<raw_byte16>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][1]), "raw_byte16");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<raw_byte16>(varGfxWorldDpvsDynamic->dynEntVisData[0][1], "raw_byte16", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[0][2])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[0][2] = m_stream.Alloc<raw_byte16>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[0][2]), "raw_byte16");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[0]);
        m_stream.Load<raw_byte16>(varGfxWorldDpvsDynamic->dynEntVisData[0][2], "raw_byte16", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][0])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][0] = m_stream.Alloc<raw_byte16>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][0]), "raw_byte16");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<raw_byte16>(varGfxWorldDpvsDynamic->dynEntVisData[1][0], "raw_byte16", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][1])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][1] = m_stream.Alloc<raw_byte16>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][1]), "raw_byte16");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<raw_byte16>(varGfxWorldDpvsDynamic->dynEntVisData[1][1], "raw_byte16", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorldDpvsDynamic->dynEntVisData[1][2])
    {
        varGfxWorldDpvsDynamic->dynEntVisData[1][2] = m_stream.Alloc<raw_byte16>(16, &(varGfxWorldDpvsDynamic->dynEntVisData[1][2]), "raw_byte16");
        const auto arrayPointerCount = static_cast<size_t>(32 * varGfxWorldDpvsDynamic->dynEntClientWordCount[1]);
        m_stream.Load<raw_byte16>(varGfxWorldDpvsDynamic->dynEntVisData[1][2], "raw_byte16", arrayPointerCount);
    }
    m_stream.PopBlock();
}

void Loader_GfxWorld::Load_GfxWaterBuffer(const bool atStreamStart)
{
    assert(varGfxWaterBuffer != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWaterBuffer>(varGfxWaterBuffer, "GfxWaterBuffer"); // Size: 8
    }
    
    if (varGfxWaterBuffer->buffer)
    {
        varGfxWaterBuffer->buffer = m_stream.Alloc<vec4_t>(4, &(varGfxWaterBuffer->buffer), "vec4_t");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWaterBuffer->bufferSize / 16);
        m_stream.Load<vec4_t>(varGfxWaterBuffer->buffer, "vec4_t", arrayPointerCount);
    }
}

void Loader_GfxWorld::Load_GfxWorld(const bool atStreamStart)
{
    assert(varGfxWorld != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorld>(varGfxWorld, "GfxWorld"); // Size: 1084
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varGfxWorld->name;
    LoadXString(false);
    
    varXString = &varGfxWorld->baseName;
    LoadXString(false);
    
    varGfxWorldStreamInfo = &varGfxWorld->streamInfo;
    Load_GfxWorldStreamInfo(false);
    
    if (varGfxWorld->skyStartSurfs)
    {
        varGfxWorld->skyStartSurfs = m_stream.Alloc<int>(4, &(varGfxWorld->skyStartSurfs), "int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->skySurfCount);
        m_stream.Load<int>(varGfxWorld->skyStartSurfs, "int", arrayPointerCount);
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
    }
    
    if (varGfxWorld->shadowMapVolumes)
    {
        varGfxWorld->shadowMapVolumes = m_stream.Alloc<GfxShadowMapVolume>(4, &(varGfxWorld->shadowMapVolumes), "GfxShadowMapVolume");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->shadowMapVolumeCount);
        m_stream.Load<GfxShadowMapVolume>(varGfxWorld->shadowMapVolumes, "GfxShadowMapVolume", arrayPointerCount);
    }
    
    if (varGfxWorld->shadowMapVolumePlanes)
    {
        varGfxWorld->shadowMapVolumePlanes = m_stream.Alloc<GfxVolumePlane>(4, &(varGfxWorld->shadowMapVolumePlanes), "GfxVolumePlane");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->shadowMapVolumePlaneCount);
        m_stream.Load<GfxVolumePlane>(varGfxWorld->shadowMapVolumePlanes, "GfxVolumePlane", arrayPointerCount);
    }
    
    if (varGfxWorld->exposureVolumes)
    {
        varGfxWorld->exposureVolumes = m_stream.Alloc<GfxExposureVolume>(4, &(varGfxWorld->exposureVolumes), "GfxExposureVolume");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->exposureVolumeCount);
        m_stream.Load<GfxExposureVolume>(varGfxWorld->exposureVolumes, "GfxExposureVolume", arrayPointerCount);
    }
    
    if (varGfxWorld->exposureVolumePlanes)
    {
        varGfxWorld->exposureVolumePlanes = m_stream.Alloc<GfxVolumePlane>(4, &(varGfxWorld->exposureVolumePlanes), "GfxVolumePlane");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->exposureVolumePlaneCount);
        m_stream.Load<GfxVolumePlane>(varGfxWorld->exposureVolumePlanes, "GfxVolumePlane", arrayPointerCount);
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
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->sceneDynModel)
    {
        varGfxWorld->sceneDynModel = m_stream.Alloc<GfxSceneDynModel4>(4, &(varGfxWorld->sceneDynModel), "GfxSceneDynModel4");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[0]);
        m_stream.Load<GfxSceneDynModel4>(varGfxWorld->sceneDynModel, "GfxSceneDynModel4", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->sceneDynBrush)
    {
        varGfxWorld->sceneDynBrush = m_stream.Alloc<GfxSceneDynBrush>(4, &(varGfxWorld->sceneDynBrush), "GfxSceneDynBrush");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[1]);
        m_stream.Load<GfxSceneDynBrush>(varGfxWorld->sceneDynBrush, "GfxSceneDynBrush", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->primaryLightEntityShadowVis)
    {
        varGfxWorld->primaryLightEntityShadowVis = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->primaryLightEntityShadowVis), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>((varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * 8192);
        m_stream.Load<unsigned int>(varGfxWorld->primaryLightEntityShadowVis, "unsigned int", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->primaryLightDynEntShadowVis[0])
    {
        varGfxWorld->primaryLightDynEntShadowVis[0] = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->primaryLightDynEntShadowVis[0]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[0] * (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1));
        m_stream.Load<unsigned int>(varGfxWorld->primaryLightDynEntShadowVis[0], "unsigned int", arrayPointerCount);
    }
    m_stream.PopBlock();
    
    m_stream.PushBlock(XFILE_BLOCK_RUNTIME);
    if (varGfxWorld->primaryLightDynEntShadowVis[1])
    {
        varGfxWorld->primaryLightDynEntShadowVis[1] = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->primaryLightDynEntShadowVis[1]), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->dpvsDyn.dynEntClientCount[1] * (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1));
        m_stream.Load<unsigned int>(varGfxWorld->primaryLightDynEntShadowVis[1], "unsigned int", arrayPointerCount);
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
    }
    
    if (varGfxWorld->worldLodInfos)
    {
        varGfxWorld->worldLodInfos = m_stream.Alloc<GfxWorldLodInfo>(4, &(varGfxWorld->worldLodInfos), "GfxWorldLodInfo");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->worldLodInfoCount);
        m_stream.Load<GfxWorldLodInfo>(varGfxWorld->worldLodInfos, "GfxWorldLodInfo", arrayPointerCount);
    }
    
    if (varGfxWorld->worldLodSurfaces)
    {
        varGfxWorld->worldLodSurfaces = m_stream.Alloc<unsigned int>(4, &(varGfxWorld->worldLodSurfaces), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->worldLodSurfaceCount);
        m_stream.Load<unsigned int>(varGfxWorld->worldLodSurfaces, "unsigned int", arrayPointerCount);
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
    }
    
    if (varGfxWorld->outdoorBounds)
    {
        varGfxWorld->outdoorBounds = m_stream.Alloc<GfxOutdoorBounds>(4, &(varGfxWorld->outdoorBounds), "GfxOutdoorBounds");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->numOutdoorBounds);
        m_stream.Load<GfxOutdoorBounds>(varGfxWorld->outdoorBounds, "GfxOutdoorBounds", arrayPointerCount);
    }
    
    if (varGfxWorld->heroLights)
    {
        varGfxWorld->heroLights = m_stream.Alloc<GfxHeroLight>(4, &(varGfxWorld->heroLights), "GfxHeroLight");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->heroLightCount);
        m_stream.Load<GfxHeroLight>(varGfxWorld->heroLights, "GfxHeroLight", arrayPointerCount);
    }
    
    if (varGfxWorld->heroLightTree)
    {
        varGfxWorld->heroLightTree = m_stream.Alloc<GfxHeroLightTree>(4, &(varGfxWorld->heroLightTree), "GfxHeroLightTree");
        const auto arrayPointerCount = static_cast<size_t>(varGfxWorld->heroLightTreeCount);
        m_stream.Load<GfxHeroLightTree>(varGfxWorld->heroLightTree, "GfxHeroLightTree", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_GfxWorld::LoadPtr_GfxWorld(const bool atStreamStart)
{
    assert(varGfxWorldPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxWorld*>(varGfxWorldPtr, "GfxWorld*");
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







using namespace T5;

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
    }
}

void Loader_Glasses::Load_GlassDef(const bool atStreamStart)
{
    assert(varGlassDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GlassDef>(varGlassDef, "GlassDef"); // Size: 60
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
    
    m_stream.PopBlock();
}

void Loader_Glasses::LoadPtr_Glasses(const bool atStreamStart)
{
    assert(varGlassesPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Glasses*>(varGlassesPtr, "Glasses*");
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











using namespace T5;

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











using namespace T5;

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







using namespace T5;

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
        m_stream.Load<MaterialInfo>(varMaterialInfo, "MaterialInfo"); // Size: 40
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
        m_stream.Load<water_t>(varwater_t, "water_t"); // Size: 68
    }
    
    if (varwater_t->H0)
    {
        varwater_t->H0 = m_stream.Alloc<complex_s>(4, &(varwater_t->H0), "complex_s");
        const auto arrayPointerCount = static_cast<size_t>(varwater_t->N * varwater_t->M);
        m_stream.Load<complex_s>(varwater_t->H0, "complex_s", arrayPointerCount);
    }
    
    if (varwater_t->wTerm)
    {
        varwater_t->wTerm = m_stream.Alloc<float>(4, &(varwater_t->wTerm), "float");
        const auto arrayPointerCount = static_cast<size_t>(varwater_t->N * varwater_t->M);
        m_stream.Load<float>(varwater_t->wTerm, "float", arrayPointerCount);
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
        m_stream.Load<Material>(varMaterial, "Material"); // Size: 192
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











using namespace T5;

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
    varMaterialPixelShader = nullptr;
    varMaterialPixelShaderProgram = nullptr;
    varGfxPixelShaderLoadDef = nullptr;
    varMaterialShaderArgument = nullptr;
    varMaterialArgumentDef = nullptr;
    varMaterialTechniquePtr = nullptr;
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

void Loader_MaterialTechniqueSet::LoadArray_MaterialPass(const bool atStreamStart, const size_t count)
{
    assert(varMaterialPass != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPass>(varMaterialPass, "MaterialPass", count);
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
        m_stream.Load<MaterialPass>(varMaterialPass, "MaterialPass"); // Size: 20
    }
    
    if (varMaterialPass->vertexDecl)
    {
        const auto zonePtrType = GetZonePointerType(varMaterialPass->vertexDecl);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterialPass->vertexDecl = m_stream.Alloc<MaterialVertexDeclaration>(4, &(varMaterialPass->vertexDecl), "MaterialVertexDeclaration");
            m_stream.Load<MaterialVertexDeclaration>(varMaterialPass->vertexDecl, "MaterialVertexDeclaration");
        }
        else
        {
            varMaterialPass->vertexDecl = m_stream.ConvertOffsetToPointerNative(varMaterialPass->vertexDecl);
        }
    }
    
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
        const auto zonePtrType = GetZonePointerType(varMaterialPass->pixelShader);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varMaterialPass->pixelShader = m_stream.Alloc<MaterialPixelShader>(4, &(varMaterialPass->pixelShader), "MaterialPixelShader");
            varMaterialPixelShader = varMaterialPass->pixelShader;
            Load_MaterialPixelShader(true);
        }
        else
        {
            varMaterialPass->pixelShader = m_stream.ConvertOffsetToPointerNative(varMaterialPass->pixelShader);
        }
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
    }
    
    varGfxVertexShaderLoadDef = &varMaterialVertexShaderProgram->loadDef;
    Load_GfxVertexShaderLoadDef(false);
}

void Loader_MaterialTechniqueSet::Load_GfxVertexShaderLoadDef(const bool atStreamStart)
{
    assert(varGfxVertexShaderLoadDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxVertexShaderLoadDef>(varGfxVertexShaderLoadDef, "GfxVertexShaderLoadDef"); // Size: 8
    }
    
    if (varGfxVertexShaderLoadDef->program)
    {
        varGfxVertexShaderLoadDef->program = m_stream.Alloc<unsigned int>(4, &(varGfxVertexShaderLoadDef->program), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxVertexShaderLoadDef->programSize);
        m_stream.Load<unsigned int>(varGfxVertexShaderLoadDef->program, "unsigned int", arrayPointerCount);
    }
}

void Loader_MaterialTechniqueSet::Load_MaterialPixelShader(const bool atStreamStart)
{
    assert(varMaterialPixelShader != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPixelShader>(varMaterialPixelShader, "MaterialPixelShader"); // Size: 16
    }
    
    varXString = &varMaterialPixelShader->name;
    LoadXString(false);
    
    varMaterialPixelShaderProgram = &varMaterialPixelShader->prog;
    Load_MaterialPixelShaderProgram(false);
}

void Loader_MaterialTechniqueSet::Load_MaterialPixelShaderProgram(const bool atStreamStart)
{
    assert(varMaterialPixelShaderProgram != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialPixelShaderProgram>(varMaterialPixelShaderProgram, "MaterialPixelShaderProgram"); // Size: 12
    }
    
    varGfxPixelShaderLoadDef = &varMaterialPixelShaderProgram->loadDef;
    Load_GfxPixelShaderLoadDef(false);
}

void Loader_MaterialTechniqueSet::Load_GfxPixelShaderLoadDef(const bool atStreamStart)
{
    assert(varGfxPixelShaderLoadDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<GfxPixelShaderLoadDef>(varGfxPixelShaderLoadDef, "GfxPixelShaderLoadDef"); // Size: 8
    }
    
    if (varGfxPixelShaderLoadDef->program)
    {
        varGfxPixelShaderLoadDef->program = m_stream.Alloc<unsigned int>(4, &(varGfxPixelShaderLoadDef->program), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varGfxPixelShaderLoadDef->programSize);
        m_stream.Load<unsigned int>(varGfxPixelShaderLoadDef->program, "unsigned int", arrayPointerCount);
    }
}

void Loader_MaterialTechniqueSet::Load_MaterialShaderArgument(const bool atStreamStart)
{
    assert(varMaterialShaderArgument != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialShaderArgument>(varMaterialShaderArgument, "MaterialShaderArgument"); // Size: 8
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
    }
    
    if (varMaterialShaderArgument->type == MTL_ARG_LITERAL_VERTEX_CONST || varMaterialShaderArgument->type == MTL_ARG_LITERAL_PIXEL_CONST)
    {
        if (varMaterialArgumentDef->literalConst)
        {
            const auto zonePtrType = GetZonePointerType(varMaterialArgumentDef->literalConst);
            if (zonePtrType == ZonePointerType::FOLLOWING)
            {
                varMaterialArgumentDef->literalConst = m_stream.Alloc<const float[4]>(4, &(varMaterialArgumentDef->literalConst), "const float[4]");
                m_stream.Load<const float[4]>(varMaterialArgumentDef->literalConst, "const float[4]");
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
        m_stream.Load<MaterialTechniqueSet>(varMaterialTechniqueSet, "MaterialTechniqueSet"); // Size: 528
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varMaterialTechniqueSet->name;
    LoadXString(false);
    
    varMaterialTechniquePtr = varMaterialTechniqueSet->techniques;
    LoadPtrArray_MaterialTechnique(false, 130);
    
    m_stream.PopBlock();
}

void Loader_MaterialTechniqueSet::LoadPtr_MaterialTechniqueSet(const bool atStreamStart)
{
    assert(varMaterialTechniqueSetPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<MaterialTechniqueSet*>(varMaterialTechniqueSetPtr, "MaterialTechniqueSet*");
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






using namespace T5;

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
        m_stream.Load<windowDef_t>(varwindowDef_t, "windowDef_t"); // Size: 164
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
        m_stream.Load<itemDef_s>(varitemDef_s, "itemDef_s"); // Size: 272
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
        m_stream.Load<textDef_s>(vartextDef_s, "textDef_s"); // Size: 68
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
        }
    }
}

void Loader_menuDef_t::Load_focusItemDef_s(const bool atStreamStart)
{
    assert(varfocusItemDef_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<focusItemDef_s>(varfocusItemDef_s, "focusItemDef_s"); // Size: 24
    }
    
    varXString = &varfocusItemDef_s->mouseEnterText;
    LoadXString(false);
    
    varXString = &varfocusItemDef_s->mouseExitText;
    LoadXString(false);
    
    varXString = &varfocusItemDef_s->mouseEnter;
    LoadXString(false);
    
    varXString = &varfocusItemDef_s->mouseExit;
    LoadXString(false);
    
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
        m_stream.Load<listBoxDef_s>(varlistBoxDef_s, "listBoxDef_s"); // Size: 668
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
        m_stream.Load<menuDef_t>(varmenuDef_t, "menuDef_t"); // Size: 400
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






using namespace T5;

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











using namespace T5;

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
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varPackIndex->name;
    LoadXString(false);
    
    if (varPackIndex->entries)
    {
        varPackIndex->entries = m_stream.Alloc<PackIndexEntry>(4, &(varPackIndex->entries), "PackIndexEntry");
        const auto arrayPointerCount = static_cast<size_t>(varPackIndex->header.count);
        m_stream.Load<PackIndexEntry>(varPackIndex->entries, "PackIndexEntry", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_PackIndex::LoadPtr_PackIndex(const bool atStreamStart)
{
    assert(varPackIndexPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PackIndex*>(varPackIndexPtr, "PackIndex*");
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






using namespace T5;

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











using namespace T5;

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











using namespace T5;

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











using namespace T5;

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
    }
    
    if (varsnd_asset->seek_table)
    {
        varsnd_asset->seek_table = m_stream.Alloc<unsigned int>(4, &(varsnd_asset->seek_table), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varsnd_asset->seek_table_count);
        m_stream.Load<unsigned int>(varsnd_asset->seek_table, "unsigned int", arrayPointerCount);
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
        m_stream.Load<StreamedSound>(varStreamedSound, "StreamedSound"); // Size: 8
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
    }
    
    if (varSndBank->radverbs)
    {
        varSndBank->radverbs = m_stream.Alloc<snd_radverb>(4, &(varSndBank->radverbs), "snd_radverb");
        const auto arrayPointerCount = static_cast<size_t>(varSndBank->radverbCount);
        m_stream.Load<snd_radverb>(varSndBank->radverbs, "snd_radverb", arrayPointerCount);
    }
    
    if (varSndBank->snapshots)
    {
        varSndBank->snapshots = m_stream.Alloc<snd_snapshot>(4, &(varSndBank->snapshots), "snd_snapshot");
        const auto arrayPointerCount = static_cast<size_t>(varSndBank->snapshotCount);
        m_stream.Load<snd_snapshot>(varSndBank->snapshots, "snd_snapshot", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_SndBank::LoadPtr_SndBank(const bool atStreamStart)
{
    assert(varSndBankPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndBank*>(varSndBankPtr, "SndBank*");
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











using namespace T5;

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
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varSndDriverGlobals->name;
    LoadXString(false);
    
    if (varSndDriverGlobals->groups)
    {
        varSndDriverGlobals->groups = m_stream.Alloc<snd_group>(4, &(varSndDriverGlobals->groups), "snd_group");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->groupCount);
        m_stream.Load<snd_group>(varSndDriverGlobals->groups, "snd_group", arrayPointerCount);
    }
    
    if (varSndDriverGlobals->curves)
    {
        varSndDriverGlobals->curves = m_stream.Alloc<snd_curve>(4, &(varSndDriverGlobals->curves), "snd_curve");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->curveCount);
        m_stream.Load<snd_curve>(varSndDriverGlobals->curves, "snd_curve", arrayPointerCount);
    }
    
    if (varSndDriverGlobals->pans)
    {
        varSndDriverGlobals->pans = m_stream.Alloc<snd_pan>(4, &(varSndDriverGlobals->pans), "snd_pan");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->panCount);
        m_stream.Load<snd_pan>(varSndDriverGlobals->pans, "snd_pan", arrayPointerCount);
    }
    
    if (varSndDriverGlobals->snapshotGroups)
    {
        varSndDriverGlobals->snapshotGroups = m_stream.Alloc<snd_snapshot_group>(1, &(varSndDriverGlobals->snapshotGroups), "snd_snapshot_group");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->snapshotGroupCount);
        m_stream.Load<snd_snapshot_group>(varSndDriverGlobals->snapshotGroups, "snd_snapshot_group", arrayPointerCount);
    }
    
    if (varSndDriverGlobals->contexts)
    {
        varSndDriverGlobals->contexts = m_stream.Alloc<snd_context>(4, &(varSndDriverGlobals->contexts), "snd_context");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->contextCount);
        m_stream.Load<snd_context>(varSndDriverGlobals->contexts, "snd_context", arrayPointerCount);
    }
    
    if (varSndDriverGlobals->masters)
    {
        varSndDriverGlobals->masters = m_stream.Alloc<snd_master>(4, &(varSndDriverGlobals->masters), "snd_master");
        const auto arrayPointerCount = static_cast<size_t>(varSndDriverGlobals->masterCount);
        m_stream.Load<snd_master>(varSndDriverGlobals->masters, "snd_master", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_SndDriverGlobals::LoadPtr_SndDriverGlobals(const bool atStreamStart)
{
    assert(varSndDriverGlobalsPtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<SndDriverGlobals*>(varSndDriverGlobalsPtr, "SndDriverGlobals*");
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











using namespace T5;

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
    }
    
    if (varsnd_asset->seek_table)
    {
        varsnd_asset->seek_table = m_stream.Alloc<unsigned int>(4, &(varsnd_asset->seek_table), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varsnd_asset->seek_table_count);
        m_stream.Load<unsigned int>(varsnd_asset->seek_table, "unsigned int", arrayPointerCount);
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
        m_stream.Load<StreamedSound>(varStreamedSound, "StreamedSound"); // Size: 8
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
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varSndPatch->name;
    LoadXString(false);
    
    if (varSndPatch->elements)
    {
        varSndPatch->elements = m_stream.Alloc<unsigned int>(4, &(varSndPatch->elements), "unsigned int");
        const auto arrayPointerCount = static_cast<size_t>(varSndPatch->elementCount);
        m_stream.Load<unsigned int>(varSndPatch->elements, "unsigned int", arrayPointerCount);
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











using namespace T5;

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
        varStringTable->cellIndex = m_stream.Alloc<std::int16_t>(2, &(varStringTable->cellIndex), "std::int16_t");
        const auto arrayPointerCount = static_cast<size_t>(varStringTable->columnCount * varStringTable->rowCount);
        m_stream.Load<std::int16_t>(varStringTable->cellIndex, "std::int16_t", arrayPointerCount);
    }
    
    m_stream.PopBlock();
}

void Loader_StringTable::LoadPtr_StringTable(const bool atStreamStart)
{
    assert(varStringTablePtr != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<StringTable*>(varStringTablePtr, "StringTable*");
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







// Referenced Assets:








using namespace T5;

Loader_WeaponVariantDef::Loader_WeaponVariantDef(Zone& zone, ZoneInputStream& stream)
    : AssetLoader(AssetWeapon::EnumEntry, zone, stream)
{
    m_asset_info = nullptr;
    varWeaponVariantDef = nullptr;
    varWeaponVariantDefPtr = nullptr;
    
    varWeaponDef = nullptr;
    varFlameTable = nullptr;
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
            LoadXStringArray(true, SURF_TYPE_NUM);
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
            const auto arrayPointerCount = static_cast<size_t>(SURF_TYPE_NUM);
            m_stream.Load<float>(varWeaponDef->parallelBounce, "float", arrayPointerCount);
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
            const auto arrayPointerCount = static_cast<size_t>(SURF_TYPE_NUM);
            m_stream.Load<float>(varWeaponDef->perpendicularBounce, "float", arrayPointerCount);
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
            const auto arrayPointerCount = static_cast<size_t>(HITLOC_COUNT);
            m_stream.Load<float>(varWeaponDef->locationDamageMultipliers, "float", arrayPointerCount);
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
}

void Loader_WeaponVariantDef::Load_FlameTable(const bool atStreamStart)
{
    assert(varFlameTable != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<FlameTable>(varFlameTable, "FlameTable"); // Size: 476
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
    
    varXString = &varFlameTable->flameOffLoopSound;
    LoadXString(false);
    
    varXString = &varFlameTable->flameIgniteSound;
    LoadXString(false);
    
    varXString = &varFlameTable->flameOnLoopSound;
    LoadXString(false);
    
    varXString = &varFlameTable->flameCooldownSound;
    LoadXString(false);
}

void Loader_WeaponVariantDef::Load_WeaponVariantDef(const bool atStreamStart)
{
    assert(varWeaponVariantDef != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<WeaponVariantDef>(varWeaponVariantDef, "WeaponVariantDef"); // Size: 228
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
            LoadXStringArray(true, NUM_WEAP_ANIMS);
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











using namespace T5;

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
    }
}

void Loader_XAnimParts::Load_XAnimDeltaPart(const bool atStreamStart)
{
    assert(varXAnimDeltaPart != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimDeltaPart>(varXAnimDeltaPart, "XAnimDeltaPart"); // Size: 8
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
    }
}

void Loader_XAnimParts::Load_XAnimPartTransFrames(const bool atStreamStart)
{
    assert(varXAnimPartTransFrames != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimPartTransFrames>(varXAnimPartTransFrames, "XAnimPartTransFrames", offsetof(XAnimPartTransFrames, indices));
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
        m_stream.Load<std::uint16_t>(varXAnimDynamicIndicesTrans->_2, "std::uint16_t", varXAnimPartTrans->size + 1);
    }
}

void Loader_XAnimParts::Load_XAnimDynamicFrames(const bool atStreamStart)
{
    assert(varXAnimDynamicFrames != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimDynamicFrames>(varXAnimDynamicFrames, "XAnimDynamicFrames"); // Size: 4
    }
    
    if (varXAnimPartTrans->smallTrans)
    {
        if (varXAnimDynamicFrames->_1)
        {
            varXAnimDynamicFrames->_1 = m_stream.Alloc<ByteVec>(1, &(varXAnimDynamicFrames->_1), "ByteVec");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimPartTrans->size + 1);
            m_stream.Load<ByteVec>(varXAnimDynamicFrames->_1, "ByteVec", arrayPointerCount);
        }
    }
    else
    {
        if (varXAnimDynamicFrames->_2)
        {
            varXAnimDynamicFrames->_2 = m_stream.Alloc<UShortVec>(4, &(varXAnimDynamicFrames->_2), "UShortVec");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimPartTrans->size + 1);
            m_stream.Load<UShortVec>(varXAnimDynamicFrames->_2, "UShortVec", arrayPointerCount);
        }
    }
}

void Loader_XAnimParts::Load_XAnimDeltaPartQuat(const bool atStreamStart)
{
    assert(varXAnimDeltaPartQuat != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimDeltaPartQuat>(varXAnimDeltaPartQuat, "XAnimDeltaPartQuat", offsetof(XAnimDeltaPartQuat, u));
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
    }
}

void Loader_XAnimParts::Load_XAnimDeltaPartQuatDataFrames(const bool atStreamStart)
{
    assert(varXAnimDeltaPartQuatDataFrames != nullptr);
    
    if (atStreamStart)
    {
        m_stream.LoadPartial<XAnimDeltaPartQuatDataFrames>(varXAnimDeltaPartQuatDataFrames, "XAnimDeltaPartQuatDataFrames", offsetof(XAnimDeltaPartQuatDataFrames, indices));
    }
    
    varXAnimDynamicIndicesQuat = &varXAnimDeltaPartQuatDataFrames->indices;
    Load_XAnimDynamicIndicesQuat(true);
    
    if (varXAnimDeltaPartQuatDataFrames->frames)
    {
        varXAnimDeltaPartQuatDataFrames->frames = m_stream.Alloc<XQuat2>(4, &(varXAnimDeltaPartQuatDataFrames->frames), "XQuat2");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimDeltaPartQuat->size + 1);
        m_stream.Load<XQuat2>(varXAnimDeltaPartQuatDataFrames->frames, "XQuat2", arrayPointerCount);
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
        m_stream.Load<std::uint16_t>(varXAnimDynamicIndicesQuat->_2, "std::uint16_t", varXAnimDeltaPartQuat->size + 1);
    }
}

void Loader_XAnimParts::Load_XAnimIndices(const bool atStreamStart)
{
    assert(varXAnimIndices != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimIndices>(varXAnimIndices, "XAnimIndices"); // Size: 4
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
            varXAnimIndices->_2 = m_stream.Alloc<std::uint16_t>(2, &(varXAnimIndices->_2), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->indexCount);
            m_stream.Load<std::uint16_t>(varXAnimIndices->_2, "std::uint16_t", arrayPointerCount);
        }
    }
}

void Loader_XAnimParts::Load_XAnimParts(const bool atStreamStart)
{
    assert(varXAnimParts != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XAnimParts>(varXAnimParts, "XAnimParts"); // Size: 104
    }
    
    m_stream.PushBlock(XFILE_BLOCK_VIRTUAL);
    
    varXString = &varXAnimParts->name;
    LoadXString(false);
    
    if (varXAnimParts->names)
    {
        varXAnimParts->names = m_stream.Alloc<std::uint16_t>(2, &(varXAnimParts->names), "std::uint16_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->boneCount[9]);
        m_stream.Load<std::uint16_t>(varXAnimParts->names, "std::uint16_t", arrayPointerCount);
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
        varXAnimParts->dataShort = m_stream.Alloc<std::int16_t>(2, &(varXAnimParts->dataShort), "std::int16_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataShortCount);
        m_stream.Load<std::int16_t>(varXAnimParts->dataShort, "std::int16_t", arrayPointerCount);
    }
    
    if (varXAnimParts->dataInt)
    {
        varXAnimParts->dataInt = m_stream.Alloc<int>(4, &(varXAnimParts->dataInt), "int");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->dataIntCount);
        m_stream.Load<int>(varXAnimParts->dataInt, "int", arrayPointerCount);
    }
    
    if (varXAnimParts->randomDataShort)
    {
        varXAnimParts->randomDataShort = m_stream.Alloc<std::int16_t>(2, &(varXAnimParts->randomDataShort), "std::int16_t");
        const auto arrayPointerCount = static_cast<size_t>(varXAnimParts->randomDataShortCount);
        m_stream.Load<std::int16_t>(varXAnimParts->randomDataShort, "std::int16_t", arrayPointerCount);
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











using namespace T5;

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








using namespace T5;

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
    varXModelCollSurf_s = nullptr;
    varXModelStreamInfo = nullptr;
    varCollmap = nullptr;
    varPhysGeomList = nullptr;
    varPhysGeomInfo16 = nullptr;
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
    }
    
    auto* var = varXRigidVertList;
    for (size_t index = 0; index < count; index++)
    {
        varXRigidVertList = var;
        Load_XRigidVertList(false);
        var++;
    }
}

void Loader_XModel::LoadArray_XModelCollSurf_s(const bool atStreamStart, const size_t count)
{
    assert(varXModelCollSurf_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelCollSurf_s>(varXModelCollSurf_s, "XModelCollSurf_s", count);
    }
    
    auto* var = varXModelCollSurf_s;
    for (size_t index = 0; index < count; index++)
    {
        varXModelCollSurf_s = var;
        Load_XModelCollSurf_s(false);
        var++;
    }
}

void Loader_XModel::LoadArray_Collmap(const bool atStreamStart, const size_t count)
{
    assert(varCollmap != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Collmap>(varCollmap, "Collmap", count);
    }
    
    auto* var = varCollmap;
    for (size_t index = 0; index < count; index++)
    {
        varCollmap = var;
        Load_Collmap(false);
        var++;
    }
}

void Loader_XModel::LoadArray_PhysGeomInfo16(const bool atStreamStart, const size_t count)
{
    assert(varPhysGeomInfo16 != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysGeomInfo>(varPhysGeomInfo16, "PhysGeomInfo", count);
    }
    
    auto* var = varPhysGeomInfo16;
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
        m_stream.Load<XSurface>(varXSurface, "XSurface"); // Size: 68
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
    }
    
    if (varXSurfaceVertexInfo->vertsBlend)
    {
        const auto zonePtrType = GetZonePointerType(varXSurfaceVertexInfo->vertsBlend);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varXSurfaceVertexInfo->vertsBlend = m_stream.Alloc<std::uint16_t>(2, &(varXSurfaceVertexInfo->vertsBlend), "std::uint16_t");
            const auto arrayPointerCount = static_cast<size_t>(varXSurfaceVertexInfo->vertCount[0] + 3 * varXSurfaceVertexInfo->vertCount[1] + 5 * varXSurfaceVertexInfo->vertCount[2] + 7 * varXSurfaceVertexInfo->vertCount[3]);
            m_stream.Load<std::uint16_t>(varXSurfaceVertexInfo->vertsBlend, "std::uint16_t", arrayPointerCount);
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
        }
        else
        {
            varXSurfaceVertexInfo->tensionData = m_stream.ConvertOffsetToPointerNative(varXSurfaceVertexInfo->tensionData);
        }
    }
}

void Loader_XModel::Load_XRigidVertList(const bool atStreamStart)
{
    assert(varXRigidVertList != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XRigidVertList>(varXRigidVertList, "XRigidVertList"); // Size: 12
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
    }
    
    if (varXSurfaceCollisionTree->nodes)
    {
        varXSurfaceCollisionTree->nodes = m_stream.Alloc<XSurfaceCollisionNode>(16, &(varXSurfaceCollisionTree->nodes), "XSurfaceCollisionNode");
        const auto arrayPointerCount = static_cast<size_t>(varXSurfaceCollisionTree->nodeCount);
        m_stream.Load<XSurfaceCollisionNode>(varXSurfaceCollisionTree->nodes, "XSurfaceCollisionNode", arrayPointerCount);
    }
    
    if (varXSurfaceCollisionTree->leafs)
    {
        varXSurfaceCollisionTree->leafs = m_stream.Alloc<XSurfaceCollisionLeaf>(2, &(varXSurfaceCollisionTree->leafs), "XSurfaceCollisionLeaf");
        const auto arrayPointerCount = static_cast<size_t>(varXSurfaceCollisionTree->leafCount);
        m_stream.Load<XSurfaceCollisionLeaf>(varXSurfaceCollisionTree->leafs, "XSurfaceCollisionLeaf", arrayPointerCount);
    }
}

void Loader_XModel::Load_XModelCollSurf_s(const bool atStreamStart)
{
    assert(varXModelCollSurf_s != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelCollSurf_s>(varXModelCollSurf_s, "XModelCollSurf_s"); // Size: 44
    }
    
    if (varXModelCollSurf_s->collTris)
    {
        varXModelCollSurf_s->collTris = m_stream.Alloc<XModelCollTri_s>(4, &(varXModelCollSurf_s->collTris), "XModelCollTri_s");
        const auto arrayPointerCount = static_cast<size_t>(varXModelCollSurf_s->numCollTris);
        m_stream.Load<XModelCollTri_s>(varXModelCollSurf_s->collTris, "XModelCollTri_s", arrayPointerCount);
    }
}

void Loader_XModel::Load_XModelStreamInfo(const bool atStreamStart)
{
    assert(varXModelStreamInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<XModelStreamInfo>(varXModelStreamInfo, "XModelStreamInfo"); // Size: 4
    }
    
    if (varXModelStreamInfo->highMipBounds)
    {
        varXModelStreamInfo->highMipBounds = m_stream.Alloc<XModelHighMipBounds>(4, &(varXModelStreamInfo->highMipBounds), "XModelHighMipBounds");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numsurfs);
        m_stream.Load<XModelHighMipBounds>(varXModelStreamInfo->highMipBounds, "XModelHighMipBounds", arrayPointerCount);
    }
}

void Loader_XModel::Load_Collmap(const bool atStreamStart)
{
    assert(varCollmap != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<Collmap>(varCollmap, "Collmap"); // Size: 4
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
    }
    
    if (varPhysGeomList->geoms)
    {
        varPhysGeomList->geoms = m_stream.Alloc<PhysGeomInfo16>(16, &(varPhysGeomList->geoms), "PhysGeomInfo16");
        const auto arrayPointerCount = static_cast<size_t>(varPhysGeomList->count);
        varPhysGeomInfo16 = varPhysGeomList->geoms;
        LoadArray_PhysGeomInfo16(true, arrayPointerCount);
    }
}

void Loader_XModel::Load_PhysGeomInfo(const bool atStreamStart)
{
    assert(varPhysGeomInfo != nullptr);
    
    if (atStreamStart)
    {
        m_stream.Load<PhysGeomInfo>(varPhysGeomInfo, "PhysGeomInfo"); // Size: 68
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
            varBrushWrapper->verts = m_stream.Alloc<vec3_t>(4, &(varBrushWrapper->verts), "vec3_t");
            const auto arrayPointerCount = static_cast<size_t>(varBrushWrapper->numverts);
            m_stream.Load<vec3_t>(varBrushWrapper->verts, "vec3_t", arrayPointerCount);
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
    }
    
    if (varcbrushside_t->plane)
    {
        const auto zonePtrType = GetZonePointerType(varcbrushside_t->plane);
        if (zonePtrType == ZonePointerType::FOLLOWING)
        {
            varcbrushside_t->plane = m_stream.Alloc<cplane_s>(4, &(varcbrushside_t->plane), "cplane_s");
            m_stream.Load<cplane_s>(varcbrushside_t->plane, "cplane_s");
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
        m_stream.Load<XModel>(varXModel, "XModel"); // Size: 252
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
        varXModelCollSurf_s = varXModel->collSurfs;
        LoadArray_XModelCollSurf_s(true, arrayPointerCount);
    }
    
    if (varXModel->boneInfo)
    {
        varXModel->boneInfo = m_stream.Alloc<XBoneInfo>(4, &(varXModel->boneInfo), "XBoneInfo");
        const auto arrayPointerCount = static_cast<size_t>(varXModel->numBones);
        m_stream.Load<XBoneInfo>(varXModel->boneInfo, "XBoneInfo", arrayPointerCount);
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
case ASSET_TYPE_TECHNIQUE_SET: Loader_MaterialTechniqueSet(z,stream).Load(&a->header.techniqueSet);break;
case ASSET_TYPE_IMAGE: Loader_GfxImage(z,stream).Load(&a->header.image);break;
case ASSET_TYPE_SOUND: Loader_SndBank(z,stream).Load(&a->header.sound);break;
case ASSET_TYPE_SOUND_PATCH: Loader_SndPatch(z,stream).Load(&a->header.soundPatch);break;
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
case ASSET_TYPE_WEAPON: Loader_WeaponVariantDef(z,stream).Load(&a->header.weapon);break;
case ASSET_TYPE_SNDDRIVER_GLOBALS: Loader_SndDriverGlobals(z,stream).Load(&a->header.sndDriverGlobals);break;
case ASSET_TYPE_FX: Loader_FxEffectDef(z,stream).Load(&a->header.fx);break;
case ASSET_TYPE_IMPACT_FX: Loader_FxImpactTable(z,stream).Load(&a->header.impactFx);break;
case ASSET_TYPE_RAWFILE: Loader_RawFile(z,stream).Load(&a->header.rawfile);break;
case ASSET_TYPE_STRINGTABLE: Loader_StringTable(z,stream).Load(&a->header.stringTable);break;
case ASSET_TYPE_PACK_INDEX: Loader_PackIndex(z,stream).Load(&a->header.packIndex);break;
case ASSET_TYPE_XGLOBALS: Loader_XGlobals(z,stream).Load(&a->header.xGlobals);break;
case ASSET_TYPE_DDL: Loader_ddlRoot_t(z,stream).Load(&a->header.ddlRoot);break;
case ASSET_TYPE_GLASSES: Loader_Glasses(z,stream).Load(&a->header.glasses);break;
case ASSET_TYPE_EMBLEMSET: Loader_EmblemSet(z,stream).Load(&a->header.emblemSet);break;
    default: require(false,i,a->type);
   }
   require(depth==1&&active==4,depth,active);
 }
 stream.PopBlock();
 for(u n=0;n<7;n++)event(11,n,pos[n],peak[n],limit[n],0,0);
 event(12,idx,delayed,high,0,0,0);
 return idx;
}
