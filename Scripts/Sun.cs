using Godot;
using System;

public partial class Sun : Area2D
{
	private AnimatedSprite2D Sprite;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		Sprite = GetNode<AnimatedSprite2D>("AnimatedSprite2D");
		Sprite.Play("default");
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
		Sprite.Rotation += 0.001f;
	}
}
