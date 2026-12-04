"""The eight concrete vtables installed by CDesignBase's binary loader."""
from linked_lifecycle import unique_symbol
from linked_reader_vtables import inspect_table


LOADER = "?load@CDesignBase@th105@@UAEXPBD@Z"


def color(cls):
    return [f"?set_color@{cls}@@UAEXI@Z", f"?set_vertex_colors@{cls}@@UAEXPBI@Z",
            f"?multiply_color@{cls}@@UAEXI@Z"]


def design_slots(cls, parameters):
    return [*color(cls), f"?render_offset@{cls}@@UAEXMM@Z", f"?render@{cls}@@UAEXXZ",
            f"?set_render_parameters@{parameters}@@UAEXIIM@Z"]


def sprite_slots(cls):
    return [*color("CSpriteBase"),
            "?set_texture_options@CSprite@@UAEXUDesignTextureHandle@th105@@HHHHHH@Z",
            "?set_texture@CSprite@@UAEXUDesignTextureHandle@th105@@HHHH@Z",
            "?render_rectangle@CSprite@@UAEXMMMM@Z", f"?render@{cls}@@UAEXMM@Z",
            f"?render_fvf4142@{cls}@@UAEXMM@Z"]


TABLES = {
    "CDesignObjectBase": (0x006D6A60, (0x40AE80, 0x40AE70, 0x40AE70, 0x40AE70, 0x40AE50,
                                      0x402810, 0x40AE60), design_slots("CDesignObjectBase", "CDesignObjectBase")),
    "CDesignSprite": (0x006D6A80, (0x40BA90, 0x40AF00, 0x40AF10, 0x40AF20, 0x40AF30,
                                 0x40AEA0, 0x40AEE0), design_slots("CDesignSprite", "CDesignSprite")),
    "CDesignGage": (0x006D6AA0, (0x40BAC0, 0x40AF00, 0x40AF10, 0x40AF20, 0x40AF30,
                                0x40AEA0, 0x40AE60), design_slots("CDesignGage", "CDesignObjectBase")),
    "CDesignNumber": (0x006D6AC0, (0x40BB00, 0x40AF00, 0x40AF10, 0x40AF20, 0x40AFC0,
                                  0x40AF80, 0x40AE60), design_slots("CDesignNumber", "CDesignObjectBase")),
    "CSprite": (0x006C0668, (0x40AE80, 0x40AC50, 0x40AC70, 0x40AC90, 0x406A90,
                             0x406A60, 0x4070C0, 0x406BE0, 0x406E50), sprite_slots("CSprite")),
    "CGage": (0x006D6A38, (0x40AD60, 0x40AC50, 0x40AC70, 0x40AC90, 0x406A90,
                           0x406A60, 0x4070C0, 0x41B3F0, 0x406BE0), sprite_slots("CGage")),
    "CTile": (0x006C0718, (0x40AE80, 0x40AC50, 0x40AC70, 0x40AC90), color("CSpriteBase")),
    "CNumber@th105": (0x006C1B60, (0x40AE10, 0x40ADE0, 0x40ADF0, 0x40AE00), color("CNumber@th105")),
}


def validate(unit, function):
    if "design_object_vtables" not in function:
        return
    if (function["design_object_vtables"] is not True
            or unit.get("source") != "src/battle/ScriptFileLoading.cpp"
            or unit.get("link_runtime") != "static"
            or function.get("address") != "0x0040B000" or function.get("symbol_base") != LOADER
            or function.get("eh_cleanup") != {"handler": "0x006BE6A6", "info": "0x006E4E68"}
            or "switch_payload" not in function
            or any(k in function for k in ("private_from", "vtable_entry", "vptr_seed"))):
        raise ValueError("design vtables need their real loader, switch and cleanup")


def witnesses(source, target, symbols, functions, owner, ledger):
    candidates = {int(a, 0) for a in ledger}
    result = []
    for cls, (destination, target_slots, methods) in TABLES.items():
        key = f"??_7{cls}@@6B@"
        start = unique_symbol(symbols, key, owner)
        normal = f"??_G{cls}@@UAEPAXI@Z"
        deleting_alias = f"??_E{cls}@@UAEPAXI@Z"
        names = [normal, *methods]
        slots = [unique_symbol(symbols, name, owner) for name in names]
        for name, entry in zip(names, slots):
            allowed = {name, deleting_alias} if name == normal else {name}
            aliases = {label for label, _ in functions.get(entry, [])}
            if name not in aliases or aliases - allowed:
                raise ValueError("design vtable slot has an unrelated source alias: " + name)
        target_type = ".?AV" + cls.split("@")[0] + "@@"
        native = inspect_table(target, destination, list(target_slots), target_type, candidates)
        inspect_table(source, start, slots, f".?AV{cls}@@")
        result.append({"kind": "design-object-vtable", "symbol": key, "target_key": key,
                       "source_address": start, "target_address": destination,
                       "target_type_name": target_type, "slot_symbols": names,
                       "source_slots": slots, "target_slots": list(target_slots),
                       "target_bytes": native.hex()})
    if len({v["source_address"] for v in result}) != len(TABLES):
        raise ValueError("design vtables alias")
    return result
