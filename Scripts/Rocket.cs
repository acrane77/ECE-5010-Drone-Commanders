using Godot;
using System;

public partial class Rocket : Area2D
{
	[Export] public PackedScene explosion {get; set;}
	
	public Vector2 direction;
	public CharacterBody2D origin;
	public bool exploded = false;
	
	public override void _Ready()
	{
		AddToGroup("rockets");
		this.BodyEntered += onBodyEntered;
	}
	
	private void onBodyEntered(Node2D body)
	{
		if (body == origin || exploded) return;
		explode();
		QueueFree();
		exploded = true;
	}
	
	private void onExplosionTimerTimeout()
	{
		if (exploded) return;
		explode();
		QueueFree();
		exploded = true;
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
		GlobalPosition += direction * 150.0f * (float)delta;
	}
}
