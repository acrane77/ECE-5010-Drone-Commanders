using Godot;
using System;

public partial class SpaceStation : Area2D
{
	[Export] public PackedScene drone {get; set;}
	
	[Export] public int player_health;
	[Export] public float player_speed;
	[Export] public int drone_health;
	[Export] public float drone_speed;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		AddToGroup("station");
		
		this.BodyEntered += OnBodyEntered;
	}
	
	public void AddDrone()
	{
		// Creates new drone instance
		Node2D new_drone = drone.Instantiate<Drone>();
		
		// Sets initial values for the new drone
		new_drone.Set("movement_Speed", drone_speed);
		new_drone.Set("max_health", drone_health);
		new_drone.Rotation = Mathf.Pi / 2;
		new_drone.GlobalPosition = GlobalPosition;
		
		// Adds the new drone to the scene
		GetTree().Root.CallDeferred("add_child", new_drone);
	}
	
	private void OnBodyEntered(Node2D body)
	{
		if (body is Player player)
		{
			player.movement_speed = player_speed;
			player.max_health = player_health;
		}
		else if (body is Drone cur_drone)
		{
			cur_drone.movement_speed = drone_speed;
			cur_drone.max_health = drone_health;
		}
	}
}
