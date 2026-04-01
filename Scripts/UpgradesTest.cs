using Godot;
using System;

public partial class UpgradesTest : Control
{
	private static readonly PackedScene _upgrade_panel_scene =
		GD.Load<PackedScene>("res://Scenes/upgrade_panel.tscn");
	
	public override void _Ready() {
		ResourceCost cost1 = new ResourceCost { resource_name = "Iron", amount = 1000 };
		ResourceCost cost2 = new ResourceCost { resource_name = "Methane", amount = 200 };
		
		UpgradeData upgrade = new UpgradeData {
			upgrade_name = "Speed",
			current_level = 1,
			max_level = 5,
			levels = new Godot.Collections.Array<UpgradeLevelData> {
				new UpgradeLevelData {
					costs = { cost1, cost2 }
				}
			}
		};
		
		Godot.Collections.Array<UpgradeData> upgrades =
			new Godot.Collections.Array<UpgradeData> { upgrade };
		
		UpgradePanel panel = _upgrade_panel_scene.Instantiate<UpgradePanel>();
		AddChild(panel);
		panel.setup("Player Upgrades", upgrades);
	}
}
