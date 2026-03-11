using Godot;
using System;

public partial class Drone : CharacterBody2D
{
	public int mineable;
	public int max_health = 5;
	public int health = 5;
	public bool move = false;
	private Timer Heal_Timer;
	public Minimap minimap;
	
	public override void _Ready()
	{
		AddToGroup("drones");
		Heal_Timer = GetNode<Timer>("Heal_Timer");
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, true) as Minimap;
	}
	
	public void damage(int dmg)
	{
		health -= dmg;
		if (health <= 0) 
		{
			if (minimap != null) minimap.Delete_Body(this);
			QueueFree();
		};
		Heal_Timer.Start();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		// Handles health regeneration
		if (Heal_Timer.IsStopped() && health < max_health)
		{
			health += 1;
			Heal_Timer.Start();
		}
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		if (velocity.Length() > 200.0f)
		{
			velocity = velocity.Normalized() * 200.0f;
		}
		if (!move)
		{
			velocity = Vector2.Zero;
		}
		
		Velocity = velocity;
		MoveAndSlide();
	}
}
