using Godot;
using System;

public partial class CanvasLayer1 : CanvasLayer
{
	private Control _pause_menu;
	private MainHud _main_hud_script;
	private PauseMenuOverlay _pause_menu_overlay_script;
	
	private void _SetPauseMenuVisibility(bool is_visible) {
		_pause_menu.Visible = is_visible;
	}
	
	private bool _GetPauseMenuVisibility() {
		return _pause_menu.Visible;
	}
	
	private void _OnPauseButtonPressed() {
		_SetPauseMenuVisibility(true);
	}
	
	private void _OnContinueButtonPressed() {
		_SetPauseMenuVisibility(false);
	}
	
	private void _OnOpenScriptButtonPressed() {
		_Set
	}

	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_pause_menu = GetNode<Control>("PauseMenuOverlay");
		
		// Get MainHUD script and route signals
		_main_hud_script = GetNode<MainHud>("MainHUD");
		_main_hud_script.PauseButtonPressed += _OnPauseButtonPressed;
		
		// Get PauseMenuOverlay script and route signals
		_pause_menu_overlay_script = GetNode<PauseMenuOverlay>("PauseMenuOverlay");
		_pause_menu_overlay_script.ContinueButtonPressed += _OnContinueButtonPressed;
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
	
	
}
