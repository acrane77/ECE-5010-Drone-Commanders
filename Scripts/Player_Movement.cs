using Godot;
using System;

public partial class Player_Movement : CharacterBody2D
{
	[Export] public PackedScene Bullet {get; set;}
	
	private Sprite2D Player_Sprite;
	private CollisionShape2D Player_Collision;
	private Timer Attack_Timer;
	
	public override void _Ready()
	{
		Player_Sprite = GetNode<Sprite2D>("Player_Sprite");
		Player_Collision = GetNode<CollisionShape2D>("Player_Collision");
		Attack_Timer = GetNode<Timer>("Attack_Timer");
	}
	
	public const float movement_speed = 200.0f;
	public const float turning_speed = Mathf.Pi;
	public float direction_angle = Mathf.Pi / -2;
	public Vector2 direction;
	
	public override void _PhysicsProcess(double delta)
	{
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		// Handles rotation of player in direction_angle
		float rotate_inputs = Input.GetAxis("rotate_left", "rotate_right");
		direction_angle += rotate_inputs * turning_speed * Delta;
		
		// Handles collision box and texture rotation
		Player_Collision.Rotation = direction_angle;
		Player_Sprite.Rotation = direction_angle;
		
		// Creates normalized direction vector
		direction = Vector2.FromAngle(direction_angle);
		
		// Handles deceleration and movement based on direction map
		float move_inputs = Input.GetAxis("move_backwards", "move_forwards");
		if (move_inputs != 0)
		{
			velocity = velocity.MoveToward(direction * movement_speed * move_inputs, Delta * 100);
		}
		else
		{
			velocity = velocity.MoveToward(Vector2.Zero, Delta * 100);
		}
		
		// Handles the creation and initial position/rotation of bullets
		if (Input.IsActionPressed("player_attack"))
		{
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
