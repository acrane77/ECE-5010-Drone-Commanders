using Godot;
using System;

public partial class Bullet : Area2D
{
	public const float movement_speed = 210.0f;
	public Vector2 direction;
	
	public override void _Ready()
	{
		this.BodyEntered += on_body_entered;
	}
	
		private void on_body_entered(Node2D body)
	{
		body.QueueFree();
		QueueFree();
	}
	
	// Deletes the bullets after 2 secs
	private void on_timer_timeout()
	{
		QueueFree();
	}

	// Handles constant bullet movement
	public override void _Process(double delta)
	{
		GlobalPosition += direction * movement_speed * (float)delta;
	}
}
