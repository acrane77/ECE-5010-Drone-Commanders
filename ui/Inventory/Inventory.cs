using Godot;
using System;

[GlobalClass]
public partial class Inventory : Resource
{
	private const int INVENTORY_SIZE = 24;
	private const int MAX_STACK_SIZE = 256;
	
	[Export]
	public ItemInSlot[] slots {get; set;} = new ItemInSlot[INVENTORY_SIZE];
	
	[Signal]
	public delegate void UpdateEventHandler();
		
	public Inventory() {
		for (int i = 0; i < INVENTORY_SIZE; i++) {
			if (slots[i] == null) {
				slots[i] = new ItemInSlot();
			}
		}
	}
	
	public void insert(InventoryItem inv_item) {
		
		foreach (var slot in slots) {
			if (slot != null && slot.item == inv_item && slot.amount < MAX_STACK_SIZE) {
				slot.amount++;
				EmitSignal(SignalName.Update);
				return;
			}
		}
		
		for (int i = 0; i < slots.Length; i++) {
			// Make null slots empty ItemInSlot instead
			if (slots[i] == null) {
				slots[i] = new ItemInSlot();
			}
			
			if (slots[i].item == null) {
				slots[i].item = inv_item;
				slots[i].amount = 1;
				EmitSignal(SignalName.Update);
				return;
			}
		}
	}
	
	public Inventory clone() {
		Inventory copy = (Inventory)this.Duplicate();
		copy.slots = new ItemInSlot[this.slots.Length];
		
		for (int i = 0; i < this.slots.Length; i++) {
			if (this.slots[i] != null) 
				copy.slots[i] = (ItemInSlot)this.slots[i].Duplicate();
			else 
				copy.slots[i] = new ItemInSlot();
		}
		return copy;
	}
}
