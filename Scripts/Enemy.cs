using Godot;
using System;
using System.Collections.Generic;

public partial class Enemy : MoveableBody
{
	public Node2D target = null;
	public Minimap minimap;
	public SpawnArea spawner;
	private List<Node2D> inner;
	private Area2D Enemy_Inner;
	private Timer Despawn_Timer;
	
	public override void _Ready()
	{
		base._Ready();
		
		AddToGroup("enemies");
		
		inner = new List<Node2D>();
		Enemy_Inner = GetNode<Area2D>("Enemy_Inner");
		Despawn_Timer = GetNode<Timer>("Despawn_Timer");
		
		Scanner.BodyEntered += OnBodyEntered;
		Scanner.BodyExited += OnBodyExited;
		Enemy_Inner.BodyEntered += on_inner_body_entered;
		Enemy_Inner.BodyExited += on_inner_body_exited;
		
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, false) as Minimap;
	}
	
	protected override void OnBodyEntered(Node2D body)
	{
		if (body.IsInGroup("player") || body.IsInGroup("drones"))
		{
			if (!scanned.Contains(body)) scanned.Add(body);
			UpdateTarget();
		}
	}
	
	protected override void OnBodyExited(Node2D body)
	{
		scanned.Remove(body);
		UpdateTarget();
	}
	
	private void on_inner_body_entered(Node2D body)
	{
		if (body.IsInGroup("player") || body.IsInGroup("drones")) 
		{
			if (!inner.Contains(body))inner.Add(body);
		}
	}
	
	private void on_inner_body_exited(Node2D body)
	{
		inner.Remove(body);
	}
	
	private void UpdateTarget()
	{
		scanned.RemoveAll(t => !IsInstanceValid(t));
		if (scanned.Count > 0) target = scanned[0];
		else target = null;
	}
	
	protected override void Die()
	{
		if (minimap != null) minimap.Delete_Body(this);
		if (spawner != null) spawner.Destroyed();
		QueueFree();
	}
	
	private void OnDespawnTimerTimeout()
	{
		Die();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		base._PhysicsProcess(delta);
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		inner.RemoveAll(t => !IsInstanceValid(t));
		
		if (target != null && !IsInstanceValid(target)) UpdateTarget();
		
		// Handles deceleration based on player detection
		if (target != null)
		{
			if (!Despawn_Timer.IsStopped()) Despawn_Timer.Stop();
			
			// Creates normalized direction vector
			direction = (target.GlobalPosition - GlobalPosition).Normalized();
			
			// Handles enemy rotation
			Rotation = Mathf.RotateToward(Rotation, direction.Angle(), turning_speed * Delta);
			
			// Updates enemy velocity if facing the player
			if (Mathf.Abs(Rotation - direction.Angle()) < 0.05f && inner.Count == 0) velocity = Booster(velocity, movement_speed * direction, Delta);
			else velocity = Idle(velocity, Vector2.Zero, Delta);
			
			// Creates a new instance of the bullet on timer
			Node2D new_attack = null;
			if (Attack_Timer.IsStopped()) new_attack = bullet.Instantiate<Bullet>();
			if (new_attack != null) Attack(new_attack);
		}
		else 
		{
			velocity = Idle(velocity, Vector2.Zero, Delta);
			if (Despawn_Timer.IsStopped()) Despawn_Timer.Start();
		}
		
		Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}
}
