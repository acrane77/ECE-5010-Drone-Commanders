using Godot;
using System;

public partial class GlobalHand : CanvasLayer
{
	private ItemInSlot _heldStack;
	private Label _countLabel;
	private TextureRect _icon;

	public static GlobalHand Instance {get; private set;}
	
	public override void _Ready() {
		Instance = this;
		_icon = GetNode<TextureRect>("TextureRect");
		_countLabel = GetNode<Label>("TextureRect/Label");
		
		_updateVisuals();
	}
	
	public override void _Process(double delta) {
		if (_heldStack != null) {
			_icon.GlobalPosition = GetViewport().GetMousePosition() - (_icon.Size/2);
		}
	}
	
	private void _updateVisuals() {
		if (_heldStack?.item != null) {
			_icon.Texture = _heldStack.item.sprite; // Assuming InventoryItem has an Icon
			_countLabel.Text = _heldStack.amount.ToString();
			_icon.Visible = true;
		} else {
			_icon.Visible = false;
		}
	}
	
	public ItemInSlot swap(ItemInSlot incoming, Vector2 icon_size) {
		_icon.CustomMinimumSize = icon_size;
		_icon.Size = icon_size;
		
		ItemInSlot temp = _heldStack;
		_heldStack = incoming?.Duplicate() as ItemInSlot;
		
		_updateVisuals();
		
		return temp;
	}

	public bool isHolding() {
		return (_heldStack != null) && (_heldStack.item != null);
	}
}
