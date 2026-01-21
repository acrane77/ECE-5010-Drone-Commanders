using Godot;
using System;

public partial class PauseMenuOverlay : Control
{
	private Button _continue_button;
	
	[Signal]
	public delegate void ContinueButtonPressedEventHandler();
	
	public void WhenContinueButtonPressed(){
		EmitSignal(SignalName.ContinueButtonPressed);
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_continue_button = GetNode<Button>("VBoxContainer/Continue");
		
		// This function is called when the continue button is pressed.
		_continue_button.Pressed += WhenContinueButtonPressed;
		
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
