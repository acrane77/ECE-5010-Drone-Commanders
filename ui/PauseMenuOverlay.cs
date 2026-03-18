using Godot;
using System;

public partial class PauseMenuOverlay : Control
{
	private Button _continue_button;
	private Button _exit_button;
	
	private void _OnVisibilityChanged() {
		GlobalEvents.Instance.objects_blocking_player_input += 
			Visible ? 1 : -1;
	}
	
	[Signal]
	public delegate void ContinueButtonPressedEventHandler();
	
	public void WhenContinueButtonPressed(){
		EmitSignal(SignalName.ContinueButtonPressed);
	}
	public void WhenExitButtonPressed(){
		GetTree().Quit();
	}
	

	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_continue_button = GetNode<Button>("VBoxContainer/Continue");
		_exit_button = GetNode<Button>("VBoxContainer/Exit");
		
		// This function is called when the continue button is pressed.
		_continue_button.Pressed += WhenContinueButtonPressed;
		_exit_button.Pressed += WhenExitButtonPressed;
		VisibilityChanged += _OnVisibilityChanged;
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
}
