using Godot;
using System;

[GlobalClass]
public partial class Inventory : Resource
{
	private const int INVENTORY_SIZE = 24;
	
	[Export]
	public ItemInSlot[] slots {get; set;} = new ItemInSlot[INVENTORY_SIZE];
	
	[Signal]
	public delegate void UpdateEventHandler();
	
	public void insert(InventoryItem inv_item) {
		
		ItemInSlot found_slot = null;
		
		foreach (var slot in slots) {
			if (slot.item == inv_item) {
				found_slot = slot;
				break;
			}
		}
		
		if (found_slot != null) {
			found_slot.amount++;
		} else {
			foreach (var slot in slots) {
				if (slot.item == null) {
					slot.item = inv_item;
					slot.amount = 1;
					break;
				}
			}
		}
		
		EmitSignal(SignalName.Update);
	}
}
