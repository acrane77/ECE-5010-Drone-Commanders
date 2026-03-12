using Godot;
using System.Linq;

public partial class InventoryUi : Control
{
	private Inventory _inventory;
	private InventorySlot[] _slots;
	
	private void _updateSlots() {
		for (int i = 0; i < _slots.Length; i++) {
			_slots[i].update(_inventory.items[i]);
		}
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_inventory = GD.Load<Inventory>("res://ui/Inventory/PlayerInventory.tres");
		
		// Get all child nodes of GridContainer and put them in the array
		_slots = GetNode<GridContainer>("NinePatchRect/GridContainer")
			.GetChildren()
			.Cast<InventorySlot>()
			.ToArray();
			
		_updateSlots();
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
