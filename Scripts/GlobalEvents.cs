using Godot;
using System;

public partial class GlobalEvents : Node
{

	[Signal] 
	public delegate void DroneClickedEventHandler();

	[Signal]
	public delegate void PrintToTerminalEventHandler(string message);
	
	public static GlobalEvents Instance { get; private set; }
	
	public int objects_blocking_player_input = 0;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		Instance = this;
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
