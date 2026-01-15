using Godot;
using System;

public partial class CanvasLayer1 : CanvasLayer
{
	private Control _pause_menu;
	private Button _pause_menu_button;
	private Button _continue_button;

	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_pause_menu = GetNode<Control>("PauseMenuOverlay");
		_pause_menu_button = GetNode<Button>("MainHUD/PauseMenuButton");
		_continue_button = GetNode<Button>("PauseMenuOverlay/VBoxContainer/Continue");
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
		
		if (!_pause_menu.Visible && (_pause_menu_button.ButtonPressed
		 || Input.IsActionJustPressed("ui_open_pause_menu"))) {
			_pause_menu.Visible = true;
		} else if (_pause_menu.Visible && (_continue_button.ButtonPressed 
		|| Input.IsActionJustPressed("ui_open_pause_menu"))) {
			_pause_menu.Visible = false;
		} else {
			// Do nothing
		}
		
	
	
	}
}
