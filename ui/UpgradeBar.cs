using Godot;
using System;

public partial class UpgradeBar : PanelContainer
{
	
	private Label _name_label;
	private Label _level_label;
	private VBoxContainer _cost_list;
	
	[Signal]
	public delegate void UpgradeRequestedEventHandler(UpgradeData upgrade_data, UpgradeBar bar);
	
	private UpgradeData _upgrade_data;
	
	private void _onGUIInput(InputEvent @event) {
		if (@event is InputEventMouseButton mouseEvent
			&& mouseEvent.ButtonIndex == MouseButton.Left
			&& mouseEvent.Pressed) {
			EmitSignal(SignalName.UpgradeRequested, _upgrade_data, this);
		}
	}
	
	public override void _Ready() {
		_name_label = GetNode<Label>("%UpgradeName");
		_level_label = GetNode<Label>("%UpgradeLevel");
		_cost_list = GetNode<VBoxContainer>("%CostList");
		GuiInput += _onGUIInput;
	}
	
	public void setup(UpgradeData data) {
		_upgrade_data = data;
		_name_label.Text = data.upgrade_name;
		_level_label.Text = $"Lv. {data.current_level}";
		
		UpgradeLevelData next_level = data.levels[data.current_level - 1];
		foreach (ResourceCost cost in next_level.costs) {
			Label label = new Label();
			label.Text = $"- {cost.amount} {cost.resource_name}";
			label.AddThemeFontSizeOverride("font_size", 13);
			_cost_list.AddChild(label);
		}
	}
	
	public void refresh() {
		foreach (Node child in _cost_list.GetChildren()) {
			child.QueueFree();
		}

		if (_upgrade_data.current_level >= _upgrade_data.max_level) {
			_level_label.Text = "MAX";
			return;
		}

		_level_label.Text = $"Lv. {_upgrade_data.current_level}";

		UpgradeLevelData next_level = _upgrade_data.levels[_upgrade_data.current_level - 1];
		foreach (ResourceCost cost in next_level.costs) {
			Label label = new Label();
			label.Text = $"- {cost.amount} {cost.resource_name}";
			label.AddThemeFontSizeOverride("font_size", 13);
			_cost_list.AddChild(label);
		}
	}
}
