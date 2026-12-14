# Vanilla+ Modular Fortifications (VPF)

![Vanilla+ Modular Fortifications](images/hero.jpg)

A script-and-config DayZ mod that adds **vanilla-style base-building and urban fortification pieces** you can drop into any map: window and doorway barricades, hinged doors, sandbag walls, plank boards, spike traps and door camo nets.

Everything is built the vanilla way (kits, hologram placement, materials loaded into the frame, a hammer to build) so it feels like part of the game, and nearly every feature can be switched off in a server-side `Config.json`.

- **Author:** nanidev
- **Game version:** DayZ 1.30 or newer
- **Type:** server + client mod (scripts and config only, no custom models or textures)
- **Licence:** MIT (see [LICENSE](LICENSE))
- **Steam Workshop:** [Vanilla+ Modular Fortifications](https://steamcommunity.com/sharedfiles/filedetails/?id=3848585442)
- **Support:** [ko-fi.com/nanidev](https://ko-fi.com/nanidev)

---

## Features

| Piece | What it is |
|---|---|
| **Window Barricade** | A stick frame you place against a window, then fill with small planks (or sheet metal) and nails. |
| **Doorway Barricade** | A full-height barricade made of two stacked halves, built in stages, for sealing a doorway. |
| **Door** | A two-half hinged door. Build the frame first, then choose a finish for each half: **lashed sticks**, **wooden planks** or **sheet metal**. Takes a combination or code lock on the lower half. |
| **Door camo net** | The vanilla camo net attachment works on VPF doors. |
| **Sandbag Wall (Low / High)** | Standalone ground walls made from burlap sacks and a shovel. |
| **Plank Boards** | A single nailed plank (small or full size) you stick over any wall, window or gap. Flimsy by design. |
| **Spike Trap** | A small board of sharpened sticks. Hurts players, zombies, animals and vehicles (each configurable). |
| **Small Plank** | A plank sawn into three short boards. It is the material used by barricades and doors. |

Structures can be built indoors (configurable), and doors have a **soft side**: the exposed face cannot be built on, loaded or dismantled with normal tools, so raiders have to breach them.

---

## Play on the server

Vanilla+ Modular Fortifications runs on a public server together with Forest Encounters and Last Will To Live.

- **Server name:** Chernarus Survival | Forest Encounters | Vanilla+ Fortifications
- ***Address:*** 62.171.136.13:2302
- **Password:** none
- **Slots:** 100

Subscribe to all mods on the Steam Workshop so your game downloads them automatically. The server uses the Workshop versions, so keep them up to date:

- [Forest Encounters](https://steamcommunity.com/sharedfiles/filedetails/?id=3849437802)
- [Vanilla+ Modular Fortifications](https://steamcommunity.com/sharedfiles/filedetails/?id=3848585442)
- [Last Will To Live](https://steamcommunity.com/sharedfiles/filedetails/?id=3852373328)

To join, search the DayZ server browser for the server name, or use Direct Connect with the address above.

---

## For players

### Crafting

| Item | Recipe |
|---|---|
| Small Plank (x3) | Wooden Plank + Hand Saw or Hacksaw (server configurable) |
| Window Barricade Kit | Long Wooden Stick + Rope |
| Doorway Barricade Kit | Long Wooden Stick + Rope |
| Door Kit | Long Wooden Stick + Rope |
| Nailed Small Plank Board Kit | Small Plank + 4 Nails |
| Nailed Plank Board Kit | Wooden Plank + 6 Nails |
| Sandbag Wall Kit (Low) | Shovel or Field Shovel + Burlap Sack |
| Sandbag Wall Kit (High) | Low kit + Burlap Sack |
| Spike Trap | Rope + 4 Wooden Sticks |

### Placing and building

1. Take the kit in your hands. A hologram appears; rotate it with the mouse wheel and place it with the usual placement action.
2. Window and doorway barricades must be placed in a window or doorway frame. Sandbag walls go on open ground. Plank boards snap flat onto walls and gaps, and need solid wall at both ends when they cross an opening.
3. **Barricades and doors:** open the placed frame's inventory (or use the vicinity list), load the materials, then build each part with a **hammer** (or hatchet) from the build prompt.
4. **Doors:** build the door frame first (long stick + 2 sticks), then choose a finish for each half: lashed sticks, wooden planks or sheet metal. Only one finish can be on a half at a time, so remove the current one (for example the stick lash) if you want to change it. Hang the door with 2 nails, then fit a lock on the lower half.
5. Dismantle parts with the matching tool (hammer or hatchet for frames, shovel for sandbags). Taking a kit-based structure down returns the kit.

### Approximate material costs

Exact numbers live in `config.cpp` and can be changed by server owners who repack the mod. Costs below are per finished structure; "small planks" are the sawn boards.

| Structure | Cost |
|---|---|
| Window Barricade (wood) | 1 Wooden Log, 8 small planks, 8 nails |
| Window Barricade (metal) | 1 Wooden Log, 4 small planks, 4 sheet metal, 10 nails |
| Doorway Barricade (wood) | 1 Wooden Log, 4 small planks, 8 nails |
| Doorway Barricade (metal) | 1 Wooden Log, 2 small planks, 2 sheet metal, 10 nails |
| Door frame | 1 Long Wooden Stick, 2 Wooden Sticks |
| Door lash finish (lower half; upper half follows automatically) | 4 Long Wooden Sticks, 5 Wooden Sticks |
| Door (wood) | 6 small planks (3 per half), 4 nails, plus 2 nails to hang it |
| Door (metal) | 2 sheet metal, 6 nails, plus 2 nails to hang it |

### Raiding

- Plank boards are weak (a few axe swings or bullets). Sandbags and doors are much tougher.
- Doors and plank boards can only be worked on from the **inside** (the hinged, protected side). If the server allows it (`AllowExternalDismantle`), an **axe or crowbar** can take a door down from the exposed side.

---

## For server owners

### Installation

1. Build or download the mod so you have a folder named `@VanillaPlusFortifications` containing `mod.cpp`, `Addons\VanillaPlusFortifications.pbo`, its signature `Addons\VanillaPlusFortifications.pbo.nanidev.bisign` and the public key `keys\nanidev.bikey`. To build it yourself, see [Building](#building).
2. Copy the folder into your server directory.
3. Add it to your launch parameters, for example `-mod=@VanillaPlusFortifications`. Clients need the same mod.
4. The mod is signed by nanidev. Copy `keys\nanidev.bikey` into your server's `keys` folder (it is also in the mod folder). If you repack the mod yourself, sign the PBO with your own key (`DSSignFile`) and ship your own `.bikey` instead. Private keys (`.biprivatekey`) are never included.
5. Merge the entries from [`server/types.xml`](server/types.xml) into your mission's `db\types.xml`. Kits are crafted, so everything has `nominal` 0 and nothing spawns naturally; placed structures get a long lifetime so the Central Economy does not clean them up.

Restart the server. On first start it creates:

```
<server profile>\VanillaPlusFortifications\Config.json
```

### Config.json

The file is created with defaults and upgraded automatically when the mod updates (missing options are added, removed ones disappear). Invalid values are corrected on load (negative numbers, chances outside 0..1, missing sections). The server sends its config to every client when they join; clients never use a local file.

**Modules** (`true` turns a feature on; turning one off stops it being crafted or placed, structures already placed stay):

`EnablePrimitiveDoors`, `EnableReinforcedDoors`, `EnableWindowBarricades`, `EnablePlankByPlankBoarding`, `EnableLowSandbagWall`, `EnableHighSandbagWall`, `EnableSpikeTrap`, `EnableDoorCamoNets`

**Placement**

| Option | Default | Meaning |
|---|---|---|
| `AllowBuildInsideBuildings` | `true` | Allow placing kits inside buildings. |
| `RelaxCollisionChecksInsideBuildings` | `true` | Use looser collision checks indoors so the hologram is not constantly red. |

**Crafting**

`SmallPlankTools` defaults to `["HandSaw", "Hacksaw"]`. Set it to the `CfgVehicles` class names of the inventory items allowed to saw full planks into small planks, including modded tools. Derived classes also match. An empty list disables this recipe; plank classes cannot be tools. Invalid classes are logged and ignored. Restart the server after editing.

**SpikeTrap**

| Option | Default | Meaning |
|---|---|---|
| `AffectPlayers`, `AffectZombies`, `AffectAnimals`, `AffectVehicles` | `true` | What the trap hurts. |
| `PlayerHealthDamage` / `PlayerLegDamage` / `PlayerShockDamage` | 8 / 12 / 8 | Damage to a player. |
| `CauseBleeding` / `BleedChance` | `true` / 0.2 | Chance (0..1) a hit causes a cut. |
| `CreatureDamage` | 25 | Damage to zombies and animals. |
| `WearPerHit` | 100 | Health the trap loses per hit (full health is 3000). |
| `HitCooldownSeconds` | 1.5 | Minimum time between hits. |

**RaidingAndBalance**

| Option | Default | Meaning |
|---|---|---|
| `AllowExternalDismantle` | `false` | `true` lets players with an axe or crowbar take a door or plank board down from its exposed (soft) side. `false` blocks all work from that side. |

Structure health and costs are defined in `config.cpp` (`DamageSystem` and `Construction` blocks), not in `Config.json`.

### Compatibility

- Requires only vanilla (`DZ_Data`, `DZ_Scripts`, `DZ_Gear_Camping`, `DZ_Gear_Consumables`, `DZ_Gear_Crafting`, `DZ_Gear_Traps`).
- Works with vanilla combination locks and digital code locks on doors.
- Structures derive from the vanilla fence, so other mods that modify `Fence` or `BaseBuildingBase` globally may interact with them.

---

## Known limitations

- **Early release (v1).** Please report bugs on the issue tracker with your server `script_*.log` and, if possible, a screenshot.
- Placement is validated mainly on the client; the server accepts the position the client sends. A modified client could place VPF pieces somewhere vanilla would refuse. Do not rely on VPF placement for anti-cheat; use your usual BattlEye setup.
- Doors and doorway barricades are two stacked halves, each with its own health, so one half can be destroyed while the other stays.
- A door needs its swing clear: a barricade, sandbag wall, plank board or other VPF piece cannot stand in the arc a door sweeps, and a door cannot be placed or opened into one. The hologram turns red and the placement is refused.
- Each half's frame dismantles on its own; dismantling the upper frame's base does not return a kit.
- Doors and barricades stored by a pre-release build may appear the wrong size after updating.

---

## Building

Requirements: Windows, [DayZ Tools](https://store.steampowered.com/app/830640/DayZ_Tools/) installed from Steam and the `P:` drive mounted from DayZ Tools.

```powershell
.\build.ps1
# or, with DayZ Tools somewhere else
.\build.ps1 -DayZTools "D:\Steam\steamapps\common\DayZ Tools"
```

The packed mod is written to `build\@VanillaPlusFortifications` (ignored by git).

## Repository layout

```
config.cpp        CfgPatches, items, structures, recipes' items, damage and construction data
mod.cpp           Launcher metadata
scripts/          Enforce Script (3_Game, 4_World, 5_Mission)
data/             Hologram materials
server/types.xml  Economy entries for server owners
keys/             Public signing key (.bikey) shipped with the mod
build.ps1         Packs the mod with DayZ Tools
```

## Support the mod

Subscribe on the [Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3848585442). VPF is free and open source. If you enjoy it and want to say thanks, you can buy me a coffee on Ko-fi: **[ko-fi.com/nanidev](https://ko-fi.com/nanidev)**. It is never required, and every bug report and kind word helps just as much.

## Credits

Built on vanilla DayZ assets and scripts by Bohemia Interactive. DayZ is a trademark of Bohemia Interactive a.s.; this mod is not affiliated with or endorsed by them.
