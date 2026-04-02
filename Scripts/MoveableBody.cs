using Godot;
using System;
using System.Collections.Generic;

public partial class MoveableBody : CharacterBody2D
{
	[Export] public PackedScene bullet { get; set; }
	[Export] public Texture2D Booster_Texture;
	[Export] public Texture2D Idle_Texture;
	[Export] public int max_health;
	[Export] public float turning_speed;
	[Export] public float movement_speed;
	
	protected GpuParticles2D Particles;
	protected Area2D Scanner;
	protected Timer Heal_Timer;
	protected Timer Attack_Timer;
	protected Sprite2D Sprite;
	protected int health;
	protected Vector2 direction;
	protected List<Node2D> scanned;
	
	private HealthBar _health_bar;
	
	public override void _Ready()
	{
		Particles = GetNode<GpuParticles2D>("Particles");
		Scanner = GetNode<Area2D>("Scanner");
		Heal_Timer = GetNode<Timer>("Heal_Timer");
		Attack_Timer = GetNode<Timer>("Attack_Timer");
		Sprite = GetNode<Sprite2D>("Sprite");
		
		scanned = new List<Node2D>();
		Rotation = Mathf.Pi / -2;
		Particles.Emitting = false;
		Sprite.Texture = Idle_Texture;
		health = max_health;
		_health_bar = GetNode<HealthBar>("HealthBar");
		_health_bar.max_health = max_health;
		_health_bar.setValue(health);
	}
	
	public virtual void damage(int dmg)
	{
		health -= dmg;
		Heal_Timer.Start();
		if (health <= 0) Die();
	}
	
	protected virtual void Die()
	{
		QueueFree();
	}
	
	protected virtual void OnBodyEntered(Node2D body) {}
	
	protected virtual void OnBodyExited(Node2D body) {}
	
	protected virtual void OnAreaEntered(Area2D Area) {}
	
	protected virtual void OnAreaExited(Area2D Area) {}
	
	protected Vector2 MaxVelocity(Vector2 velocity)
	{
		if (velocity.Length() > movement_speed) velocity = velocity.Normalized() * movement_speed;
		return velocity;
	}
	
	protected Vector2 Idle(Vector2 cur_velocity, Vector2 new_velocity, float Delta)
	{
		Sprite.Texture = Idle_Texture;
		Particles.Emitting = false;
		cur_velocity = cur_velocity.MoveToward(new_velocity, Delta * 100);
		return cur_velocity;
	}
	
	protected Vector2 Booster(Vector2 cur_velocity, Vector2 new_velocity, float Delta)
	{
		if (Sprite != null) Sprite.Texture = Booster_Texture;
		if (Particles != null) Particles.Emitting = true;
		cur_velocity = cur_velocity.MoveToward(new_velocity, Delta * 100);
		return cur_velocity;
	}
	
	protected void Attack(Node2D new_attack)
	{
		// Sets position and orientation of the bullet
		new_attack.Set("origin", this);
		new_attack.Set("direction", direction);
		new_attack.Rotation = direction.Angle() + Mathf.Pi / 2;
		new_attack.GlobalPosition = GlobalPosition + direction * 30;
		
		// Adds the new bullet to the scene
		GetTree().Root.CallDeferred("add_child", new_attack);
		Attack_Timer.Start();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		_health_bar.setValue(health);
		if (Heal_Timer.IsStopped() && health < max_health)
		{
			health += 1;
			Heal_Timer.Start();
		}
	}
}
