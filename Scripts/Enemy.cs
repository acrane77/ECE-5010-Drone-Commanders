using Godot;
using System;

public partial class Enemy : CharacterBody2D
{
	[Export] public PackedScene bullet {get; set;}
	
	private Texture2D Booster_Texture = GD.Load<Texture2D>("res://Sprites/Enemy_Ship_Booster.png");
	private Texture2D Idle_Texture = GD.Load<Texture2D>("res://Sprites/Enemy_Ship.png");
	private GpuParticles2D Particles;
	
	public Node2D player_body = null;
	public const float movement_speed = 125.0f;
	public const float turning_speed = Mathf.Pi * 2;
	public int health = 5;
	public Vector2 direction;
	public bool move = false;
	private Timer Attack_Timer;
	private Sprite2D Enemy_Sprite;
	public Minimap minimap;
	
	public override void _Ready()
	{
		AddToGroup("enemies");
		Rotation = Mathf.Pi / -2;
		Particles = GetNode<GpuParticles2D>("Particles");
		Particles.Emitting = false;
		Attack_Timer = GetNode<Timer>("Attack_Timer");
		Enemy_Sprite = GetNode<Sprite2D>("Enemy_Sprite");
		Enemy_Sprite.Texture = Idle_Texture;
		Area2D enemy_detection = GetNode<Area2D>("Enemy_Detection");
		Area2D enemy_inner = GetNode<Area2D>("Enemy_Inner");
		enemy_detection.BodyEntered += on_body_entered;
		enemy_detection.BodyExited += on_body_exited;
		enemy_inner.BodyEntered += on_inner_body_entered;
		enemy_inner.BodyExited += on_inner_body_exited;
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, false) as Minimap;
	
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
	
	public void damage(int dmg)
	{
		health -= dmg;
		if (health <= 0) 
		{
			if (minimap != null) minimap.Delete_Drone(this);
			QueueFree();
		};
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
				Enemy_Sprite.Texture = Booster_Texture;
				Particles.Emitting = true;
				velocity = velocity.MoveToward(direction * movement_speed, Delta * 100);
			}
			else 
			{
				Enemy_Sprite.Texture = Idle_Texture;
				Particles.Emitting = false;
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
			Enemy_Sprite.Texture = Idle_Texture;
			Particles.Emitting = false;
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
