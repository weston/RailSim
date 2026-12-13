"""Unreal editor script. Only writes the generated /Game/RailMaterials folder."""
from pathlib import Path
import unreal as ue

ROOT = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir())) / "Art"
DEST = "/Game/RailMaterials"
tools = ue.AssetToolsHelpers.get_asset_tools()
assets = ue.EditorAssetLibrary
graphs = ue.MaterialEditingLibrary
props = ue.MaterialProperty
assets.make_directory(DEST)


def texture(prefix, suffix):
    name = f"{prefix}_{suffix}_1k" if suffix else prefix
    path = DEST + "/" + name
    if not assets.does_asset_exist(path):
        task = ue.AssetImportTask()
        for key, value in dict(filename=str(ROOT / (name + (".jpg" if suffix else ".png"))), destination_path=DEST,
                               automated=True, save=True, replace_existing=False).items():
            task.set_editor_property(key, value)
        tools.import_asset_tasks([task])
    result = assets.load_asset(path)
    if result is None:
        raise RuntimeError(f"Could not import {name}")
    if suffix and suffix != "diff":
        result.set_editor_property("srgb", False)
        compression = ue.TextureCompressionSettings
        result.set_editor_property("compression_settings", compression.TC_NORMALMAP if suffix == "nor_dx" else compression.TC_MASKS)
        assets.save_loaded_asset(result)
    return result


def make(name, surface=None):
    path = DEST + "/" + name
    if assets.does_asset_exist(path):
        mat = assets.load_asset(path)
        graphs.delete_all_material_expressions(mat)
    else:
        mat = tools.create_asset(name, DEST, ue.Material, ue.MaterialFactoryNew())
    mat.set_editor_property("two_sided", True)
    glass, leaves = name == "M_Glass", name in ("M_Needles","M_Crown","M_Meadow")
    if glass:
        mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_TRANSLUCENT)
        mat.set_editor_property("translucency_lighting_mode", ue.TranslucencyLightingMode.TLM_SURFACE_PER_PIXEL_LIGHTING)
    if leaves:
        mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_MASKED)
        mat.set_editor_property("opacity_mask_clip_value", 0.28)
    row = 0

    def connect(kind, prop, **values):
        nonlocal row
        node = graphs.create_material_expression(mat, kind, -480, row)
        row += 235
        for key, value in values.items():
            node.set_editor_property(key, value)
        if not graphs.connect_material_property(node, "", prop):
            raise RuntimeError(f"Cannot connect {prop} on {name}")

    def scalar(prop, key, value):
        connect(ue.MaterialExpressionScalarParameter, prop, parameter_name=key, default_value=value)

    def sample(prop, suffix, sampler):
        connect(ue.MaterialExpressionTextureSample, prop, texture=texture(surface, suffix), sampler_type=sampler)

    if name in ("M_Aobane", "M_Midori", "M_Hinode", "M_Panel", "M_Fixtures"):
        sample(props.MP_BASE_COLOR, "", ue.MaterialSamplerType.SAMPLERTYPE_COLOR)
        sample(props.MP_EMISSIVE_COLOR, "", ue.MaterialSamplerType.SAMPLERTYPE_COLOR)
    elif surface:
        types = ue.MaterialSamplerType
        sample(props.MP_BASE_COLOR, "diff", types.SAMPLERTYPE_COLOR)
        if leaves:
            sample(props.MP_OPACITY_MASK, "alpha", types.SAMPLERTYPE_MASKS)
            scalar(props.MP_ROUGHNESS, "Roughness", 0.9)
        else:
            sample(props.MP_NORMAL, "nor_dx", types.SAMPLERTYPE_NORMAL)
            sample(props.MP_ROUGHNESS, "rough", types.SAMPLERTYPE_MASKS)
    else:
        connect(ue.MaterialExpressionVectorParameter, props.MP_BASE_COLOR, parameter_name="Tint",
                default_value=ue.LinearColor(0.5, 0.5, 0.5, 1))
        connect(ue.MaterialExpressionVectorParameter, props.MP_EMISSIVE_COLOR, parameter_name="Emission",
                default_value=ue.LinearColor(0, 0, 0, 1))
        scalar(props.MP_METALLIC, "Metallic", 0.2)
        scalar(props.MP_ROUGHNESS, "Roughness", 0.3)
        if glass:
            scalar(props.MP_OPACITY, "Opacity", 0.28)
    graphs.recompile_material(mat)
    if not assets.save_loaded_asset(mat, only_if_is_dirty=False):
        raise RuntimeError(f"Could not save {path}")


make("M_Rail")
make("M_Glass")
for station in ("Aobane", "Midori", "Hinode", "Panel", "Fixtures"):
    make("M_" + station, station)
make("M_Needles", "fir_tree_01_twig")
make("M_Crown", "leaves")
make("M_Meadow", "grass_medium_01")
for asset in ("concrete_pavement_02", "concrete_floor_02", "gravel_floor_02", "grass_path_2", "asphalt_02"):
    make("M_" + asset, asset)
