using Godot;
using System;

public partial class TooltipSystem : CanvasLayer
{
	private Label _label;
	private Control _container;
	
	public static TooltipSystem Instance { get; private set; }

	public override void _Ready()
	{
		Instance = this;

		// Path to the objects inside your tooltip scene
		_container = GetNode<PanelContainer>("TooltipContainer"); 
		_label = GetNode<Label>("TooltipContainer/Label");
		_container.Visible = false;
	}
	
	public override void _Process(double delta)
	{
		if (_container.Visible) {
			_container.Position = GetViewport().GetMousePosition() + new Vector2(15, 15);
		}
	}

	public void ShowTooltip(string text, Vector2 pos)
	{
		_label.Text = text;
		_container.Visible = true;
		_container.Position = pos + new Vector2(15, 15);
		_container.Size = Vector2.Zero;
	}

	public void HideTooltip() {
		_container.Visible = false;
	}
}
