using Godot;
using System;

public partial class Rocket : Area2D
{
	[Export] public PackedScene explosion {get; set;}
	
	public const float movement_speed = 150.0f;
	public Vector2 direction;
	
	public override void _Ready()
	{
		this.BodyEntered += on_body_entered;
	}
	
	private void on_body_entered(Node2D body)
	{
		explode();
		QueueFree();
	}
	
	private void on_explosion_timer_timeout()
	{
		explode();
		QueueFree();
	}
	
	private void explode()
	{
		// Creates explosion at position
		Explosion new_explosion = explosion.Instantiate<Explosion>();
		new_explosion.GlobalPosition = GlobalPosition;
		
		// Adds the explosion to the scene
		GetTree().Root.CallDeferred("add_child", new_explosion);
	}

	// Handles constant rocket movement
	public override void _Process(double delta)
	{
		GlobalPosition += direction * movement_speed * (float)delta;
	}
}
