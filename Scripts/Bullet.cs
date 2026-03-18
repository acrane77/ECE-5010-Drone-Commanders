using Godot;
using System;

public partial class Bullet : Area2D
{
	public Vector2 direction;
	public CharacterBody2D origin;
	public bool hit = false;
	
	public override void _Ready()
	{
		AddToGroup("bullets");
		this.BodyEntered += OnBodyEntered;
	}
	
	// Collision detection deleting the bullet and collided body
	// Need to implement health for collided body
	private void OnBodyEntered(Node2D body)
	{
		if (body == origin || hit) return;
		hit = true;
		if (body is Enemy enemy) enemy.damage(1);
		else if (body is Player player) player.damage(1);
		else if (body is Drone drone) drone.damage(1);
		QueueFree();
	}
	
	// Deletes the bullets after 2 secs
	private void OnTimerTimeout()
	{
		QueueFree();
	}

	// Handles constant bullet movement
	public override void _Process(double delta)
	{
		GlobalPosition += direction * 250.0f * (float)delta;
	}
}
