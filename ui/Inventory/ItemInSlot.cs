using Godot;
using System;

[GlobalClass]
public partial class ItemInSlot : Resource
{
	[Export]
	public InventoryItem item {get; set;}
	
	[Export]
	public int amount {get; set;}
}
