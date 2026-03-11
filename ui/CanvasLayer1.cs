using Godot;
using System;

public partial class CanvasLayer1 : CanvasLayer
{
	// Private members
	private Control _pause_menu;
	
	// Scripts
	private MainHud _main_hud_script;
	private PauseMenuOverlay _pause_menu_overlay_script;
	
	private void _SetPauseMenuVisibility(bool is_visible) {
		_pause_menu.SetVisible(is_visible);
	}
	
	private bool _GetPauseMenuVisibility() {
		return _pause_menu.IsVisible();
	}
	
	private void _OnPauseButtonPressed() {
		_SetPauseMenuVisibility(true);
	}
	
	private void _OnContinueButtonPressed() {
		_SetPauseMenuVisibility(false);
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

	public override void _UnhandledInput(InputEvent @event) {
		if (@event is InputEventKey event_key) {
			if (!event_key.Pressed && event_key.Keycode == Key.Escape) return;
			
			switch (event_key.Keycode) {
				case Key.Escape:
					// Opposite of current visibility.
					_SetPauseMenuVisibility(!_GetPauseMenuVisibility());
					break;
				
			}
		}
	}
	
}
