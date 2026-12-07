// Every kit is free: one long stick lashed with rope. The real cost is paid in materials after the frame is placed.
class CraftVPFKitBase extends RecipeBase
{
	string GetKitClass()
	{
		return "";
	}

	string GetRecipeName()
	{
		return "";
	}

	string GetModuleId()
	{
		return "";
	}

	override void Init()
	{
		m_Name = GetRecipeName();
		m_IsInstaRecipe = false;
		m_AnimationLength = 1.5;
		m_Specialty = 0.01;

		m_MinDamageIngredient[0] = -1;
		m_MaxDamageIngredient[0] = 3;
		m_MinQuantityIngredient[0] = 1;
		m_MaxQuantityIngredient[0] = -1;

		m_MinDamageIngredient[1] = -1;
		m_MaxDamageIngredient[1] = 3;
		m_MinQuantityIngredient[1] = -1;
		m_MaxQuantityIngredient[1] = -1;

		InsertIngredient(0, "LongWoodenStick");
		m_IngredientAddHealth[0] = 0;
		m_IngredientSetHealth[0] = -1;
		m_IngredientAddQuantity[0] = -1;
		m_IngredientDestroy[0] = false;
		m_IngredientUseSoftSkills[0] = false;

		InsertIngredient(1, "Rope");
		m_IngredientAddHealth[1] = 0;
		m_IngredientSetHealth[1] = -1;
		m_IngredientAddQuantity[1] = 0;
		m_IngredientDestroy[1] = true;
		m_IngredientUseSoftSkills[1] = false;

		AddResult(GetKitClass());
		m_ResultSetFullQuantity[0] = false;
		m_ResultSetQuantity[0] = 1;
		m_ResultSetHealth[0] = -1;
		m_ResultInheritsHealth[0] = -1;
		m_ResultInheritsColor[0] = -1;
		m_ResultToInventory[0] = -2;
		m_ResultUseSoftSkills[0] = false;
		m_ResultReplacesIngredient[0] = -1;
	}

	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		return VPF_Modules.IsEnabled(GetModuleId());
	}
}

class CraftVPFBarricadeKit extends CraftVPFKitBase
{
	override string GetKitClass()
	{
		return "VPF_WindowBarricadeKit";
	}

	override string GetRecipeName()
	{
		return "Craft Window Barricade Kit";
	}

	override string GetModuleId()
	{
		return "WindowBarricades";
	}
}

class CraftVPFTallBarricadeKit extends CraftVPFKitBase
{
	override string GetKitClass()
	{
		return "VPF_TallBarricadeKit";
	}

	override string GetRecipeName()
	{
		return "Craft Doorway Barricade Kit";
	}

	override string GetModuleId()
	{
		return "WindowBarricades";
	}
}

class CraftVPFDoorKit extends CraftVPFKitBase
{
	override string GetKitClass()
	{
		return "VPF_DoorKit";
	}

	override string GetRecipeName()
	{
		return "Craft Door Kit";
	}

	override string GetModuleId()
	{
		return "PrimitiveDoors";
	}
}

// Barricade boards are sawn from a full plank: 3 small planks per plank
class CraftVPFSmallPlank extends RecipeBase
{
	override void Init()
	{
		m_Name = "Saw into Small Planks";
		m_IsInstaRecipe = false;
		m_AnimationLength = 1.5;
		m_Specialty = 0.01;

		m_MinDamageIngredient[0] = -1;
		m_MaxDamageIngredient[0] = 3;
		m_MinQuantityIngredient[0] = 1;
		m_MaxQuantityIngredient[0] = -1;

		m_MinDamageIngredient[1] = -1;
		m_MaxDamageIngredient[1] = 3;
		m_MinQuantityIngredient[1] = -1;
		m_MaxQuantityIngredient[1] = -1;

		InsertIngredient(0, "WoodenPlank");
		m_IngredientAddHealth[0] = 0;
		m_IngredientSetHealth[0] = -1;
		m_IngredientAddQuantity[0] = -1;
		m_IngredientDestroy[0] = false;
		m_IngredientUseSoftSkills[0] = false;

		// Recipes are cached before clients receive the server config; filter the tool in CanDo instead.
		InsertIngredient(1, "Inventory_Base");
		m_IngredientAddHealth[1] = -2;
		m_IngredientSetHealth[1] = -1;
		m_IngredientAddQuantity[1] = 0;
		m_IngredientDestroy[1] = false;
		m_IngredientUseSoftSkills[1] = true;

		AddResult("VPF_SmallPlank");
		m_ResultSetFullQuantity[0] = false;
		m_ResultSetQuantity[0] = 3;
		m_ResultSetHealth[0] = -1;
		m_ResultInheritsHealth[0] = 0;
		m_ResultInheritsColor[0] = -1;
		m_ResultToInventory[0] = -2;
		m_ResultUseSoftSkills[0] = false;
		m_ResultReplacesIngredient[0] = -1;
	}

	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		// Small planks are WoodenPlanks too but cannot be sawn again
		if (!ingredients[0] || !ingredients[1] || ingredients[0].IsInherited(VPF_SmallPlank) || ingredients[1].IsKindOf("WoodenPlank"))
			return false;

		if (!VPF_Modules.IsEnabled("PrimitiveDoors") && !VPF_Modules.IsEnabled("WindowBarricades") && !VPF_Modules.IsEnabled("PlankByPlankBoarding"))
			return false;

		foreach (string tool : VPFConfig.Get().Crafting.SmallPlankTools)
		{
			if (GetGame().IsKindOf(ingredients[1].GetType(), tool))
				return true;
		}
		return false;
	}
}

// Plank boards are a plank with nails hammered through it: a small plank takes 4 nails, a full plank takes 6
class CraftVPFPlankBoardKitBase extends RecipeBase
{
	string GetPlankClass()
	{
		return "";
	}

	string GetKitClass()
	{
		return "";
	}

	string GetRecipeName()
	{
		return "";
	}

	int GetNailCount()
	{
		return 4;
	}

	override void Init()
	{
		m_Name = GetRecipeName();
		m_IsInstaRecipe = false;
		m_AnimationLength = 1.5;
		m_Specialty = 0.01;

		m_MinDamageIngredient[0] = -1;
		m_MaxDamageIngredient[0] = 3;
		m_MinQuantityIngredient[0] = 1;
		m_MaxQuantityIngredient[0] = -1;

		m_MinDamageIngredient[1] = -1;
		m_MaxDamageIngredient[1] = 3;
		m_MinQuantityIngredient[1] = GetNailCount();
		m_MaxQuantityIngredient[1] = -1;

		InsertIngredient(0, GetPlankClass());
		m_IngredientAddHealth[0] = 0;
		m_IngredientSetHealth[0] = -1;
		m_IngredientAddQuantity[0] = -1;
		m_IngredientDestroy[0] = false;
		m_IngredientUseSoftSkills[0] = false;

		InsertIngredient(1, "Nail");
		m_IngredientAddHealth[1] = 0;
		m_IngredientSetHealth[1] = -1;
		m_IngredientAddQuantity[1] = 0 - GetNailCount();
		m_IngredientDestroy[1] = false;
		m_IngredientUseSoftSkills[1] = false;

		AddResult(GetKitClass());
		m_ResultSetFullQuantity[0] = false;
		m_ResultSetQuantity[0] = 1;
		m_ResultSetHealth[0] = -1;
		m_ResultInheritsHealth[0] = -1;
		m_ResultInheritsColor[0] = -1;
		m_ResultToInventory[0] = -2;
		m_ResultUseSoftSkills[0] = false;
		m_ResultReplacesIngredient[0] = -1;
	}

	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		return VPF_Modules.IsEnabled("PlankByPlankBoarding");
	}
}

class CraftVPFSmallPlankBoardKit extends CraftVPFPlankBoardKitBase
{
	override string GetPlankClass()
	{
		return "VPF_SmallPlank";
	}

	override string GetKitClass()
	{
		return "VPF_NailedSmallPlankBoardKit";
	}

	override string GetRecipeName()
	{
		return "Nail Small Plank Board";
	}

	override int GetNailCount()
	{
		return 4;
	}
}

class CraftVPFPlankBoardKit extends CraftVPFPlankBoardKitBase
{
	override string GetPlankClass()
	{
		return "WoodenPlank";
	}

	override string GetKitClass()
	{
		return "VPF_NailedPlankBoardKit";
	}

	override string GetRecipeName()
	{
		return "Nail Plank Board";
	}

	override int GetNailCount()
	{
		return 6;
	}

	// A small plank is a WoodenPlank too, but only a full one makes a full board
	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		if (ingredients[0] && ingredients[0].IsInherited(VPF_SmallPlank))
			return false;

		return super.CanDo(ingredients, player);
	}
}