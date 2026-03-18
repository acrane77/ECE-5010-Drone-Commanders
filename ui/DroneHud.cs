using Godot;
using System;

public partial class DroneHud : Control
{
	// Private members
	private DroneCodeWindow _drone_code_window;
	private DroneOptionsContainer _drone_options_script;
	
	
	private void _OnOpenScriptButtonPressed() {
		_drone_code_window.Show();
	}
	
	private void _OnWindowXPressed() {
		_drone_code_window.Hide();
	}
	
	private void _OnCloseMenuButtonPressed() {
		_drone_options_script.Hide();
		_drone_code_window.Hide();
	}
	
	private void _OnDroneClicked() {
		_drone_code_window.Hide();
		_drone_options_script.Show();
	}
	
	private void _OnRunScriptRequested(string code)
	{
		GetTree().CallGroup("drones", "ReceiveScriptBroadcast", code);
	}

	private void _OnStopScriptRequested()
	{
		GetTree().CallGroup("drones", "ReceiveStopBroadcast");
	}
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_drone_code_window = GetNode<DroneCodeWindow>("DroneCodeWindow");
				
		// Get DroneOptionsContaine script and route signals
		_drone_options_script = GetNode<DroneOptionsContainer>("DroneOptionsContainer");
		_drone_options_script.OpenScriptButtonPressed += _OnOpenScriptButtonPressed;
		_drone_options_script.CloseMenuButtonPressed += _OnCloseMenuButtonPressed;
		_drone_code_window.CloseRequested += _OnWindowXPressed;
		
		_drone_code_window.RunScriptRequested += _OnRunScriptRequested;
		_drone_code_window.StopScriptRequested += _OnStopScriptRequested;
		
		// Route DroneClicked Signal from Drone object
		GlobalEvents.Instance.DroneClicked += _OnDroneClicked;
		
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
	
	
}
