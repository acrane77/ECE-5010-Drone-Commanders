using Godot;
using System;

public partial class DroneOptionsContainer : PanelContainer
{
	private Button _open_script_button;
	private Button _open_inventory_button;
	private Button _close_menu_button;
	
	[Signal]
	public delegate void OpenScriptButtonPressedEventHandler();
	
	[Signal]
	public delegate void CloseMenuButtonPressedEventHandler();
	
	private void _WhenCloseMenuButtonPressed() {
		EmitSignal(SignalName.CloseMenuButtonPressed);
	}
	
	private void _WhenScriptButtonPressed() {
		EmitSignal(SignalName.OpenScriptButtonPressed);
	}
	
	private void _WhenOpenInventoryButtonPressed() {
		GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.DroneOpenInventory);
	}

	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_open_script_button = GetNode<Button>("DroneOptionsElements/OpenScriptButton");
		_open_inventory_button = GetNode<Button>("DroneOptionsElements/OpenInventoryButton");
		_close_menu_button = GetNode<Button>("DroneOptionsElements/Label/CloseButton");
		
		_open_script_button.Pressed += _WhenScriptButtonPressed;
		_open_inventory_button.Pressed += _WhenOpenInventoryButtonPressed;
		_close_menu_button.Pressed += _WhenCloseMenuButtonPressed;
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
