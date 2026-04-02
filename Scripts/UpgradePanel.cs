using Godot;
using System;

public partial class UpgradePanel : PanelContainer
{
	private Label _title_label;
	private VBoxContainer _upgrades_list;
	
	private static readonly PackedScene _upgrade_bar_scene =
		GD.Load<PackedScene>("res://Scenes/upgrade_bar.tscn");
		
	[Signal]
	public delegate void UpgradeRequestedEventHandler(UpgradeData upgrade_data, UpgradeBar bar);
	
	private void _onUpgradeRequested(UpgradeData upgrade_data, UpgradeBar bar) {
		EmitSignal(SignalName.UpgradeRequested, upgrade_data, bar);
	}
	
	public override void _Ready() {
		_title_label = GetNode<Label>("%TitleLabel");
		_upgrades_list = GetNode<VBoxContainer>("%UpgradesList");
	}
	
	public void setup(string title, Godot.Collections.Array<UpgradeData> upgrades) {
		_title_label.Text = title;
		
		foreach (UpgradeData data in upgrades) {
			UpgradeBar bar = _upgrade_bar_scene.Instantiate<UpgradeBar>();
			_upgrades_list.AddChild(bar);
			bar.setup(data);
			bar.UpgradeRequested += _onUpgradeRequested;
		}
	} 
}
