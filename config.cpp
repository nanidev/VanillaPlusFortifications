// Vanilla+ Modular Fortifications by nanidev - support the author: https://ko-fi.com/nanidev
class CfgPatches
{
	class VanillaPlusFortifications
	{
		units[] = {
			"VPF_SmallPlank",
			"VPF_WindowBarricadeKit",
			"VPF_TallBarricadeKit",
			"VPF_DoorKit",
			"VPF_WindowBarricade",
			"VPF_TallBarricade",
			"VPF_Door",
			"VPF_WindowBarricadeBuilt",
			"VPF_TallBarricadeBuilt",
			"VPF_DoorBuilt",
			"VPF_DoorWoodBuilt",
			"VPF_DoorMetalBuilt",
						"VPF_SandbagLowKit",
						"VPF_SandbagHighKit",
						"VPF_SpikeTrap",
						"VPF_NailedSmallPlankBoardKit",
						"VPF_NailedPlankBoardKit",
						"VPF_PlankBoard",
						"VPF_PlankBoardLarge",
						"VPF_SandbagWallLow",
						"VPF_SandbagWallHigh"
					};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Gear_Camping",
			"DZ_Gear_Consumables",
			"DZ_Gear_Crafting",
						"DZ_Gear_Traps"
					};
	};
};

class CfgMods
{
	class VanillaPlusFortifications
	{
		dir = "VanillaPlusFortifications";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "Vanilla+ Modular Fortifications";
		credits = "nanidev";
		author = "nanidev";
		version = "1.0.0";
		extra = 0;
		type = "mod";
		dependencies[] = { "Game", "World", "Mission" };

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = { "VanillaPlusFortifications/scripts/3_Game" };
			};
			class worldScriptModule
			{
				value = "";
				files[] = { "VanillaPlusFortifications/scripts/4_World" };
			};
			class missionScriptModule
			{
				value = "";
				files[] = { "VanillaPlusFortifications/scripts/5_Mission" };
			};
		};
	};
};

class CfgVehicles
{
	class Inventory_Base;
	class WoodenPlank;
	class Fence;
	class FenceKitPlacing;
	class HouseNoDestruct;
	class BearTrap;

	// Client-side decoration props (created locally by VPF_StructureBase, never sent over the network).
	// VPF_PropBase has a script class that keeps them out of the action cursor, so a prop in front of a structure never hides its prompts.
	class VPF_PropBase : HouseNoDestruct
	{
		scope = 0;
	};
	class VPF_PropLongStick : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\crafting\Wooden_stick_blunt.p3d";
	};
	class VPF_PropSharpStick : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\crafting\Wooden_stick.p3d";
	};
	class VPF_PropRope : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\crafting\bp_rope_tied.p3d";
	};
	class VPF_PropRopeCoil : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\crafting\bp_rope.p3d";
	};
	class VPF_PropPlank : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\consumables\Single_plank.p3d";
	};
	class VPF_PropMetalSheet : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\consumables\Single_Metal_Sheet.p3d";
	};
	class VPF_PropShortStick : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\crafting\bp_wooden_stick.p3d";
	};
	class VPF_PropCamoNet : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\gear\camping\proxies\camonet.p3d";
	};

	// Hologram (ghost) classes: VPF_KitBase asks for "<structure class>Ghost" (see VPF_Hologram.c).
	// They reuse the vanilla fence-kit placing model so the hologram material, tinting and selections behave exactly like vanilla.
	// The ghosts use a VPF emissive material (data\vpf_holo_deployable.rvmat / _undeployable.rvmat) so the hologram is a clean white instead of vanilla grey.
	class VPF_GhostBase : FenceKitPlacing
	{
		scope = 0;
		hologramMaterial = "vpf_holo";
		hologramMaterialPath = "VanillaPlusFortifications\data";
	};
	class VPF_WindowBarricadeGhost : VPF_GhostBase { scope = 1; };
	class VPF_TallBarricadeGhost : VPF_GhostBase { scope = 1; };
	class VPF_DoorGhost : VPF_GhostBase { scope = 1; };

	// Sandbag ghosts stand on the ground: terrain tolerance for the vanilla flatness and tilt checks
	class VPF_SandbagWallLowGhost : VPF_GhostBase
	{
		scope = 1;
		slopeTolerance = 0.5;
		yawPitchRollLimit[] = { 45, 25, 25 };
	};
	class VPF_SandbagWallHighGhost : VPF_SandbagWallLowGhost { scope = 1; };
	class VPF_SpikeTrapGhost : VPF_GhostBase { scope = 1; };
	class VPF_PlankBoardGhost : VPF_GhostBase { scope = 1; };
	class VPF_PlankBoardLargeGhost : VPF_GhostBase { scope = 1; };

	// Sandbag model drawn client-side over the sandbag wall frame (see VPF_Sandbags.c)
	class VPF_PropSandbagLong : VPF_PropBase
	{
		scope = 1;
		model = "\DZ\structures\Military\Improvised\Roadblock_Bags_Long.p3d";
	};

	// A plank sawn into short boards. Barricades and doors only accept these. With the PlankByPlankBoarding module on, a small plank and 4 nails make a Nailed Small Plank Board kit.
	class VPF_SmallPlank : WoodenPlank
	{
		scope = 2;
		displayName = "Small Plank";
		descriptionShort = "A plank sawn into short boards. Load it into a window barricade, doorway barricade or door, or combine it with 4 nails to make a nailed small plank board. Sawn from a full plank with a hand saw or hacksaw.";
		weight = 500;
		itemSize[] = { 1, 4 };
		canBeSplit = 1;
		varQuantityInit = 10;
		varQuantityMin = 0;
		varQuantityMax = 10;
		varQuantityDestroyOnMin = 1;
	};

	// Kits are crafted for free from a long stick and rope. Placing one creates an unbuilt frame; the materials are loaded into the frame and built with tools.
	class VPF_KitBase : Inventory_Base
	{
		scope = 0;
		model = "\DZ\gear\crafting\Wooden_stick_blunt.p3d";
		rotationFlags = 17;
		itemBehaviour = 1;
		itemSize[] = { 1, 6 };
		weight = 900;
		soundImpactType = "wood";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 100;
				};
			};
		};
	};

	// Plank boarding kits (module PlankByPlankBoarding): a plank with nails already driven through it. Placed over any part of a wall or gap.
	class VPF_NailedSmallPlankBoardKit : VPF_KitBase
	{
		scope = 2;
		displayName = "Nailed Small Plank Board";
		descriptionShort = "A small plank with nails driven through it. Place it over any part of a wall, window or gap. Made from a small plank and 4 nails.";
		model = "\DZ\gear\consumables\Single_plank.p3d";
		itemSize[] = { 1, 4 };
		weight = 600;
	};

	class VPF_NailedPlankBoardKit : VPF_KitBase
	{
		scope = 2;
		displayName = "Nailed Plank Board";
		descriptionShort = "A full plank with nails driven through it. Place it over any part of a wall, window or gap. Made from a plank and 6 nails.";
		model = "\DZ\gear\consumables\Single_plank.p3d";
		itemSize[] = { 1, 6 };
		weight = 1200;
	};

	class VPF_WindowBarricadeKit : VPF_KitBase
	{
		scope = 2;
		displayName = "Window Barricade Kit";
		descriptionShort = "A lashed stick frame for boarding up a window. Place it against the window, then load small planks and nails into it and build it with a hammer.";
	};

	class VPF_TallBarricadeKit : VPF_KitBase
	{
		scope = 2;
		displayName = "Doorway Barricade Kit";
		descriptionShort = "Two tall lashed stick frames, stacked, for sealing a doorway. Place it in the doorway, then load small planks and nails into each half and build it with a hammer.";
	};

	class VPF_SandbagLowKit : VPF_KitBase
	{
		scope = 2;
		displayName = "Sandbag Wall Kit (Low)";
		descriptionShort = "Filled sandbags ready to be stacked into a low wall. Place it on open ground. Take the wall down with a shovel to get the kit back.";
		model = "\DZ\gear\crafting\bp_burlap_sack.p3d";
		itemSize[] = { 3, 3 };
		weight = 6000;
	};

	class VPF_SandbagHighKit : VPF_SandbagLowKit
	{
		displayName = "Sandbag Wall Kit (High)";
		descriptionShort = "Plenty of filled sandbags for a head-high wall. Place it on open ground. Take the wall down with a shovel to get the kit back.";
		itemSize[] = { 3, 4 };
		weight = 12000;
	};

	// Improvised spike trap (module SpikeTrap): sharpened sticks angled outward. Damage, who it hurts and wear are set in Config.json (SpikeTrap).
	class VPF_SpikeTrap : BearTrap
	{
		scope = 2;
		displayName = "Spike Trap";
		descriptionShort = "A small board with sharpened sticks driven deep into the ground. Place it on the ground and anything that steps on it gets hurt.";
		model = "\DZ\gear\consumables\pile_of_planks_small.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		itemSize[] = { 2, 4 };
		weight = 2500;
		vpfGhostScaleX = 0.16;
		vpfGhostScaleY = 0.18;
		vpfGhostScaleZ = 0.75;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 1500;
					healthLevels[] = { { 1, { "" } }, { 0.7, { "" } }, { 0.5, { "" } }, { 0.3, { "" } }, { 0, { "" } } };
				};
			};
		};
	};

	class VPF_DoorKit : VPF_KitBase
	{
		scope = 2;
		displayName = "Door Kit";
		descriptionShort = "A two-part door kit. Place it in a doorway and build the door frame from a long stick and 2 sticks. Then choose a finish for each half: lashed sticks, wooden planks or sheet metal (remove the current finish first if you want to change it). Hang the door with 2 nails. A lock goes on the lower half.";
	};

	// Structures are vanilla fences (staged construction, material slots, build/dismantle, gate animation, locks), scaled to fit openings.
	// Nested config classes of an external parent cannot be inherited, so each structure carries its own full copy of the vanilla Fence
	// Construction and DamageSystem with the VPF material costs and hit points applied. Regenerate rather than hand-edit when tuning.
	// vpfScaleX/Y/Z = non-uniform model scale of the 3.8 x 2.5 m fence panel (fits it to windows and doorways). Keep Z equal to X: the vanilla gate animation turns the panel about the vertical axis and any other ratio shears it. vpfWallOffset = origin distance from the wall surface, vpfHalfHeight = half height of the scaled piece.
	class VPF_StructureBase : Fence
	{
		scope = 0;
		vpfScaleX = 1.0;
		vpfScaleY = 1.0;
		vpfScaleZ = 1.0;
		vpfWallOffset = 0.04;
		vpfHalfHeight = 1.0;
	};

	class VPF_WindowBarricade : VPF_StructureBase
	{
		scope = 2;
		displayName = "Window Barricade";
		descriptionShort = "Planks lashed to a stick frame, boarding up a window.";
		vpfScaleX = 0.4;
		vpfScaleY = 0.6;
		vpfScaleZ = 0.4;
		vpfHalfHeight = 0.750;
		class Construction
		{
			class wall
			{
				class base
				{
					name="$STR_CfgVehicles_Construction_Part_Base";
					is_base=1;
					id=1;
					required_parts[]={};
					conflicted_parts[]={};
					collision_data[]={};
					build_action_type=4;
					dismantle_action_type=4;
					material_type=1;
					class Materials
					{
						class Material1
						{
							type="WoodenLog";
							slot_name="Material_WoodenLogs";
							quantity=1;
							lockable=1;
						};
					};
				};
				class wall_base_down
				{
					name="$STR_CfgVehicles_Construction_Part_Base_Down";
					id=6;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]={};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=2;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_wood_down
				{
					name="$STR_CfgVehicles_Construction_Part_Wood_Down";
					id=7;
					required_parts[]=
					{
						"wall_base_down"
					};
					conflicted_parts[]=
					{
						"wall_metal_down"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=2;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_metal_down
				{
					name="$STR_CfgVehicles_Construction_Part_Metal_Down";
					id=8;
					required_parts[]=
					{
						"wall_base_down"
					};
					conflicted_parts[]=
					{
						"wall_wood_down"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=4;
					class Materials
					{
						class Material1
						{
							type="MetalPlate";
							slot_name="Material_MetalSheets";
							quantity=2;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=3;
						};
					};
				};
				class wall_base_up
				{
					name="$STR_CfgVehicles_Construction_Part_Base_Up";
					id=9;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]={};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=2;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_wood_up
				{
					name="$STR_CfgVehicles_Construction_Part_Wood_Up";
					id=10;
					required_parts[]=
					{
						"wall_base_up"
					};
					conflicted_parts[]=
					{
						"wall_metal_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=2;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_metal_up
				{
					name="$STR_CfgVehicles_Construction_Part_Metal_Up";
					id=11;
					required_parts[]=
					{
						"wall_base_up"
					};
					conflicted_parts[]=
					{
						"wall_wood_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=4;
					class Materials
					{
						class Material1
						{
							type="MetalPlate";
							slot_name="Material_MetalSheets";
							quantity=2;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=3;
						};
					};
				};
				class wall_platform
				{
					name="$STR_CfgVehicles_Construction_Part_Platform";
					id=2;
					required_parts[]={"base","wall_platform_stairs_left"};
					conflicted_parts[]=
					{
						"wall_gate"
					};
					collision_data[]=
					{
						"wall_platform_min",
						"wall_platform_max"
					};
					item_falling_data[]=
					{
						"wall_platform_fall_min",
						"wall_platform_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=5;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=15;
						};
					};
				};
				class wall_platform_stairs_left
				{
					name="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					id=3;
					required_parts[]={"wall_platform"};
					conflicted_parts[]={};
					collision_data[]={};
					item_falling_data[]=
					{
						"wall_platform_stairs_left_fall_min",
						"wall_platform_stairs_left_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=4;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=8;
						};
					};
				};
				class wall_platform_stairs_right
				{
					name="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					id=4;
					required_parts[]={"wall_platform"};
					conflicted_parts[]={};
					collision_data[]={};
					item_falling_data[]=
					{
						"wall_platform_stairs_right_fall_min",
						"wall_platform_stairs_right_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=4;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=8;
						};
					};
				};
				class wall_gate
				{
					name="$STR_CfgVehicles_Construction_Part_Gate";
					is_gate=1;
					id=5;
					required_parts[]={"base","wall_base_down","wall_base_up","wall_platform"};
					conflicted_parts[]=
					{
						"wall_platform"
					};
					collision_data[]={};
					build_action_type=1;
					dismantle_action_type=1;
					material_type=5;
					class Materials
					{
						class Material1
						{
							type="MetalWire";
							slot_name="Material_MetalWire";
							quantity=-1;
							lockable=1;
						};
					};
					essential_attachments[]=
					{
						"Att_CodeLock",
						"Att_CombinationLock"
					};
				};
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100;
					healthLevels[]=
					{
						
						{
							1,
							
							{
								""
							}
						},
						
						{
							0.69999999,
							
							{
								""
							}
						},
						
						{
							0.5,
							
							{
								""
							}
						},
						
						{
							0.30000001,
							
							{
								""
							}
						},
						
						{
							0,
							
							{
								""
							}
						}
					};
				};
			};
			class GlobalArmor
			{
				class FragGrenade
				{
					class Health
					{
						damage=0;
					};
					class Blood
					{
						damage=0;
					};
					class Shock
					{
						damage=0;
					};
				};
			};
			class DamageZones
			{
				class Body
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_destruct.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"body"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Down
				{
					class Health
					{
						hitpoints=4500;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Base_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=20;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_base_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Up: Wall_Base_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Base_Up";
					componentNames[]=
					{
						"wall_base_up"
					};
				};
				class Wall_Wood_Down
				{
					class Health
					{
						hitpoints=6000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_wood_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Wood_Up: Wall_Wood_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Up";
					componentNames[]=
					{
						"wall_wood_up"
					};
				};
				class Wall_Metal_Down
				{
					class Health
					{
						hitpoints=7320;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalsheets.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_metal_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Metal_Up: Wall_Metal_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Up";
					componentNames[]=
					{
						"wall_metal_up"
					};
				};
				class Wall_Platform
				{
					class Health
					{
						hitpoints=18000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Platform";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_platform"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Platform_Stairs_Left: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					componentNames[]=
					{
						"wall_platform_stairs_left"
					};
				};
				class Wall_Platform_Stairs_Right: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					componentNames[]=
					{
						"wall_platform_stairs_right"
					};
				};
				class Wall_Barbedwire_1
				{
					class Health
					{
						hitpoints=300;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							}
						};
					};
					displayName="$STR_cfgvehicles_barbedwire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0.0099999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=40;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_barbedwire_1",
						"wall_barbedwire_1_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_1"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Barbedwire_2: Wall_Barbedwire_1
				{
					displayName="$STR_cfgvehicles_barbedwire0";
					componentNames[]=
					{
						"wall_barbedwire_2",
						"wall_barbedwire_2_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_2"
					};
				};
				class Wall_Gate
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0,
								"hidden"
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_gate"
					};
					fatalInjuryCoef=-1;
				};
				class Material_WoodenLogs
				{
					class Health
					{
						hitpoints=500;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_WoodenLogs"
					};
					inventorySlots[]=
					{
						"Material_WoodenLogs"
					};
					fatalInjuryCoef=-1;
				};
				class Material_MetalWire
				{
					class Health
					{
						hitpoints=200;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\crafting\data\string_metalwire_destruct.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_MetalWire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_MetalWire"
					};
					inventorySlots[]=
					{
						"Material_MetalWire"
					};
					fatalInjuryCoef=-1;
				};
			};
		};
	};

	// Fully built spawn variants (ZomBerry / admin spawning). The listed parts are built by script right after spawning; see VPF_StructureBase.BuildPrebuiltParts.
	class VPF_WindowBarricadeBuilt : VPF_WindowBarricade
	{
		displayName = "Window Barricade (Fully Built)";
		vpfPrebuilt[] = { "base", "wall_base_down", "wall_base_up", "wall_wood_down", "wall_wood_up" };
	};

	class VPF_TallBarricade : VPF_StructureBase
	{
		scope = 2;
		displayName = "Doorway Barricade";
		descriptionShort = "A full-height plank barricade sealing a doorway, made of two stacked halves.";
		vpfScaleX = 0.34;
		vpfScaleY = 0.5;
		vpfScaleZ = 0.34;
		vpfHalfHeight = 0.625;
		vpfStacked = 1;
		class Construction
		{
			class wall
			{
				class base
				{
					name="$STR_CfgVehicles_Construction_Part_Base";
					is_base=1;
					id=1;
					required_parts[]={};
					conflicted_parts[]={};
					collision_data[]={};
					build_action_type=4;
					dismantle_action_type=4;
					material_type=1;
					class Materials
					{
						class Material1
						{
							type="WoodenLog";
							slot_name="Material_WoodenLogs";
							quantity=1;
							lockable=1;
						};
					};
				};
				class wall_base_down
				{
					name="$STR_CfgVehicles_Construction_Part_Base_Down";
					id=6;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]={};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_wood_down
				{
					name="$STR_CfgVehicles_Construction_Part_Wood_Down";
					id=7;
					required_parts[]=
					{
						"wall_base_down"
					};
					conflicted_parts[]=
					{
						"wall_metal_down"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_metal_down
				{
					name="$STR_CfgVehicles_Construction_Part_Metal_Down";
					id=8;
					required_parts[]=
					{
						"wall_base_down"
					};
					conflicted_parts[]=
					{
						"wall_wood_down"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=4;
					class Materials
					{
						class Material1
						{
							type="MetalPlate";
							slot_name="Material_MetalSheets";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=3;
						};
					};
				};
				class wall_base_up
				{
					name="$STR_CfgVehicles_Construction_Part_Base_Up";
					id=9;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]={};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_wood_up
				{
					name="$STR_CfgVehicles_Construction_Part_Wood_Up";
					id=10;
					required_parts[]=
					{
						"wall_base_up"
					};
					conflicted_parts[]=
					{
						"wall_metal_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_metal_up
				{
					name="$STR_CfgVehicles_Construction_Part_Metal_Up";
					id=11;
					required_parts[]=
					{
						"wall_base_up"
					};
					conflicted_parts[]=
					{
						"wall_wood_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=4;
					class Materials
					{
						class Material1
						{
							type="MetalPlate";
							slot_name="Material_MetalSheets";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=3;
						};
					};
				};
				class wall_platform
				{
					name="$STR_CfgVehicles_Construction_Part_Platform";
					id=2;
					required_parts[]={"base","wall_platform_stairs_left"};
					conflicted_parts[]=
					{
						"wall_gate"
					};
					collision_data[]=
					{
						"wall_platform_min",
						"wall_platform_max"
					};
					item_falling_data[]=
					{
						"wall_platform_fall_min",
						"wall_platform_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=5;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=15;
						};
					};
				};
				class wall_platform_stairs_left
				{
					name="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					id=3;
					required_parts[]={"wall_platform"};
					conflicted_parts[]={};
					collision_data[]={};
					item_falling_data[]=
					{
						"wall_platform_stairs_left_fall_min",
						"wall_platform_stairs_left_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=4;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=8;
						};
					};
				};
				class wall_platform_stairs_right
				{
					name="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					id=4;
					required_parts[]={"wall_platform"};
					conflicted_parts[]={};
					collision_data[]={};
					item_falling_data[]=
					{
						"wall_platform_stairs_right_fall_min",
						"wall_platform_stairs_right_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=4;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=8;
						};
					};
				};
				class wall_gate
				{
					name="$STR_CfgVehicles_Construction_Part_Gate";
					is_gate=1;
					id=5;
					required_parts[]={"base","wall_base_down","wall_base_up","wall_platform"};
					conflicted_parts[]=
					{
						"wall_platform"
					};
					collision_data[]={};
					build_action_type=1;
					dismantle_action_type=1;
					material_type=5;
					class Materials
					{
						class Material1
						{
							type="MetalWire";
							slot_name="Material_MetalWire";
							quantity=-1;
							lockable=1;
						};
					};
					essential_attachments[]=
					{
						"Att_CodeLock",
						"Att_CombinationLock"
					};
				};
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100;
					healthLevels[]=
					{
						
						{
							1,
							
							{
								""
							}
						},
						
						{
							0.69999999,
							
							{
								""
							}
						},
						
						{
							0.5,
							
							{
								""
							}
						},
						
						{
							0.30000001,
							
							{
								""
							}
						},
						
						{
							0,
							
							{
								""
							}
						}
					};
				};
			};
			class GlobalArmor
			{
				class FragGrenade
				{
					class Health
					{
						damage=0;
					};
					class Blood
					{
						damage=0;
					};
					class Shock
					{
						damage=0;
					};
				};
			};
			class DamageZones
			{
				class Body
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_destruct.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"body"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Down
				{
					class Health
					{
						hitpoints=8100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Base_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=20;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_base_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Up: Wall_Base_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Base_Up";
					componentNames[]=
					{
						"wall_base_up"
					};
				};
				class Wall_Wood_Down
				{
					class Health
					{
						hitpoints=10800;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_wood_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Wood_Up: Wall_Wood_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Up";
					componentNames[]=
					{
						"wall_wood_up"
					};
				};
				class Wall_Metal_Down
				{
					class Health
					{
						hitpoints=13176;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalsheets.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_metal_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Metal_Up: Wall_Metal_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Up";
					componentNames[]=
					{
						"wall_metal_up"
					};
				};
				class Wall_Platform
				{
					class Health
					{
						hitpoints=18000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Platform";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_platform"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Platform_Stairs_Left: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					componentNames[]=
					{
						"wall_platform_stairs_left"
					};
				};
				class Wall_Platform_Stairs_Right: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					componentNames[]=
					{
						"wall_platform_stairs_right"
					};
				};
				class Wall_Barbedwire_1
				{
					class Health
					{
						hitpoints=300;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							}
						};
					};
					displayName="$STR_cfgvehicles_barbedwire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0.0099999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=40;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_barbedwire_1",
						"wall_barbedwire_1_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_1"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Barbedwire_2: Wall_Barbedwire_1
				{
					displayName="$STR_cfgvehicles_barbedwire0";
					componentNames[]=
					{
						"wall_barbedwire_2",
						"wall_barbedwire_2_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_2"
					};
				};
				class Wall_Gate
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0,
								"hidden"
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_gate"
					};
					fatalInjuryCoef=-1;
				};
				class Material_WoodenLogs
				{
					class Health
					{
						hitpoints=500;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_WoodenLogs"
					};
					inventorySlots[]=
					{
						"Material_WoodenLogs"
					};
					fatalInjuryCoef=-1;
				};
				class Material_MetalWire
				{
					class Health
					{
						hitpoints=200;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\crafting\data\string_metalwire_destruct.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_MetalWire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_MetalWire"
					};
					inventorySlots[]=
					{
						"Material_MetalWire"
					};
					fatalInjuryCoef=-1;
				};
			};
		};
	};

	class VPF_TallBarricadeBuilt : VPF_TallBarricade
	{
		vpfSpawnUpper = 1;
		displayName = "Doorway Barricade (Fully Built)";
		vpfPrebuilt[] = { "base", "wall_base_down", "wall_base_up", "wall_wood_down", "wall_wood_up" };
	};

	class VPF_Door : VPF_StructureBase
	{
		scope = 2;
		displayName = "Door";
		descriptionShort = "A hinged door made of two stacked halves. Build the frame first, then choose one finish for each half: lashed sticks, wooden planks or sheet metal. To change a finish, remove the current one first. Accepts a combination or code lock on the lower half.";
		vpfScaleX = 0.32;
		vpfScaleY = 0.46;
		vpfScaleZ = 0.32;
		vpfHalfHeight = 0.575;
		vpfStacked = 1;
		attachments[]=
		{
			"Wall_Barbedwire_1",
			"Wall_Barbedwire_2",
			"Wall_Camonet",
			"Att_CombinationLock",
			"Att_CodeLock",
			"Material_Nails",
			"Material_WoodenPlanks",
			"Material_MetalSheets",
			"Material_Shelter_FrameSticks",
			"Material_Shelter_Sticks"
		};
		class GUIInventoryAttachmentsProps
		{
			class Base
			{
				name="$STR_CfgVehicles_Fence_Att_Category_Base";
				description="";
				attachmentSlots[]=
				{
					"Material_Shelter_FrameSticks",
					"Material_Shelter_Sticks"
				};
				icon="set:dayz_inventory image:cat_bb_base";
				selection="wall";
			};
			class Attachments
			{
				name="$STR_CfgVehicles_Fence_Att_Category_Attachments";
				description="";
				attachmentSlots[]=
				{
					"Wall_Camonet",
					"Wall_Barbedwire_1",
					"Wall_Barbedwire_2",
					"Att_CombinationLock",
					"Att_CodeLock"
				};
				icon="set:dayz_inventory image:cat_bb_attachments";
				selection="wall";
			};
			class Material
			{
				name="$STR_CfgVehicles_Fence_Att_Category_Materials";
				description="";
				attachmentSlots[]=
				{
					"Material_Nails",
					"Material_WoodenPlanks",
					"Material_MetalSheets"
				};
				icon="set:dayz_inventory image:cat_bb_material";
				selection="wall";
			};
		};
		class Construction
		{
			class wall
			{
				class base
				{
					name="Door Frame";
					is_base=1;
					id=1;
					required_parts[]={};
					conflicted_parts[]={};
					collision_data[]={};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="LongWoodenStick";
							slot_name="Material_Shelter_FrameSticks";
							quantity=1;
						};
						class Material2
						{
							type="WoodenStick";
							slot_name="Material_Shelter_Sticks";
							quantity=2;
						};
					};
				};
				class wall_base_down
				{
					name="Lash Sticks";
					id=6;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]=
					{
						"wall_wood_down",
						"wall_metal_down",
						"wall_wood_up",
						"wall_metal_up"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="LongWoodenStick";
							slot_name="Material_Shelter_FrameSticks";
							quantity=4;
						};
						class Material2
						{
							type="WoodenStick";
							slot_name="Material_Shelter_Sticks";
							quantity=5;
						};
					};
				};
				class wall_wood_down
				{
					name="Wooden Door (Planks, Layer 1)";
					id=7;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]=
					{
						"wall_metal_down",
						"wall_base_down",
						"wall_base_up"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=3;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_metal_down
				{
					name="Metal Door (Sheets, Layer 1)";
					id=8;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]=
					{
						"wall_wood_down",
						"wall_base_down",
						"wall_base_up"
					};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=4;
					class Materials
					{
						class Material1
						{
							type="MetalPlate";
							slot_name="Material_MetalSheets";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=3;
						};
					};
				};
				class wall_base_up
				{
					name="Lash Sticks (automatic)";
					id=9;
					required_parts[]=
					{
						"base",
						"wall_base_down"
					};
					conflicted_parts[]=
					{
						"wall_wood_down",
						"wall_metal_down",
						"wall_wood_up",
						"wall_metal_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=0;
					dismantle_action_type=0;
					material_type=2;
					class Materials
					{
					};
				};
				class wall_wood_up
				{
					name="Wooden Door (Planks, Layer 2)";
					id=10;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]=
					{
						"wall_metal_up",
						"wall_base_down",
						"wall_base_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=3;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
				};
				class wall_metal_up
				{
					name="Metal Door (Sheets, Layer 2)";
					id=11;
					required_parts[]=
					{
						"base"
					};
					conflicted_parts[]=
					{
						"wall_wood_up",
						"wall_base_down",
						"wall_base_up"
					};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=4;
					class Materials
					{
						class Material1
						{
							type="MetalPlate";
							slot_name="Material_MetalSheets";
							quantity=1;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=3;
						};
					};
				};
				class wall_platform
				{
					name="$STR_CfgVehicles_Construction_Part_Platform";
					id=2;
					required_parts[]={"base","wall_platform_stairs_left"};
					conflicted_parts[]=
					{
						"wall_gate"
					};
					collision_data[]=
					{
						"wall_platform_min",
						"wall_platform_max"
					};
					item_falling_data[]=
					{
						"wall_platform_fall_min",
						"wall_platform_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=5;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=15;
						};
					};
				};
				class wall_platform_stairs_left
				{
					name="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					id=3;
					required_parts[]={"wall_platform"};
					conflicted_parts[]={};
					collision_data[]={};
					item_falling_data[]=
					{
						"wall_platform_stairs_left_fall_min",
						"wall_platform_stairs_left_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=4;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=8;
						};
					};
				};
				class wall_platform_stairs_right
				{
					name="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					id=4;
					required_parts[]={"wall_platform"};
					conflicted_parts[]={};
					collision_data[]={};
					item_falling_data[]=
					{
						"wall_platform_stairs_right_fall_min",
						"wall_platform_stairs_right_fall_max"
					};
					build_action_type=2;
					dismantle_action_type=2;
					material_type=3;
					class Materials
					{
						class Material1
						{
							type="WoodenPlank";
							slot_name="Material_WoodenPlanks";
							quantity=4;
						};
						class Material2
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=8;
						};
					};
				};
				class wall_gate
				{
					name="Hang Door (Hinges)";
					is_gate=1;
					id=5;
					required_parts[]={"base"};
					conflicted_parts[]=
					{
						"wall_platform"
					};
					collision_data[]={};
					build_action_type=3;
					dismantle_action_type=1;
					material_type=2;
					class Materials
					{
						class Material1
						{
							type="Nail";
							slot_name="Material_Nails";
							quantity=2;
						};
					};
					essential_attachments[]=
					{
						"Att_CodeLock",
						"Att_CombinationLock"
					};
				};
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100;
					healthLevels[]=
					{
						
						{
							1,
							
							{
								""
							}
						},
						
						{
							0.69999999,
							
							{
								""
							}
						},
						
						{
							0.5,
							
							{
								""
							}
						},
						
						{
							0.30000001,
							
							{
								""
							}
						},
						
						{
							0,
							
							{
								""
							}
						}
					};
				};
			};
			class GlobalArmor
			{
				class FragGrenade
				{
					class Health
					{
						damage=0;
					};
					class Blood
					{
						damage=0;
					};
					class Shock
					{
						damage=0;
					};
				};
			};
			class DamageZones
			{
				class Body
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_destruct.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"body"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Down
				{
					class Health
					{
						hitpoints=1700;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Base_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=20;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_base_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Up: Wall_Base_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Base_Up";
					componentNames[]=
					{
						"wall_base_up"
					};
				};
				class Wall_Wood_Down
				{
					class Health
					{
						hitpoints=22000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_wood_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Wood_Up: Wall_Wood_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Up";
					componentNames[]=
					{
						"wall_wood_up"
					};
				};
				class Wall_Metal_Down
				{
					class Health
					{
						hitpoints=26840;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalsheets.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_metal_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Metal_Up: Wall_Metal_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Up";
					componentNames[]=
					{
						"wall_metal_up"
					};
				};
				class Wall_Platform
				{
					class Health
					{
						hitpoints=18000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Platform";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_platform"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Platform_Stairs_Left: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					componentNames[]=
					{
						"wall_platform_stairs_left"
					};
				};
				class Wall_Platform_Stairs_Right: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					componentNames[]=
					{
						"wall_platform_stairs_right"
					};
				};
				class Wall_Barbedwire_1
				{
					class Health
					{
						hitpoints=300;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							}
						};
					};
					displayName="$STR_cfgvehicles_barbedwire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0.0099999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=40;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_barbedwire_1",
						"wall_barbedwire_1_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_1"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Barbedwire_2: Wall_Barbedwire_1
				{
					displayName="$STR_cfgvehicles_barbedwire0";
					componentNames[]=
					{
						"wall_barbedwire_2",
						"wall_barbedwire_2_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_2"
					};
				};
				class Wall_Gate
				{
					class Health
					{
						hitpoints=8000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0,
								"hidden"
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_gate"
					};
					fatalInjuryCoef=-1;
				};
				class Material_WoodenLogs
				{
					class Health
					{
						hitpoints=500;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_WoodenLogs"
					};
					inventorySlots[]=
					{
						"Material_WoodenLogs"
					};
					fatalInjuryCoef=-1;
				};
				class Material_MetalWire
				{
					class Health
					{
						hitpoints=200;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\crafting\data\string_metalwire_destruct.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_MetalWire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_MetalWire"
					};
					inventorySlots[]=
					{
						"Material_MetalWire"
					};
					fatalInjuryCoef=-1;
				};
			};
		};
	};

	class VPF_DoorBuilt : VPF_Door
	{
		vpfSpawnUpper = 1;
		displayName = "Stick Door (Fully Built)";
		vpfPrebuilt[] = { "base", "wall_base_down", "wall_base_up", "wall_gate" };
	};

	class VPF_DoorWoodBuilt : VPF_Door
	{
		vpfSpawnUpper = 1;
		displayName = "Wooden Door (Fully Built)";
		vpfPrebuilt[] = { "base", "wall_wood_down", "wall_wood_up", "wall_gate" };
	};

	class VPF_DoorMetalBuilt : VPF_Door
	{
		vpfSpawnUpper = 1;
		displayName = "Metal Door (Fully Built)";
		vpfPrebuilt[] = { "base", "wall_metal_down", "wall_metal_up", "wall_gate" };
	};


	// Standalone sandbag wall (modules LowSandbagWall / HighSandbagWall). Placed on the ground from a kit, arrives fully built, taken down with a shovel.
	// The fence frame carries collision, health and build state; a client-side prop (VPF_PropSandbagLong, sized by the vpfProp* values below) draws the sandbags.
	// vpfScaleX = length / 3.5, vpfScaleY = height of both halves. vpfPropShift moves the visible sandbags over the collision. The collision is a slab only about 0.12 m thick (measured), so the bags are kept thin and centred on it: the player's own radius keeps the body from sinking far into them. vpfGhostScaleZ is only the thickness of the placement hologram.
	class VPF_SandbagWall : VPF_StructureBase
	{
		scope = 0;
		displayName = "Sandbag Wall";
		descriptionShort = "A wall of stacked sandbags. Take it down with a shovel.";
		attachments[] = {};
		vpfScaleX = 0.9;
		vpfScaleY = 0.8;
		vpfScaleZ = 0.6;
		vpfGhostScaleZ = 3.3;
		vpfWallOffset = 0.0;
		vpfHalfHeight = 0.5;
		vpfPropLength = 3.3;
		vpfPropThickness = 0.5;
		vpfPropHeightLow = 1.05;
		vpfPropHeightHigh = 2.1;
		vpfPropShift = 0.0;
		vpfPropSink = 0.03;
		class Construction
		{
			class wall
			{
				class base
				{
					name="$STR_CfgVehicles_Construction_Part_Base";
					is_base=1;
					id=1;
					required_parts[]={};
					conflicted_parts[]={};
					collision_data[]={};
					build_action_type=0;
					dismantle_action_type=4;
					dismantle_text_override="Take Down";
					material_type=1;
					class Materials
					
					{
					};
				};
				class wall_base_down
				{
					name="$STR_CfgVehicles_Construction_Part_Base_Down";
					id=6;
					required_parts[]={"base"};
					conflicted_parts[]={};
					collision_data[]=
					{
						"wall_down_min",
						"wall_down_max"
					};
					build_action_type=0;
					dismantle_action_type=4;
					dismantle_text_override="Take Down";
					material_type=2;
					class Materials
					
					{
					};
				};
				class wall_base_up
				{
					name="$STR_CfgVehicles_Construction_Part_Base_Up";
					id=9;
					required_parts[]={"base","wall_base_down"};
					conflicted_parts[]={};
					collision_data[]=
					{
						"wall_up_min",
						"wall_up_max"
					};
					build_action_type=0;
					dismantle_action_type=4;
					dismantle_text_override="Take Down";
					material_type=2;
					class Materials
					
					{
					};
				};
				class wall_gate
				{
					name="$STR_CfgVehicles_Construction_Part_Gate";
					is_gate=1;
					id=5;
					required_parts[]={"base"};
					conflicted_parts[]={};
					collision_data[]={};
					build_action_type=0;
					dismantle_action_type=0;
					material_type=5;
					class Materials
					
					{
					};
					essential_attachments[]=
					{
						"Att_CodeLock",
						"Att_CombinationLock"
					};
				};
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100;
					healthLevels[]=
					{
						
						{
							1,
							
							{
								""
							}
						},
						
						{
							0.69999999,
							
							{
								""
							}
						},
						
						{
							0.5,
							
							{
								""
							}
						},
						
						{
							0.30000001,
							
							{
								""
							}
						},
						
						{
							0,
							
							{
								""
							}
						}
					};
				};
			};
			class GlobalArmor
			{
				class FragGrenade
				{
					class Health
					{
						damage=0;
					};
					class Blood
					{
						damage=0;
					};
					class Shock
					{
						damage=0;
					};
				};
			};
			class DamageZones
			{
				class Body
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_destruct.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"body"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Down
				{
					class Health
					{
						hitpoints=8000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Base_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=20;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_base_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Base_Up: Wall_Base_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Base_Up";
					componentNames[]=
					{
						"wall_base_up"
					};
				};
				class Wall_Wood_Down
				{
					class Health
					{
						hitpoints=6000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_wood_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Wood_Up: Wall_Wood_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Wood_Up";
					componentNames[]=
					{
						"wall_wood_up"
					};
				};
				class Wall_Metal_Down
				{
					class Health
					{
						hitpoints=7320;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalsheets.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_metalsheets_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_metal_down"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Metal_Up: Wall_Metal_Down
				{
					displayName="$STR_CfgVehicles_Construction_Part_Metal_Up";
					componentNames[]=
					{
						"wall_metal_up"
					};
				};
				class Wall_Platform
				{
					class Health
					{
						hitpoints=18000;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_Construction_Part_Platform";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_platform"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Platform_Stairs_Left: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Right";
					componentNames[]=
					{
						"wall_platform_stairs_left"
					};
				};
				class Wall_Platform_Stairs_Right: Wall_Platform
				{
					displayName="$STR_CfgVehicles_Construction_Part_Platform_Stairs_Left";
					componentNames[]=
					{
						"wall_platform_stairs_right"
					};
				};
				class Wall_Barbedwire_1
				{
					class Health
					{
						hitpoints=300;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\barbed_wire.rvmat"
								}
							}
						};
					};
					displayName="$STR_cfgvehicles_barbedwire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0.0099999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=40;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_barbedwire_1",
						"wall_barbedwire_1_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_1"
					};
					fatalInjuryCoef=-1;
				};
				class Wall_Barbedwire_2: Wall_Barbedwire_1
				{
					displayName="$STR_cfgvehicles_barbedwire0";
					componentNames[]=
					{
						"wall_barbedwire_2",
						"wall_barbedwire_2_mounted"
					};
					inventorySlots[]=
					{
						"Wall_Barbedwire_2"
					};
				};
				class Wall_Gate
				{
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_metalwire.rvmat"
								}
							},
							
							{
								0,
								"hidden"
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=0;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"wall_gate"
					};
					fatalInjuryCoef=-1;
				};
				class Material_WoodenLogs
				{
					class Health
					{
						hitpoints=500;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\camping\data\fence_pile_of_planks.rvmat"
								}
							}
						};
					};
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=53;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_WoodenLogs"
					};
					inventorySlots[]=
					{
						"Material_WoodenLogs"
					};
					fatalInjuryCoef=-1;
				};
				class Material_MetalWire
				{
					class Health
					{
						hitpoints=200;
						transferToGlobalCoef=0;
						healthLevels[]=
						{
							
							{
								1,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.69999999,
								
								{
									"DZ\gear\crafting\data\string_metalwire.rvmat"
								}
							},
							
							{
								0.5,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0.30000001,
								
								{
									"DZ\gear\crafting\data\string_metalwire_damage.rvmat"
								}
							},
							
							{
								0,
								
								{
									"DZ\gear\crafting\data\string_metalwire_destruct.rvmat"
								}
							}
						};
					};
					displayName="$STR_CfgVehicles_MetalWire0";
					class ArmorType
					{
						class Projectile
						{
							class Health
							{
								damage=1;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class Melee
						{
							class Health
							{
								damage=0.64999998;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
						class FragGrenade
						{
							class Health
							{
								damage=35;
							};
							class Blood
							{
								damage=0;
							};
							class Shock
							{
								damage=0;
							};
						};
					};
					componentNames[]=
					{
						"Material_MetalWire"
					};
					inventorySlots[]=
					{
						"Material_MetalWire"
					};
					fatalInjuryCoef=-1;
				};
			};
		};
	};

	class VPF_SandbagWallLow : VPF_SandbagWall
	{
		scope = 2;
		displayName = "Sandbag Wall (Low)";
		descriptionShort = "A chest-high wall of stacked sandbags. Take it down with a shovel to get the kit back.";
		vpfPrebuilt[] = { "base", "wall_base_down" };
	};

	class VPF_SandbagWallHigh : VPF_SandbagWall
	{
		scope = 2;
		displayName = "Sandbag Wall (High)";
		descriptionShort = "A head-high wall of stacked sandbags. Take it down with a shovel to get the kit back.";
		vpfPrebuilt[] = { "base", "wall_base_down", "wall_base_up" };
	};

	// A single small plank nailed over any part of a wall or gap (module PlankByPlankBoarding). Same prebuilt frame as the low sandbag wall, shrunk to plank size (see VPF_PlankBoard.c).
	// vpfScaleX/Y/Z size the collision, vpfProp* the visible plank, vpfGhostScale* the placement hologram.
	class VPF_PlankBoard : VPF_SandbagWallLow
	{
		scope = 2;
		displayName = "Nailed Small Plank Board";
		descriptionShort = "A small plank nailed to the wall. Take it down with an axe, a crowbar or a shovel to get the kit back.";
		vpfScaleX = 0.21;
		vpfScaleY = 0.14;
		vpfScaleZ = 0.3;
		vpfGhostScaleX = 0.2;
		vpfGhostScaleY = 0.22;
		vpfGhostScaleZ = 0.12;
		vpfWallOffset = 0.005;
		vpfHalfHeight = 0.09;
		vpfPropLength = 0.8;
		vpfPropThickness = 0.03;
		vpfPropWidth = 0.17;
		vpfPrebuilt[] = { "base", "wall_base_down" };
		// A nailed plank is flimsy: unlike the sandbag wall it falls to a few axe swings, a handful of bullets or any explosion.
		// Own full copy of the damage system (nested classes of the sandbag parent cannot be inherited), only the plank zone differs.
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 100;
					healthLevels[] = { { 1, { "" } }, { 0.7, { "" } }, { 0.5, { "" } }, { 0.3, { "" } }, { 0, { "" } } };
				};
			};
			class GlobalArmor
			{
				class FragGrenade
				{
					class Health { damage = 0; };
					class Blood { damage = 0; };
					class Shock { damage = 0; };
				};
			};
			class DamageZones
			{
				class Body
				{
					class Health
					{
						hitpoints = 100;
						transferToGlobalCoef = 0;
						healthLevels[] = { { 1, { "DZ\gear\camping\data\fence_pile_of_planks.rvmat" } }, { 0.7, { "DZ\gear\camping\data\fence_pile_of_planks.rvmat" } }, { 0.5, { "DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat" } }, { 0.3, { "DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat" } }, { 0, { "DZ\gear\camping\data\fence_pile_of_planks_destruct.rvmat" } } };
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 0; };
							class Blood { damage = 0; };
							class Shock { damage = 0; };
						};
						class Melee
						{
							class Health { damage = 0; };
							class Blood { damage = 0; };
							class Shock { damage = 0; };
						};
						class FragGrenade
						{
							class Health { damage = 0; };
							class Blood { damage = 0; };
							class Shock { damage = 0; };
						};
					};
					componentNames[] = { "body" };
					fatalInjuryCoef = -1;
				};
				class Wall_Base_Down
				{
					class Health
					{
						hitpoints = 500;
						transferToGlobalCoef = 0;
						healthLevels[] = { { 1, { "DZ\gear\camping\data\fence_pile_of_planks.rvmat" } }, { 0.7, { "DZ\gear\camping\data\fence_pile_of_planks_worn.rvmat" } }, { 0.5, { "DZ\gear\camping\data\fence_pile_of_planks_damage.rvmat" } }, { 0.3, { "DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat" } }, { 0, { "DZ\gear\camping\data\fence_pile_of_planks_bdamage.rvmat" } } };
					};
					displayName = "$STR_CfgVehicles_Construction_Part_Base_Down";
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 0; };
						};
						class Melee
						{
							class Health { damage = 6; };
							class Blood { damage = 0; };
							class Shock { damage = 0; };
						};
						class FragGrenade
						{
							class Health { damage = 20; };
							class Blood { damage = 0; };
							class Shock { damage = 0; };
						};
					};
					componentNames[] = { "wall_base_down" };
					fatalInjuryCoef = -1;
				};
				class Wall_Base_Up : Wall_Base_Down
				{
					displayName = "$STR_CfgVehicles_Construction_Part_Base_Up";
					componentNames[] = { "wall_base_up" };
				};
			};
		};
	};

	// The full-plank board: collision, ghost and prop sized for a whole 1.25 x 0.2 m plank
	class VPF_PlankBoardLarge : VPF_PlankBoard
	{
		displayName = "Nailed Plank Board";
		descriptionShort = "A plank nailed to the wall. Take it down with an axe, a crowbar or a shovel to get the kit back.";
		vpfScaleX = 0.33;
		vpfScaleY = 0.17;
		vpfGhostScaleX = 0.305;
		vpfGhostScaleY = 0.24;
		vpfHalfHeight = 0.1;
		vpfPropLength = 1.25;
		vpfPropThickness = 0.045;
		vpfPropWidth = 0.2;
	};
};
