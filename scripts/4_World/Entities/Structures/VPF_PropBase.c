// Client-side decoration prop. Never an action target, otherwise a prop standing in front of a structure would take over the cursor and hide the structure's prompts.
// It also must not obstruct: the inventory vicinity list and the action target filter drop every object that has an obstructing object between it and the player's head,
// so a built door covered in props vanished from the Tab menu from every position.
class VPF_PropBase : House
{
	override bool CanBeActionTarget()
	{
		return false;
	}

	override bool CanObstruct()
	{
		return false;
	}

	override bool CanProxyObstruct()
	{
		return false;
	}
}
