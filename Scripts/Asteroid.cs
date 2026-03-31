using Godot;
using System;

public partial class Asteroid : Area2D
{
	public SpawnArea spawner;
	public bool enabled;
	public Sprite2D Asteroid_Sprite;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		AddToGroup("asteroids");
		
		enabled = false;
		Asteroid_Sprite = GetNode<Sprite2D>("Asteroid_Sprite");
		
		this.BodyEntered += OnBodyEntered;
		this.BodyExited += OnBodyExited;
		this.AreaEntered += OnAreaEntered;
	}
	
	private void OnTimerTimeout()
	{
		enabled = true;
		this.SetVisible(true);
	}
	
	private void OnBodyEntered(Node2D body)
	{
		if (enabled)
		{
			if (body is Player player) player.asteroid = this;
			else if (body is Drone drone) drone.asteroid = this;
		}
	}
	
	private void OnBodyExited(Node2D body)
	{
		if (enabled)
		{
			if (body is Player player) 
			{
				if (player.asteroid == this) player.asteroid = null;
			} 
			else if (body is Drone drone) 
			{
				if (drone.asteroid == this) drone.asteroid = null;
			}
		}
	}
	
	private void OnAreaEntered(Area2D area)
	{
		if (area is Asteroid asteroid) 
		{
			if (!asteroid.enabled && !asteroid.IsQueuedForDeletion()) 
			{
				if (asteroid.spawner != null) asteroid.spawner.Destroyed();
				asteroid.QueueFree();
			}
		}
	}
}
