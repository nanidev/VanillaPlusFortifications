modded class PluginRecipesManager
{
	override void RegisterRecipies()
	{
		super.RegisterRecipies();
		RegisterRecipe(new CraftVPFSmallPlank);
		RegisterRecipe(new CraftVPFBarricadeKit);
		RegisterRecipe(new CraftVPFTallBarricadeKit);
		RegisterRecipe(new CraftVPFDoorKit);
		RegisterRecipe(new CraftVPFSandbagLowKit);
		RegisterRecipe(new CraftVPFSandbagHighKit);
		RegisterRecipe(new CraftVPFSpikeTrap);
		RegisterRecipe(new CraftVPFSmallPlankBoardKit);
		RegisterRecipe(new CraftVPFPlankBoardKit);
	}
}
