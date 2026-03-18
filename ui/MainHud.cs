using Godot;
using System;

public partial class MainHud : Control
{
	private Button _pause_menu_button;
	
	[Signal]
	public delegate void PauseButtonPressedEventHandler();
	
	public void WhenPauseButtonPressed(){
		EmitSignal(SignalName.PauseButtonPressed);
	}
	
	public override void _UnhandledInput(InputEvent @event)
	{
		if (@event is InputEventMouseButton mb) {
			if (mb.ButtonIndex == MouseButton.Left && mb.Pressed) {
				var current_focus = GetViewport().GuiGetFocusOwner();
				
				if (current_focus != null) {
					GetViewport().GuiReleaseFocus();
				}
			}
		}
	}
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_pause_menu_button = GetNode<Button>("PauseMenuButton");
		
		// This function is called when the pause button is pressed.
		_pause_menu_button.Pressed += WhenPauseButtonPressed;
		
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
