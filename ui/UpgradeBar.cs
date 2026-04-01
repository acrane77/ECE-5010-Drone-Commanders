using Godot;
using System;

public partial class UpgradeBar : PanelContainer
{
	
	private Label _name_label;
	private Label _level_label;
	private VBoxContainer _cost_list;
	
	[Signal]
	public delegate void UpgradeRequestedEventHandler();
	
	private UpgradeData _upgrade_data;
	
	private void onUpgradeButtonPressed() {
		EmitSignal(SignalName.UpgradeRequested, _upgrade_data);
	}
	
	public override void _Ready() {
		_name_label = GetNode<Label>("%UpgradeName");
		_level_label = GetNode<Label>("%UpgradeLevel");
		_cost_list = GetNode<VBoxContainer>("%CostList");
	}
	
	public void setup(UpgradeData data) {
		_upgrade_data = data;
		_name_label.Text = data.upgrade_name;
		_level_label.Text = $"Lv. {data.current_level}";
		
		foreach (ResourceCost cost in data.costs) {
			Label label = new Label();
			label.Text = $"- {cost.amount} {cost.resource_name}";
			_cost_list.AddChild(label);
		}
	}
}
