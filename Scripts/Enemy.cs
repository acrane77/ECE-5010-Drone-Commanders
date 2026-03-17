using Godot;
using System;

public partial class Enemy : MoveableBody
{
	public Node2D player = null;
	public Minimap minimap;
	public SpawnArea spawner;
	private bool move = false;
	private Area2D Enemy_Inner;
	
	public override void _Ready()
	{
		base._Ready();
		
		AddToGroup("enemies");
		
		Enemy_Inner = GetNode<Area2D>("Enemy_Inner");
		
		Scanner.BodyEntered += OnBodyEntered;
		Scanner.BodyExited += OnBodyExited;
		Enemy_Inner.BodyEntered += on_inner_body_entered;
		Enemy_Inner.BodyExited += on_inner_body_exited;
		
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, false) as Minimap;
	}
	
	protected override void OnBodyEntered(Node2D body)
	{
		if (body.IsInGroup("player")) 
		{
			player = body;
			move = true;
		}
	}
	
	protected override void OnBodyExited(Node2D body)
	{
		if (body.IsInGroup("player")) 
		{
			player = null;
			move = false;
		}
	}
	
	private void on_inner_body_entered(Node2D body)
	{
		if (body.IsInGroup("player")) move = false;
	}
	
	private void on_inner_body_exited(Node2D body)
	{
		if (body.IsInGroup("player")) move = true;
	}
	
	protected override void Die()
	{
		if (minimap != null) minimap.Delete_Body(this);
		if (spawner != null) spawner.created -= 1;
		QueueFree();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		base._PhysicsProcess(delta);
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		// Handles deceleration based on player detection
		if (player != null)
		{
			// Creates normalized direction vector
			direction = (player.GlobalPosition - GlobalPosition).Normalized();
			
			// Handles enemy rotation
			Rotation = Mathf.RotateToward(Rotation, direction.Angle(), turning_speed * Delta);
			
			// Updates enemy velocity if facing the player
			if (Mathf.Abs(Rotation - direction.Angle()) < 0.05f && move) velocity = Booster(velocity, movement_speed * direction, Delta);
			else velocity = Idle(velocity, Vector2.Zero, Delta);
			
			// Creates a new instance of the bullet on timer
			Node2D new_attack = null;
			if (Attack_Timer.IsStopped()) new_attack = bullet.Instantiate<Bullet>();
			if (new_attack != null) Attack(new_attack);
		}
		if (!move) velocity = Idle(velocity, Vector2.Zero, Delta);
		
		Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}
}
