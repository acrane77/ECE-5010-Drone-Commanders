using Godot;
using System;

public partial class Sun : Area2D
{
	private Sprite2D Sprite;
	
	public override void _Ready()
	{
		Sprite = GetNode<Sprite2D>("Sun_Sprite");
		AddToGroup("sun");
		this.BodyEntered += OnBodyEntered;
		this.AreaEntered += OnAreaEntered;
	}
	
	private void OnBodyEntered(Node2D body)
	{
		if (body.HasMethod("damage")) body.Call("damage", 100);
		else if (body.GetParent() != GetTree().Root) body.QueueFree();
	}
	
	private void OnAreaEntered(Area2D area)
	{
		if (area.IsInGroup("bullets") || area.IsInGroup("rockets")) area.QueueFree();
	}
	
	public override void _Process(double delta)
	{
		Sprite.Rotation += 1.0f;
	}
}
