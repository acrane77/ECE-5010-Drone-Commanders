using Godot;
using System;

public partial class Explosion : Area2D
{
	private CollisionShape2D Explosion_Collision;
	
	public override void _Ready()
	{
		this.BodyEntered += on_body_entered;
	}
	
	private void on_body_entered(Node2D body)
	{
		if (body is Enemy enemy) enemy.damage();
		else if (body is Player player) player.damage();
		else if (body is Drone drone) drone.damage();
	}
	
	// Deletes the bullets after 2 secs
	private void on_timer_timeout()
	{
		QueueFree();
	}

	public override void _Process(double delta)
	{
		// Texture manipulation
	}
}
