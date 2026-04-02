using Godot;
using System;

public partial class CanvasLayer1 : CanvasLayer
{
	// Private members
	private Control _pause_menu;
	private Control _player_inventory_ui;
	private Control _drone_inventory_ui;
	private Control _space_station_inventory_ui;
	private Vector2 _inventory_centered_position;
	private const int _space_station_and_player_inv_spacing = 400;
	private ColorRect _color_rect;
	private Control _upgrades_ui;
	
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
	
	private void _SetInventoryUIVisibility(Control inv, bool is_visible) {
		if (!is_visible) {
			GlobalHand.Instance.dropHeldItem();
		} else {
			GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.HideCodeWindow);
		}
		inv.SetVisible(is_visible);
	}
	
	private bool _GetInventoryUIVisibility(Control inv) {
		return inv.IsVisible();
	}
	
	private void _openDroneInventory() {
		_SetInventoryUIVisibility(_drone_inventory_ui, true);
		_SetInventoryUIVisibility(_player_inventory_ui, true);
		GlobalHand.Instance.second_active_inventory = 
			(Inventory)(((InventoryUI)_drone_inventory_ui).getInventory());
	}
	
	private void _openSpaceStationInventory() {
		_SetInventoryUIVisibility(_space_station_inventory_ui, true);
		_SetInventoryUIVisibility(_player_inventory_ui, true);
		GlobalHand.Instance.second_active_inventory =
			(Inventory)(((InventoryUI)_space_station_inventory_ui).getInventory());
		_space_station_inventory_ui.Position += 
			new Vector2(_space_station_and_player_inv_spacing, 0);
		_player_inventory_ui.Position -=
			new Vector2(_space_station_and_player_inv_spacing, 0);
			
		// The player_inventory color rect is no longer centered after shifting,
		// so we use our own centered one in this case.
		_color_rect.Visible = true;
		((PlayerInventoryUI)_player_inventory_ui).color_rect.Visible = false;
	}
	
	private void _closeSpaceStationInventory() {
		_space_station_inventory_ui.Position = _inventory_centered_position;
		_player_inventory_ui.Position = _inventory_centered_position;
		_SetInventoryUIVisibility(_space_station_inventory_ui, false);
		_SetInventoryUIVisibility(_player_inventory_ui, false);
		
		_color_rect.Visible = false;
		((PlayerInventoryUI)_player_inventory_ui).color_rect.Visible = true;
	}
	
	private void _OnPauseButtonPressed() {
		_SetPauseMenuVisibility(true);
	}
	
	private void _OnContinueButtonPressed() {
		_SetPauseMenuVisibility(false);
	}
	
	private void _openUpgradesMenu() {
		_upgrades_ui.Visible = true;
	}
	
	private void _closeUpgradesMenu() {
		_upgrades_ui.Visible = false;
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		_pause_menu = GetNode<Control>("PauseMenuOverlay");
		_player_inventory_ui = GetNode<Control>("PlayerInventoryUI");
		_inventory_centered_position = _player_inventory_ui.Position;
		_drone_inventory_ui = GetNode<Control>("DroneInventoryUI");
		_space_station_inventory_ui = GetNode<Control>("SpaceStationInventoryUI");
		_color_rect = GetNode<ColorRect>("ColorRect");
		_upgrades_ui = GetNode<Control>("UpgradesUI");
		
		// Get MainHUD script and route signals
		_main_hud_script = GetNode<MainHud>("MainHUD");
		_main_hud_script.PauseButtonPressed += _OnPauseButtonPressed;
		
		// Get PauseMenuOverlay script and route signals
		_pause_menu_overlay_script = GetNode<PauseMenuOverlay>("PauseMenuOverlay");
		_pause_menu_overlay_script.ContinueButtonPressed += _OnContinueButtonPressed;
		
		GlobalEvents.Instance.DroneOpenInventory += _openDroneInventory;
		GlobalEvents.Instance.SpaceStationOpenInventory += _openSpaceStationInventory;
		GlobalEvents.Instance.OpenUpgrades += _openUpgradesMenu;
		GlobalEvents.Instance.CloseUpgrades += _closeUpgradesMenu;
		
		((UpgradesUi)_upgrades_ui).setInventory(
			(Inventory)((InventoryUI)_space_station_inventory_ui).getInventory()
		);
	}

	public override void _UnhandledInput(InputEvent @event) {
		if (@event.IsEcho()) {
			// Key is counted twice, return.
			return;
		}
		
		if (@event.IsActionPressed("ui_open_pause_menu")) {
			_SetPauseMenuVisibility(!_GetPauseMenuVisibility());
		} else if (@event.IsActionPressed("ui_open_inventory")) {
			_SetInventoryUIVisibility(_player_inventory_ui,
			 !_GetInventoryUIVisibility(_player_inventory_ui));
			
			_SetInventoryUIVisibility(_drone_inventory_ui, false);
			if (_GetInventoryUIVisibility(_space_station_inventory_ui)) {
				_closeSpaceStationInventory();
			}
		}
		
	}
	
}
