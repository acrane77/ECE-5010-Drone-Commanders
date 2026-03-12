using Godot;
using System;

public partial class Sun : Area2D
{
	private AnimatedSprite2D Sprite;
	
	public override void _Ready()
	{
		Sprite = GetNode<AnimatedSprite2D>("AnimatedSprite2D");
		Sprite.Play("default");
		this.BodyEntered += on_entity_entered;
	}
	
	private void on_entity_entered(Node2D entity)
	{
		if (entity.HasMethod("respawn")) entity.Call("respawn");
		else if (entity.HasMethod("damage")) entity.Call("damage", 100);
		else 
		{
			if (entity.GetParent() != GetTree().Root) 
			{
				entity.QueueFree();
			}
		}
	}
	
	public override void _Process(double delta)
	{
		Sprite.Rotation += 0.001f;
	}
}
