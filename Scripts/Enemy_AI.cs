using Godot;
using System;

public partial class Enemy_AI : CharacterBody2D
{
	[Export] public PackedScene Bullet {get; set;}
	
	public Node2D player_body = null;
	public const float movement_speed = 125.0f;
	public const float turning_speed = Mathf.Pi * 2;
	public float direction_angle = Mathf.Pi / -2;
	public Vector2 direction;
	public bool move = false;
	
	private Timer Attack_Timer;
	
	public override void _Ready()
	{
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
			
			// Handles collision box and texture rotation
			direction_angle = direction.Angle();
			Rotation = Mathf.RotateToward(Rotation, direction_angle, turning_speed * Delta);
			
			// Updates enemy velocity if facing the player
			if (Mathf.Abs(Rotation - direction_angle) < 0.05f && move)
			{
				velocity = velocity.MoveToward(direction * movement_speed, Delta * 100);
			}
			if (!move)
			{
				velocity = velocity.MoveToward(Vector2.Zero, Delta * 100);
			}
			
			// Handles Enemy Attacks when in range
			if (Attack_Timer.IsStopped())
			{
				Bullet new_bullet = Bullet.Instantiate<Bullet>();
				GetTree().Root.AddChild(new_bullet);
				new_bullet.direction = direction;
				new_bullet.Rotation = direction.Angle() + Mathf.Pi / 2;
				new_bullet.GlobalPosition = GlobalPosition + direction * 30;
				Attack_Timer.Start();
			}
		}
		
		Velocity = velocity;
		MoveAndSlide();
	}
}
