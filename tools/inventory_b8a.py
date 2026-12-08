#!/usr/bin/env python3
"""B8a corpus-wide inventory, progression, audio/effects & localization audit.

Default mode runs purely on saved repository evidence inside the sandbox:
  - recon/map_parse.jsonl (51 maps)
  - recon/dtm_parse.json (29 blockA modules, 290 blockC strings, 170 blockB images)
  - tools/data_inventory.json (2,364 shipped data/ files)

Optional --asset-root <path> mode (for user-run terminal verification outside
sandbox) walks all 51 .map and .wrf files read-only using parse_map.recs to
collect exact per-typeId instance counts, header flags, and WRF flag histograms.
Never copies or modifies original game assets.
"""

import argparse
import collections
import datetime
import json
import os
import re
import struct
import sys
from pathlib import Path

from parse_map import recs


# Factory table from FUN_0040d460 (0x40d460), recon/phase3_formats.md lines 394-412.
# Type 200 (cInstance) uses a special loader path; unlisted types fall back to cDynamic.
FACTORY_TYPES = {
    1: "cLayer",
    10: "cOmni",
    100: "cFolder",
    200: "cInstance",
    201: "cWaterPlane",
    202: "cWaterMirror",
    203: "cWaterBorder",
    204: "cSkewTile",
    205: "cWaterfall",
    206: "cSpike",
    207: "cTutorial",
    208: "cDestroySurface",
    209: "cJumpadBack",
    210: "cBlinkLight",
    211: "cMapPoint",
    212: "cSecretTrigger",
    213: "cCloud",
    214: "cEffectSource",
    1001: "cHero",
    1101: "cElevator",
    1102: "cJumpad",
    1103: "cStaticCoin",
    1104: "cCheckpoint",
    1105: "cEntrance",
    1106: "cEntranceFlag",
    1107: "cWarrior",
    1108: "cWayPoint",
    1109: "cStair",
    1110: "cPressUnit",
    1111: "cRollingStone",
    1112: "cRollingBarell",
    1113: "cTrap",
    1114: "cBullet",
    1115: "cCannon",
    1116: "cBox",
    1117: "cFallSurface",
    1118: "cDynamicCoin",
    1119: "cFishWarrior",
    1120: "cBubbleSource",
    1121: "cBubble",
    1122: "cBombBird",
    1123: "cLaunchStone",
    1124: "cMine",
    1125: "cMapHero",
    1126: "cLoseTrigger",
    1127: "cWaterCaustic",
}

# Current port/src/ status observed in port/src/{scene,level_scene,level_session,
# water,guidance,entrance,turtles,pickups,checkpoints}.cpp.
PORT_TYPE_STATUS = {
    10: ("partial", "Decoded in scene.cpp; no dedicated runtime behavior"),
    100: ("implemented", "cFolder hierarchy & link resolution in scene.cpp"),
    200: ("implemented", "Static world sprites, mirror/repeat/clip in level_scene.cpp"),
    201: ("partial", "Water plane mesh/wave in water.cpp; B8d full effects/ambience pending"),
    202: ("partial", "Water mirror mesh/wave in water.cpp; B8d full reflection pending"),
    203: ("partial", "Water border mesh/wave in water.cpp"),
    204: ("partial", "Decoded in scene.cpp; skew rendering not implemented (B8d)"),
    205: ("unimplemented", "Waterfall rendering/logic not implemented (B8d)"),
    206: ("unimplemented", "Spike hazard not implemented (B8c)"),
    207: ("implemented", "Tutorial trigger & plate in guidance.cpp (map1-1 verified)"),
    208: ("unimplemented", "Destroyable surface not implemented (B8c)"),
    209: ("unimplemented", "Jumpad background not implemented (B8c)"),
    210: ("unimplemented", "Blinking light effect not implemented (B8d)"),
    211: ("unimplemented", "Overworld map point not implemented (B8b/B8f)"),
    212: ("implemented", "Secret trigger in guidance.cpp (map1-1 verified)"),
    213: ("implemented", "Cloud parallax/drift in scene/level_scene (map1-1 verified)"),
    214: ("unimplemented", "Effect/particle source not implemented (B8d)"),
    1001: ("implemented", "Hero physics, animation & contacts in hero*.cpp (map1-1 verified)"),
    1101: ("unimplemented", "Moving elevator platform not implemented (B8c)"),
    1102: ("unimplemented", "Jumpad spring not implemented (B8c)"),
    1103: ("implemented", "Static coins/pickups in pickups.cpp / level_session.cpp"),
    1104: ("implemented", "Checkpoints in checkpoints.cpp / level_session.cpp"),
    1105: ("implemented", "Level entrance/exit door in entrance.cpp"),
    1106: ("implemented", "Entrance flag in entrance.cpp"),
    1107: ("implemented", "Patrol warrior/turtle enemy in turtles.cpp / turtle_combat.cpp"),
    1108: ("unimplemented", "Enemy/platform waypoint not implemented (B8c)"),
    1109: ("unimplemented", "Climbable stair/ladder not implemented (B8c)"),
    1110: ("unimplemented", "Press/crusher hazard not implemented (B8c)"),
    1111: ("unimplemented", "Rolling stone hazard not implemented (B8c)"),
    1112: ("unimplemented", "Rolling barrel hazard not implemented (B8c)"),
    1113: ("unimplemented", "Trap hazard not implemented (B8c)"),
    1114: ("unimplemented", "Projectile bullet not implemented (B8c)"),
    1115: ("unimplemented", "Cannon shooter not implemented (B8c)"),
    1116: ("unimplemented", "Pushable/breakable box not implemented (B8c)"),
    1117: ("unimplemented", "Falling surface/platform not implemented (B8c)"),
    1118: ("unimplemented", "Dynamic/spawned coin not implemented (B8c)"),
    1119: ("unimplemented", "Fish warrior enemy not implemented (B8c)"),
    1120: ("unimplemented", "Bubble source not implemented (B8c/B8d)"),
    1121: ("unimplemented", "Bubble not implemented (B8c/B8d)"),
    1122: ("unimplemented", "Bomb bird enemy not implemented (B8c)"),
    1123: ("unimplemented", "Launch stone not implemented (B8c)"),
    1124: ("unimplemented", "Mine hazard not implemented (B8c)"),
    1125: ("unimplemented", "Overworld map hero not implemented (B8b/B8f)"),
    1126: ("unimplemented", "Lose trigger not implemented (B8c)"),
    1127: ("partial", "Water caustic decoded in scene.cpp; full effect pending (B8d)"),
}

TYPE_CATEGORY = {
    10: "core_scene",
    100: "core_scene",
    200: "core_scene",
    1001: "core_scene",
    201: "water_and_effects",
    202: "water_and_effects",
    203: "water_and_effects",
    204: "water_and_effects",
    205: "water_and_effects",
    210: "water_and_effects",
    213: "water_and_effects",
    214: "water_and_effects",
    1120: "water_and_effects",
    1121: "water_and_effects",
    1127: "water_and_effects",
    207: "triggers_and_world",
    211: "overworld",
    212: "triggers_and_world",
    1103: "pickups_and_progression",
    1104: "pickups_and_progression",
    1105: "pickups_and_progression",
    1106: "pickups_and_progression",
    1118: "pickups_and_progression",
    1125: "overworld",
    1126: "triggers_and_world",
    1107: "enemies",
    1119: "enemies",
    1122: "enemies",
    206: "hazards_and_traps",
    1110: "hazards_and_traps",
    1111: "hazards_and_traps",
    1112: "hazards_and_traps",
    1113: "hazards_and_traps",
    1114: "hazards_and_traps",
    1115: "hazards_and_traps",
    1123: "hazards_and_traps",
    1124: "hazards_and_traps",
    208: "platforms_and_interactives",
    209: "platforms_and_interactives",
    1101: "platforms_and_interactives",
    1102: "platforms_and_interactives",
    1108: "platforms_and_interactives",
    1109: "platforms_and_interactives",
    1116: "platforms_and_interactives",
    1117: "platforms_and_interactives",
}

PORT_DTM_MODULE_STATUS = {
    "Arcade": ("partial", "Logical 800x600 screen bounds used in port/"),
    "mnLoading": ("partial", "Loading plate used in B1/B6"),
    "mnMainMenu": ("implemented", "Main menu plate/flow in flow_menu.cpp & player_flow.cpp"),
    "mnGame": ("implemented", "HUD plate in gameplay_hud.cpp & flow_menu.cpp"),
    "dlgGame": ("partial", "Pause flow implemented in player_flow.cpp; full DTM layout pending"),
    "dlgOptions": ("implemented", "Settings flow in player_flow.cpp & settings.cpp"),
    "mnGameOver": ("partial", "GameOver flow in player_flow.cpp; full DTM layout pending"),
    "mnWin": ("partial", "Level-complete flow in player_flow.cpp; full DTM layout pending"),
    "dlgExit": ("partial", "Quit action wired; dedicated dialog layout pending"),
}


def map_sort_key(filename):
    if filename == "map.map":
        return (0, 0, filename)
    m = re.match(r"map(\d+)-(\d+)\.map$", filename)
    if m:
        return (int(m.group(1)), int(m.group(2)), filename)
    return (99, 0, filename)


def world_label(filename):
    if filename == "map.map":
        return "overworld"
    m = re.match(r"map(\d+)-(\d+)\.map$", filename)
    if m:
        return f"world_{m.group(1)}"
    return "other"


def analyze_maps(map_parse_path):
    maps = []
    with open(map_parse_path, "r", encoding="utf-8") as fh:
        for line in fh:
            line = line.strip()
            if line:
                maps.append(json.loads(line))
    maps.sort(key=lambda r: map_sort_key(r["file"]))

    by_world = collections.defaultdict(list)
    type_maps = collections.defaultdict(list)
    type_worlds = collections.defaultdict(set)

    for rec in maps:
        w = world_label(rec["file"])
        by_world[w].append(rec)
        for tid in rec.get("n2_types", []):
            type_maps[tid].append(rec["file"])
            type_worlds[tid].add(w)

    world_summary = {}
    for w in sorted(by_world.keys(), key=lambda x: (0 if x == "overworld" else 1, x)):
        items = by_world[w]
        w_types = sorted({t for r in items for t in r.get("n2_types", [])})
        world_summary[w] = {
            "map_count": len(items),
            "files": [r["file"] for r in items],
            "width_range": [min(r["W"] for r in items), max(r["W"] for r in items)],
            "height_range": [min(r["H"] for r in items), max(r["H"] for r in items)],
            "n1_range": [min(r["N1"] for r in items), max(r["N1"] for r in items)],
            "n2a_range": [min(r["N2a"] for r in items), max(r["N2a"] for r in items)],
            "n2b_range": [min(r["N2b"] for r in items), max(r["N2b"] for r in items)],
            "n3_range": [min(r["N3"] for r in items), max(r["N3"] for r in items)],
            "distinct_n2_types": w_types,
        }

    type_summary = []
    for tid in sorted(type_maps.keys()):
        cls = FACTORY_TYPES.get(tid, "cDynamic (fallback)")
        status, note = PORT_TYPE_STATUS.get(tid, ("unimplemented", "Not yet audited for port/"))
        cat = TYPE_CATEGORY.get(tid, "other")
        mlist = sorted(type_maps[tid], key=map_sort_key)
        type_summary.append({
            "type_id": tid,
            "class_name": cls,
            "category": cat,
            "port_status": status,
            "port_note": note,
            "map_count": len(mlist),
            "earliest_map": mlist[0],
            "worlds": sorted(type_worlds[tid]),
            "maps": mlist,
        })

    type_summary.sort(key=lambda x: (-x["map_count"], x["type_id"]))

    status_counts = collections.Counter(t["port_status"] for t in type_summary)
    return {
        "total_maps": len(maps),
        "all_trailing_zero": all(r.get("trailing") == 0 for r in maps),
        "all_n2_index_ok": all(r.get("n2_index_ok") for r in maps),
        "all_n2_split_ok": all(r.get("n2_split_ok") for r in maps),
        "distinct_n2_types_total": len(type_summary),
        "port_status_counts": dict(status_counts),
        "worlds": world_summary,
        "types": type_summary,
    }


def analyze_dtm(dtm_parse_path):
    with open(dtm_parse_path, "r", encoding="utf-8") as fh:
        dtm = json.load(fh)

    modules = []
    for rec in dtm.get("blockA_records", []):
        name = rec["name"]
        status, note = PORT_DTM_MODULE_STATUS.get(
            name, ("unimplemented", "Pending B8b/B8f menu/dialog implementation")
        )
        modules.append({
            "name": name,
            "offset": rec["offset"],
            "size": rec["size"],
            "port_status": status,
            "port_note": note,
        })

    block_c = dtm.get("blockC", {})
    return {
        "dtm_size": dtm.get("size"),
        "blockA_count": dtm.get("blockA_count"),
        "blockA_exact": dtm.get("blockA_exact"),
        "blockA_modules": modules,
        "blockB_object_count": dtm.get("blockB", {}).get("object_count"),
        "blockC_object_count": block_c.get("object_count"),
        "blockC_prop_count": block_c.get("prop_count"),
        "blockC_exact": block_c.get("exact"),
        "blockC_sample_first3": block_c.get("first3", []),
        "blockC_sample_last1": block_c.get("last1", []),
        "localization_note": (
            "Shipped v1.0.3 RUS Resources.dtm blockC stores 290 CP1251 Russian strings; "
            "port/src/player_flow.cpp and flow_menu.cpp also contain hardcoded UTF-8 Russian labels."
        ),
    }


def analyze_data_inventory(inv_path):
    with open(inv_path, "r", encoding="utf-8") as fh:
        inv = json.load(fh)

    files = inv.get("files", [])
    fonts = [f for f in files if f["path"].startswith("data/images/font/")]
    music = [f for f in files if f["path"].startswith("data/music/")]
    sounds = [f for f in files if f["path"].startswith("data/sound/")]
    credits_files = [f for f in files if f["path"].startswith("data/credits/")]
    root_configs = [
        f for f in files
        if f["path"].count("/") == 1 and f["ext"] in ("ini", "xml", "dtm", "txt")
    ]
    design_dirs = sorted({
        "/".join(f["path"].split("/")[:2])
        for f in files
        if f["path"].startswith("data/design")
    })

    return {
        "data_file_count": inv.get("data_file_count"),
        "data_total_bytes": inv.get("data_total_bytes"),
        "by_ext": inv.get("by_ext", {}),
        "fonts_count": len(fonts),
        "font_descriptors": sorted(f["path"] for f in fonts if f["ext"] == "txt"),
        "music_count": len(music),
        "music_files": sorted(f["path"] for f in music),
        "sounds_count": len(sounds),
        "credits_files": sorted(f["path"] for f in credits_files),
        "root_configs": sorted(f["path"] for f in root_configs),
        "design_dirs": design_dirs,
    }


def run_live_asset_scan(asset_root, live_out_path):
    maps_dir = Path(asset_root) / "data" / "maps"
    if not maps_dir.is_dir():
        raise FileNotFoundError(f"Maps directory not found: {maps_dir}")

    map_files = sorted(maps_dir.glob("*.map"), key=lambda p: map_sort_key(p.name))
    global_type_counts = collections.Counter()
    wrf_flag_hist = collections.Counter()
    per_map = []

    for mp in map_files:
        buf = mp.read_bytes()
        header_bytes = list(buf[0x09:0x49])
        n1 = struct.unpack_from("<H", buf, 0xD1)[0]
        r1, pos = recs(buf, 0xD3, n1)
        proto_types = [t for _, _, t in r1]
        n2a, n2b = struct.unpack_from("<HH", buf, pos)
        r2, pos = recs(buf, pos + 4, n2a + n2b)
        counts = collections.Counter(proto_types[t] for _, _, t in r2)
        global_type_counts.update(counts)

        wrf_path = mp.with_suffix(".wrf")
        wrf_flags = collections.Counter()
        wrf_count = 0
        if wrf_path.is_file():
            wbuf = wrf_path.read_bytes()
            wrf_count = struct.unpack_from("<i", wbuf, 1)[0]
            for i in range(wrf_count):
                flag = wbuf[5 + i * 21 + 20]
                wrf_flags[flag] += 1
                wrf_flag_hist[flag] += 1

        per_map.append({
            "file": mp.name,
            "header_flag_1": header_bytes[1],
            "header_flag_5": header_bytes[5],
            "instance_type_counts": {str(k): v for k, v in sorted(counts.items())},
            "wrf_record_count": wrf_count,
            "wrf_flags": {str(k): v for k, v in sorted(wrf_flags.items())},
        })

    payload = {
        "generated_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "asset_root": str(asset_root),
        "map_count": len(per_map),
        "global_instance_type_counts": {
            str(k): v for k, v in sorted(global_type_counts.items())
        },
        "global_wrf_flag_histogram": {
            str(k): v for k, v in sorted(wrf_flag_hist.items())
        },
        "maps": per_map,
    }
    Path(live_out_path).write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    return payload


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--map-parse", default="recon/map_parse.jsonl")
    parser.add_argument("--dtm-parse", default="recon/dtm_parse.json")
    parser.add_argument("--data-inventory", default="tools/data_inventory.json")
    parser.add_argument("--out", default="recon/b8a_corpus_inventory.json")
    parser.add_argument("--asset-root", default=None, help="Optional read-only game root for live per-instance counts")
    parser.add_argument("--live-out", default="recon/b8a_live_counts.json")
    args = parser.parse_args()

    result = {
        "generated_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "source_mode": "saved_repo_evidence",
        "sources": {
            "map_parse": args.map_parse,
            "dtm_parse": args.dtm_parse,
            "data_inventory": args.data_inventory,
        },
        "maps_summary": analyze_maps(args.map_parse),
        "dtm_summary": analyze_dtm(args.dtm_parse),
        "data_inventory_summary": analyze_data_inventory(args.data_inventory),
    }

    out_path = Path(args.out)
    out_path.write_text(json.dumps(result, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")

    print(
        f"B8a saved-evidence inventory OK: "
        f"maps={result['maps_summary']['total_maps']}, "
        f"distinct_types={result['maps_summary']['distinct_n2_types_total']}, "
        f"dtm_modules={result['dtm_summary']['blockA_count']}, "
        f"data_files={result['data_inventory_summary']['data_file_count']} -> {out_path}"
    )

    if args.asset_root:
        live = run_live_asset_scan(args.asset_root, args.live_out)
        print(
            f"B8a live asset scan OK: maps={live['map_count']}, "
            f"total_instances={sum(live['global_instance_type_counts'].values())} -> {args.live_out}"
        )


if __name__ == "__main__":
    main()
