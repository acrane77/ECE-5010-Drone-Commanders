using Godot;
using System;

public partial class GlobalHand : CanvasLayer
{
	private ItemInSlot _held_stack;
	private Label _count_label;
	private TextureRect _icon;
	
	public Inventory player_inventory {get; set;}
	public Inventory second_active_inventory {get; set;}
	
	public static GlobalHand Instance {get; private set;}
	
	public override void _Ready() {
		Instance = this;
		_icon = GetNode<TextureRect>("TextureRect");
		_count_label = GetNode<Label>("TextureRect/Label");
		
		_updateVisuals();
	}
	
	public override void _Process(double delta) {
		if (_held_stack != null) {
			_icon.GlobalPosition = GetViewport().GetMousePosition() - (_icon.Size/2);
		}
	}
	
	private void _updateVisuals() {
		if (_held_stack?.item != null) {
			_icon.Texture = _held_stack.item.sprite;
			_count_label.Text = _held_stack.amount.ToString();
			_icon.Visible = true;
		} else {
			_icon.Visible = false;
		}
	}
	
	public ItemInSlot swap(ItemInSlot incoming, Vector2 icon_size) {
		_icon.CustomMinimumSize = icon_size;
		_icon.Size = icon_size;
		
		ItemInSlot temp = _held_stack;
		_held_stack = incoming?.Duplicate() as ItemInSlot;
		
		_updateVisuals();
		return temp;
	}

	public bool isHolding() {
		return (_held_stack != null) && (_held_stack.item != null);
	}
	
	public ItemInSlot getHeldStack() {
		return _held_stack;
	}
	
	public void updateHeldStack() {
		if (_held_stack != null && _held_stack.amount <= 0) {
			_held_stack = null;
		}
		_updateVisuals();
	}
	
	public void dropHeldItem() {
		if (_held_stack == null || _held_stack.item == null) {
			// Not holding an item
			return;
		}
		for (int i = 0; i < _held_stack.amount; i++) {
			player_inventory.insert(_held_stack.item);
		}
		
		_held_stack = null;
		_updateVisuals();
	}
}
