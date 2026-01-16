using Godot;
using System;

public partial class Enemy_AI : CharacterBody2D
{
	public Node2D player_body = null;
	public const float movement_speed = 150.0f;
	public const float turning_speed = Mathf.Pi * 2;
	public float direction_angle = Mathf.Pi / -2;
	public Vector2 direction;
	
	public override void _Ready()
	{
		Area2D enemy_detection = GetNode<Area2D>("Enemy_Detection");
		enemy_detection.BodyEntered += on_body_entered;
		enemy_detection.BodyExited += on_body_exited;
	}
	
	private void on_body_entered(Node2D body)
	{
		if (body.Name == "Player_Body")
		{
			player_body = body;
		}
	}
	
	private void on_body_exited(Node2D body)
	{
		if (body.Name == "Player_Body")
		{
			player_body = null;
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
			if (Mathf.Abs(Rotation - direction_angle) <0.05f)
			{
				velocity = direction * movement_speed;
			}
		}
		else
		{
			velocity = velocity.MoveToward(Vector2.Zero, Delta * 1000);
		}
		Velocity = velocity;
		MoveAndSlide();
	}
}
