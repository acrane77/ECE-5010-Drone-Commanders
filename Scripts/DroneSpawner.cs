using Godot;
using System.Collections.Generic;

[GlobalClass]
public partial class DroneSpawner : Node2D
{
	[Export] 
	public PackedScene drone_scene;
	
	[Export]
	public Inventory inventory_template;
	
	// Stack to keep track of available drone ids.
	// When a drone is created, pop an id off the stack. When a drone is destroyed
	// push it's id onto the stack to be re-used by the next spawned drone.
	private Stack<int> _available_ids = new Stack<int>();
	private const int MAX_DRONES = 30;
	
	public override void _Ready() {
		// Pack stack with drone ids
		for (int i = MAX_DRONES; i > 0; i--) {
			_available_ids.Push(i);
		}
	}
	
	public void makeNewDrone() {
		var new_drone = drone_scene.Instantiate<Drone>();
		
		new_drone.drone_id = _available_ids.Pop();
		new_drone.inventory_template = inventory_template;
		new_drone.GlobalPosition = GlobalEvents.Instance.drone_spawn_location;
		new_drone.movement_speed = 200;
		new_drone.turning_speed = Mathf.Pi;
		
		GetTree().Root.AddChild(new_drone);
	}
}
