using Godot;
using System;

public partial class DroneOptionsContainer : PanelContainer
{
	private Button _open_script_button;
	private Button _open_inventory_button;
	
	[Signal]
	public delegate void OpenScriptButtonPressedEventHandler();
	
	private void _WhenScriptButtonPressed() {
		EmitSignal(SignalName.OpenScriptButtonPressed);
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_open_script_button = GetNode<Button>("DroneOptionsElements/OpenScriptButton");
		_open_inventory_button = GetNode<Button>("DroneOptionsElements/OpenInventoryButton");
		
		_open_script_button.Pressed += _WhenScriptButtonPressed;
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
