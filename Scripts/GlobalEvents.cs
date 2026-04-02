using Godot;
using System;

public partial class GlobalEvents : Node
{

	[Signal] 
	public delegate void DroneClickedEventHandler();

	[Signal]
	public delegate void PrintToTerminalEventHandler(string message);
	
	[Signal]
	public delegate void HideCodeWindowEventHandler();
	
	[Signal]
	public delegate void DroneOpenInventoryEventHandler();
	
	[Signal]
	public delegate void SpaceStationOpenInventoryEventHandler();
	
	[Signal]
	public delegate void OpenUpgradesEventHandler();
	
	[Signal]
	public delegate void CloseUpgradesEventHandler();
	
	[Signal]
	public delegate void SpawnDroneEventHandler(Vector2 position);
	
	public static GlobalEvents Instance { get; private set; }
	
	public int objects_blocking_player_input = 0;
	
	public Drone selected_drone;
	
	public Vector2 drone_spawn_location;
	
	public Player player;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		Instance = this;
	}

}
