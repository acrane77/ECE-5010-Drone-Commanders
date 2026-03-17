using Godot;
using System.Linq;

public partial class PlayerInventoryUI : Control
{
	private Inventory _inventory;
	private InventorySlot[] _slots;
	
	private void _updateSlots() {
		for (int i = 0; i < _slots.Length; i++) {
			_slots[i].inventory = _inventory;
			_slots[i].setSlotIndex(i);
			_slots[i].update(_inventory.slots[i]);
		}
	}
	
	private void _OnVisibilityChanged() {
		GlobalEvents.Instance.objects_blocking_player_input += 
			Visible ? 1 : -1;
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		
		VisibilityChanged += _OnVisibilityChanged;
		
		_inventory = GD.Load<Inventory>("res://ui/Inventory/PlayerInventory.tres");
		
		// Get all child nodes of GridContainer and put them in the array
		_slots = GetNode<GridContainer>("CenterContainer/VBoxContainer/NinePatchRect/GridContainer")
			.GetChildren()
			.Cast<InventorySlot>()
			.ToArray();
		
		_inventory.Update += _updateSlots;
		_updateSlots();
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
