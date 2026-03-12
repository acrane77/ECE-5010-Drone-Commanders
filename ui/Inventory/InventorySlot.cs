using Godot;
using System;

public partial class InventorySlot : Panel
{
	private TextureRect _item_texture {get; set;}
	
	public void update(InventoryItem item) {
		
		if (item == null) {
			_item_texture.Visible = false;
		} else {
			_item_texture.Visible = true;
			_item_texture.SetTexture(item.sprite);
		}
		
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_item_texture = GetNode<TextureRect>("ItemTexture");
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
