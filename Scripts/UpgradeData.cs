using Godot;
using System;

public partial class UpgradeData : Resource
{
	public string upgrade_name;
	public int current_level;
	public int max_level;
	public Godot.Collections.Array<UpgradeLevelData> levels;
	public Godot.Collections.Array<float> values;
}
