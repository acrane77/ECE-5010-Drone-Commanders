using Godot;
using System;

public partial class UpgradePanel : VBoxContainer
{
	private Label _title_label;
	private VBoxContainer _upgrades_list;
	
	private static readonly PackedScene _upgrade_bar_scene =
		GD.Load<PackedScene>("res://Scenes/upgrade_bar.tscn");
		
	[Signal]
	public delegate void UpgradeRequestedEventHandler(UpgradeData upgrade_data);
	
	private void _onUpgradeRequested(UpgradeData upgrade_data) {
		EmitSignal(SignalName.UpgradeRequested, upgrade_data);
	}
	
	public override void _Ready() {
		_title_label = GD.GetNode<Label>("TitleLabel");
		_upgrades_list = GD.GetNode<VBoxContainer>("%UpgradesList");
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
