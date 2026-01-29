using Godot;
using System;

public partial class Enemy : CharacterBody2D
{
	[Export] public PackedScene bullet {get; set;}
	
	public Node2D player_body = null;
	public const float movement_speed = 125.0f;
	public const float turning_speed = Mathf.Pi * 2;
	public int health = 5;
	public Vector2 direction;
	public bool move = false;
	private Timer Attack_Timer;
	
	public override void _Ready()
	{
		AddToGroup("enemies");
		Rotation = Mathf.Pi / -2;
		Attack_Timer = GetNode<Timer>("Attack_Timer");
		Area2D enemy_detection = GetNode<Area2D>("Enemy_Detection");
		Area2D enemy_inner = GetNode<Area2D>("Enemy_Inner");
		enemy_detection.BodyEntered += on_body_entered;
		enemy_detection.BodyExited += on_body_exited;
		enemy_inner.BodyEntered += on_inner_body_entered;
		enemy_inner.BodyExited += on_inner_body_exited;
	}
	
	private void on_body_entered(Node2D body)
	{
		if (body.Name == "Player_Body")
		{
			player_body = body;
			move = true;
		}
	}
	
	private void on_body_exited(Node2D body)
	{
		if (body.Name == "Player_Body")
		{
			player_body = null;
			move = false;
		}
	}
	
	private void on_inner_body_entered(Node2D body)
	{
		if (body.Name == "Player_Body" && player_body != null)
		{
			move = false;
		}
	}
	
	private void on_inner_body_exited(Node2D body)
	{
		if (body.Name == "Player_Body" && player_body != null)
		{
			move = true;
		}
	}
	
	public void damage()
	{
		health -= 1;
		if (health < 1)
		{
			QueueFree();
		}
	}
	
	public override void _PhysicsProcess(double delta)
	{
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		// Handles deceleration based on player detection
		if (player_body != null)
		{
			// Creates normalized direction vector
			direction = player_body.GlobalPosition - GlobalPosition;
			direction = direction.Normalized();
			
			// Handles enemy rotation
			Rotation = Mathf.RotateToward(Rotation, direction.Angle(), turning_speed * Delta);
			
			// Updates enemy velocity if facing the player
			if (Mathf.Abs(Rotation - direction.Angle()) < 0.05f && move)
			{
				velocity = velocity.MoveToward(direction * movement_speed, Delta * 100);
			}
			
			// Handles Enemy Attacks when in range
			if (Attack_Timer.IsStopped())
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
		}
		
		if (!move)
		{
			velocity = velocity.MoveToward(Vector2.Zero, Delta * 100);
		}
		
		if (velocity.Length() > 200.0f)
		{
			velocity = velocity.Normalized() * 200.0f;
		}
		
		Velocity = velocity;
		MoveAndSlide();
	}
}
