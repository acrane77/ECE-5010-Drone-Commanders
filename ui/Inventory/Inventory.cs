using Godot;
using System;

[GlobalClass]
public partial class Inventory : Resource
{
	private const int INVENTORY_SIZE = 24;
	
	[Export]
	public InventoryItem[] items {get; set;} = new InventoryItem[INVENTORY_SIZE];
}
