using Godot;
using System;

public partial class CanvasLayer1 : CanvasLayer
{
	// Private members
	private Control _pause_menu;
	private Window _drone_code_window;
	
	// Scripts
	private MainHud _main_hud_script;
	private PauseMenuOverlay _pause_menu_overlay_script;
	private DroneOptionsContainer _drone_options_script;
	
	private void _SetPauseMenuVisibility(bool is_visible) {
		_pause_menu.SetVisible(is_visible);
	}
	
	private bool _GetPauseMenuVisibility() {
		return _pause_menu.IsVisible();
	}
	
	private void _SetDroneOptionsVisibility(bool is_visible) {
		_drone_code_window.SetVisible(is_visible);
	}
	
	private bool _GetDroneOptionsVisibility() {
		return _drone_code_window.IsVisible();
	}
	
	private void _OnPauseButtonPressed() {
		_SetPauseMenuVisibility(true);
	}
	
	private void _OnContinueButtonPressed() {
		_SetPauseMenuVisibility(false);
	}
	
	private void _OnOpenScriptButtonPressed() {
		_SetDroneOptionsVisibility(true);
	}

	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_pause_menu = GetNode<Control>("PauseMenuOverlay");
		_drone_code_window = GetNode<Window>("DroneCodeWindow");
		
		// Get MainHUD script and route signals
		_main_hud_script = GetNode<MainHud>("MainHUD");
		_main_hud_script.PauseButtonPressed += _OnPauseButtonPressed;
		
		// Get PauseMenuOverlay script and route signals
		_pause_menu_overlay_script = GetNode<PauseMenuOverlay>("PauseMenuOverlay");
		_pause_menu_overlay_script.ContinueButtonPressed += _OnContinueButtonPressed;
		
		// Get DroneOptionsContaine script and route signals
		_drone_options_script = GetNode<DroneOptionsContainer>("DroneOptionsContainer");
		_drone_options_script.OpenScriptButtonPressed += _OnOpenScriptButtonPressed;
		
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
	}
	
	
}
