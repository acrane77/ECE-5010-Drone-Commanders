using Godot;
using System;

[GlobalClass]
public partial class InventoryItem : Resource
{
	[Export]
	public string name {get; set;} = "";
	
	[Export]
	public Texture2D sprite {get; set;}
}
