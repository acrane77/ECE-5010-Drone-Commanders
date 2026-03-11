using Godot;
using System;

[GlobalClass]
public partial class Inventory : Resource
{
	private const int INVENTORY_SIZE = 25;
	
	[Export]
	public InventoryItem[] Items {get; set;} = new InventoryItem[INVENTORY_SIZE];
}
