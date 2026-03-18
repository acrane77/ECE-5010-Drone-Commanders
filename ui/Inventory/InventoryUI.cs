using Godot;
using System.Linq;

public partial class InventoryUI : Control
{
	[Export]
	public string inventory_path;
	
	private Inventory _inventory;
	private InventorySlot[] _slots;
	
	private void _updateSlots() {
		for (int i = 0; i < _slots.Length; i++) {
			_slots[i].inventory = _inventory;
			_slots[i].setSlotIndex(i);
			_slots[i].update(_inventory.slots[i]);
		}
	}
	
	public override void _Ready()
	{
		VisibilityChanged += _OnVisibilityChanged;
		
		// Get all child nodes of GridContainer and put them in the array
		_slots = GetNode<GridContainer>("CenterContainer/VBoxContainer/NinePatchRect/GridContainer")
			.GetChildren()
			.Cast<InventorySlot>()
			.ToArray();
		
		if (!string.IsNullOrEmpty(inventory_path))
		{
			setInventory(GD.Load<Inventory>(inventory_path));
		}
	}
	
	private void _OnVisibilityChanged() {
		GlobalEvents.Instance.objects_blocking_player_input += 
			Visible ? 1 : -1;
	}

	public void setInventory(Inventory newInventory)
	{
		if (_inventory != null) {
			_inventory.Update -= _updateSlots;
		}
		
		_inventory = newInventory;
		_inventory.Update += _updateSlots;
		_updateSlots();
	}
	
	public Inventory getInventory(){
		return _inventory;
	}
}
