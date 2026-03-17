using Godot;
using System;

public partial class CanvasLayer1 : CanvasLayer
{
	// Private members
	private Control _pause_menu;
	private Control _player_inventory_ui;
	
	// Scripts
	private MainHud _main_hud_script;
	private PauseMenuOverlay _pause_menu_overlay_script;
	
	private void _SetPauseMenuVisibility(bool is_visible) {
		GlobalHand.Instance.dropHeldItem();
		if (is_visible) {
			GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.HideCodeWindow);
		}
		_pause_menu.SetVisible(is_visible);
	}
	
	private bool _GetPauseMenuVisibility() {
		return _pause_menu.IsVisible();
	}
	
	private void _SetInventoryUIVisibility(bool is_visible) {
		if (!is_visible) {
			GlobalHand.Instance.dropHeldItem();
		} else {
			GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.HideCodeWindow);
		}
		_player_inventory_ui.SetVisible(is_visible);
		
	}
	
	private bool _GetInventoryUIVisibility() {
		return _player_inventory_ui.IsVisible();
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
		_player_inventory_ui = GetNode<Control>("PlayerInventoryUI");
		
		// Get MainHUD script and route signals
		_main_hud_script = GetNode<MainHud>("MainHUD");
		_main_hud_script.PauseButtonPressed += _OnPauseButtonPressed;
		
		// Get PauseMenuOverlay script and route signals
		_pause_menu_overlay_script = GetNode<PauseMenuOverlay>("PauseMenuOverlay");
		_pause_menu_overlay_script.ContinueButtonPressed += _OnContinueButtonPressed;
		
	}

	public override void _UnhandledInput(InputEvent @event) {
		if (@event.IsEcho()) {
			// Key is counted twice, return.
			return;
		}
		
		if (@event.IsActionPressed("ui_open_pause_menu")) {
			_SetPauseMenuVisibility(!_GetPauseMenuVisibility());
		} else if (@event.IsActionPressed("ui_open_inventory")) {
			_SetInventoryUIVisibility(!_GetInventoryUIVisibility());
		}
		
	}
	
}
