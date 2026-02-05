using Godot;
using System;

public partial class Bullet : Area2D
{
	public const float movement_speed = 210.0f;
	public Vector2 direction;
	public CharacterBody2D origin;
	public bool hit = false;
	
	public override void _Ready()
	{
		this.BodyEntered += on_body_entered;
	}
	
	// Collision detection deleting the bullet and collided body
	// Need to implement health for collided body
	private void on_body_entered(Node2D body)
	{
		if (body == origin || hit) return;
		hit = true;
		if (body is Enemy enemy) enemy.damage(1);
		else if (body is Player player) player.damage(1);
		else if (body is Drone drone) drone.damage(1);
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
