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
	
	public void insert(InventoryItem inv_item) 
	{
		if (inv_item == null) return;
		if (slots == null) {
			slots = new ItemInSlot[INVENTORY_SIZE];
		}

		for (int i = 0; i < slots.Length; i++) {
			if (slots[i]?.item != null) {
				if (slots[i].item.name == inv_item.name) {
					slots[i].amount++;
					EmitSignal(SignalName.Update);
					return;
				}
			}
		}

		for (int i = 0; i < slots.Length; i++) {
			if (slots[i] == null) slots[i] = new ItemInSlot();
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
	
	public bool hasResource(string resource_name, int amount) {
		int total = 0;
		
		foreach (ItemInSlot slot in slots) {
			if(slot != null && slot.item != null && slot.item.name == resource_name) {
				total += slot.amount;
			}
		}
		
		return (total >= amount);
	}
	
	public void deductResource(string resource_name, int amount) {
		int remaining = amount;
		
		foreach (ItemInSlot slot in slots) {
			if (slot != null && slot.item != null && slot.item.name == resource_name) {
				if (slot.amount >= remaining) {
					slot.amount -= remaining;
					if (slot.amount == 0) {
						slot.item = null;
					}
					break;
				} else {
					remaining -= slot.amount;
					slot.amount = 0;
					slot.item = null;
				}
			}
		}
		
		EmitSignal(SignalName.Update);
	}
}
