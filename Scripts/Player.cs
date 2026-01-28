using Godot;
using System;

public partial class Player : CharacterBody2D
{
	[Export] public PackedScene bullet {get; set;}
	
	public int max_health = 5;
	public int health = 5;
	public Vector2 direction;
	public Vector2 spawnpoint;
	private Timer Attack_Timer;
	private Timer Heal_Timer;
	
	public override void _Ready()
	{
		AddToGroup("player");
		Rotation = Mathf.Pi / -2;
		spawnpoint = GlobalPosition;
		Attack_Timer = GetNode<Timer>("Attack_Timer");
		Heal_Timer = GetNode<Timer>("Heal_Timer");
	}
	
	public void respawn()
	{
		GlobalPosition = spawnpoint;
		Rotation = Mathf.Pi / -2;
		health = 5;
		Velocity = Vector2.Zero;
	}
	
	public void damage()
	{
		health -= 1;
		if (health < 1)
		{
			respawn();
		}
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
		
		// Handles rotation of player
		float rotate_inputs = Input.GetAxis("rotate_left", "rotate_right");
		Rotation += rotate_inputs * Mathf.Pi * Delta;
		
		// Creates normalized direction vector
		direction = Vector2.FromAngle(Rotation);
		
		// Handles deceleration and movement based on direction map
		float move_inputs = Input.GetAxis("move_backwards", "move_forwards");
		if (move_inputs != 0)
		{
			velocity = velocity.MoveToward(direction * 200.0f * move_inputs, Delta * 100);
		}
		else
		{
			velocity = velocity.MoveToward(Vector2.Zero, Delta * 100);
		}
		
		// Handles the creation and initial position/rotation of bullets
		if (Input.IsActionPressed("player_attack") && Attack_Timer.IsStopped())
		{
			// Creates a new instance of the bullet on timer
			Bullet new_bullet = bullet.Instantiate<Bullet>();
			
			// Sets position and orientation of the bullet
			new_bullet.origin = this;
			new_bullet.direction = direction;
			new_bullet.Rotation = direction.Angle() + Mathf.Pi / 2;
			new_bullet.GlobalPosition = GlobalPosition + direction * 30;
			
			// Adds the new bullet to the scene
			GetTree().Root.CallDeferred("add_child", new_bullet);
			
			Attack_Timer.Start();
		}
		
		Velocity = velocity;
		MoveAndSlide();
	}
}
