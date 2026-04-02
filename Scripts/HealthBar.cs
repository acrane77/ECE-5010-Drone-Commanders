using Godot;
using System;

public partial class HealthBar : Control
{
	private ProgressBar _progress_bar;
	[Export]
	public int curr_health = 1;
	
	[Export]
	public int max_health = 1;
	
	public override void _Ready() {
		_progress_bar = GetNode<ProgressBar>("%ProgressBar");
		_progress_bar.Value = 0;
		_progress_bar.MaxValue = max_health;
	}

	public override void _Process(double delta) {
		// Don't allow rotation relative to parent.
   		Rotation = -GetParent<Node2D>().Rotation;
		_progress_bar.Value = curr_health;
	}
	
	public void setValue(int value) {
		curr_health = value;
		_progress_bar.MaxValue = max_health;
		_progress_bar.Value = curr_health;
	}
}
