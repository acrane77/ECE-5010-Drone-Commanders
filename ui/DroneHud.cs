using Godot;
using System;

public partial class DroneHud : Control
{
	// Private members
	private Window _drone_code_window;
	
	// Scripts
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
		_drone_options_script.Show();
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_drone_code_window = GetNode<Window>("DroneCodeWindow");
				
		// Get DroneOptionsContaine script and route signals
		_drone_options_script = GetNode<DroneOptionsContainer>("DroneOptionsContainer");
		_drone_options_script.OpenScriptButtonPressed += _OnOpenScriptButtonPressed;
		_drone_options_script.CloseMenuButtonPressed += _OnCloseMenuButtonPressed;
		_drone_code_window.CloseRequested += _OnWindowXPressed;
		
		// Route DroneClicked Signal from Drone object
		GlobalEvents.Instance.DroneClicked += _OnDroneClicked;
		
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
	
	
}
