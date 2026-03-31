using Godot;
using System.Linq;

public partial class PlayerInventoryUI : InventoryUI
{
	public ColorRect color_rect; 

	public override void _Ready()
	{
		base._Ready();
		color_rect = GetNode<ColorRect>("ColorRect");
	}

}
