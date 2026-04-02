using Godot;
using System;

public partial class SpaceStationUi : Control
{
	private Button close_button;
	private Button upgrades_button;
	private Button open_storage_button;
	
	[Signal]
	public delegate void CloseButtonPressedEventHandler();
	
	private void _whenCloseButtonPressed() {
		EmitSignal(SignalName.CloseButtonPressed);
	}
	
	private void _whenOpenStorageButtonPressed() {
		GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.SpaceStationOpenInventory);
	}
	
	private void _whenUpgradesButtonPressed() {
		GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.OpenUpgrades);
	}
	
	public override void _Ready() {
		// Instantiate buttons
		close_button = GetNode<Button>("%CloseButton");
		upgrades_button = GetNode<Button>("%Upgrades");
		open_storage_button = GetNode<Button>("%OpenStorage");
		
		close_button.Pressed += _whenCloseButtonPressed;
		upgrades_button.Pressed += _whenUpgradesButtonPressed;
		open_storage_button.Pressed += _whenOpenStorageButtonPressed;
	}
}
