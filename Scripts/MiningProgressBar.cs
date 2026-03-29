using Godot;
using System;

public partial class MiningProgressBar : Control
{
	private ProgressBar _progress_bar;
	private float val = 0.0f;
	
	public override void _Ready() {
		_progress_bar = GetNode<ProgressBar>("%ProgressBar");
		_progress_bar.Value = 0.0f;
	}

	public override void _Process(double delta) {
		// Don't allow rotation relative to parent.
   		Rotation = -GetParent<Node2D>().Rotation;
	}
	
	public void setValue(float value) {
		_progress_bar.Value = value;
	}
}
