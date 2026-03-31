using Godot;
using System;

public partial class Asteroid : Area2D
{
	public SpawnArea spawner;
	public bool enabled;
	public Sprite2D Asteroid_Sprite;
	private Godot.Collections.Array<InventoryItem> possible_drops;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		AddToGroup("asteroids");
		
		enabled = false;
		Asteroid_Sprite = GetNode<Sprite2D>("Asteroid_Sprite");
		
		
		possible_drops = 
			new Godot.Collections.Array<InventoryItem> {
				GD.Load<InventoryItem>("res://ui/Inventory/Items/Solids/Lithium.tres"),
				GD.Load<InventoryItem>("res://ui/Inventory/Items/Solids/Titanium.tres"),
			};
		this.BodyEntered += OnBodyEntered;
		this.BodyExited += OnBodyExited;
		this.AreaEntered += OnAreaEntered;
	}
	
	private void OnTimerTimeout()
	{
		enabled = true;
		this.SetVisible(true);
	}
	
	private void OnBodyEntered(Node2D body)
	{
		if (enabled)
		{
			if (body is Player player) {
				player.asteroid = this;
				player.mine_target = this;
			} else if (body is Drone drone) drone.asteroid = this;
		}
	}
	
	private void OnBodyExited(Node2D body)
	{
		if (enabled)
		{
			if (body is Player player) 
			{
				if (player.asteroid == this){
					player.asteroid = null;
					player.mine_target = null;
				}
			} 
			else if (body is Drone drone) 
			{
				if (drone.asteroid == this) drone.asteroid = null;
			}
		}
	}
	
	private void OnAreaEntered(Area2D area)
	{
		if (area is Asteroid asteroid) 
		{
			if (!asteroid.enabled && !asteroid.IsQueuedForDeletion()) 
			{
				if (asteroid.spawner != null) asteroid.spawner.Destroyed();
				asteroid.QueueFree();
			}
		}
	}
	
	public InventoryItem GetRandomDrop() {
		int index = (int)(GD.Randi() % possible_drops.Count);
		InventoryItem inv_item = (InventoryItem)possible_drops[index].Duplicate(true);
		return inv_item;
	}
	
}
