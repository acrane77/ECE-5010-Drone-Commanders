using Godot;
using System;

[GlobalClass]
public partial class DroneSpawner : Node2D
{
	[Export] 
	public PackedScene drone_scene;
	
	[Export]
	public Inventory inventory_template;

	private Marker2D _spawn_point;

	public override void _Ready() {
		_spawn_point = GetNode<Marker2D>("SpawnPoint");
	}

	public void makeNewDrone() {
		var new_drone = drone_scene.Instantiate<Drone>();
		
		new_drone.inventory_template = inventory_template;
		new_drone.GlobalPosition = _spawn_point.GlobalPosition;
		
		GetTree().Root.AddChild(new_drone);
	}
}
