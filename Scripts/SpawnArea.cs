using Godot;
using System;

public partial class SpawnArea : Area2D
{
	[Export] public PackedScene entity {get; set;}
	[Export] public string entity_group;
	[Export] public int spawn_cap = 0;
	[Export] public float spawn_rate = 1.0f;
	[Export] public float size = 0.0f;
	[Export] public float width = 0.0f;
	
	public Node2D player_body = null;
	public bool spawn = false;
	private int created = 0;
	public RandomNumberGenerator random = new RandomNumberGenerator();
	
	private CollisionShape2D Spawn_Collision;
	private Timer Spawn_Timer;
	private Area2D Spawn_Inner;
	private CollisionShape2D Inner_Collision;
	private AsteroidOrbits Asteroid_Orbits;
	
	public override void _Ready()
	{
		Spawn_Collision = GetNode<CollisionShape2D>("Spawn_Collision");
		Spawn_Timer = GetNode<Timer>("Spawn_Timer");
		Spawn_Inner = GetNodeOrNull<Area2D>("Spawn_Inner");
		
		Asteroid_Orbits = null;
		if (entity_group == "asteroids") Asteroid_Orbits = GetNode<AsteroidOrbits>("Asteroid_Orbits");
		if (Asteroid_Orbits != null) spawn = true;
		
		Spawn_Collision.Shape = new CircleShape2D { Radius = size };
		
		if (width == size) Spawn_Inner = null;
		if (Spawn_Inner != null)
		{
			Inner_Collision = Spawn_Inner.GetNode<CollisionShape2D>("Inner_Collision");
			Inner_Collision.Shape = new CircleShape2D { Radius = size - width};
			
			Spawn_Inner.BodyEntered += on_inner_body_entered;
			Spawn_Inner.BodyExited += on_inner_body_exited;
		}
		
		Spawn_Timer.WaitTime = spawn_rate;
		this.BodyEntered += on_body_entered;
		this.BodyExited += on_body_exited;
	}
	
	private void on_body_entered(Node2D body)
	{
		if (body.IsInGroup("player"))
		{
			player_body = body;
			spawn = true;
		}
	}
	
	private void on_body_exited(Node2D body)
	{
		if (body.IsInGroup("player"))
		{
			player_body = null;
			if (entity_group != "asteroids") spawn = false;
		}
	}
	
	private void on_inner_body_entered(Node2D body)
	{
		if (body.IsInGroup("player")) 
		{
			if (entity_group != "asteroids") spawn = false;
		}
	}
	
	private void on_inner_body_exited(Node2D body)
	{
		if (body.IsInGroup("player")) 
		{
			spawn = true;
		}
	}
	
	public void Destroyed()
	{
		created -= 1;
		if (Spawn_Timer.IsStopped()) Spawn_Timer.Start();
	}
	
	private void on_timer_timeout()
	{
		if (spawn && created < spawn_cap)
		{
			// Creates a new instance of the entity on spawn timer
			Node2D new_entity = entity.Instantiate<Node2D>();
			created += 1;
			new_entity.Set("spawner", this);
			
			// Sets the position of the new entity randomly
			random.Randomize();
			float angle = random.RandfRange(0, Mathf.Tau);
			Vector2 direction = Vector2.FromAngle(angle);
			
			// Adds the new entity to the scene
			if (Asteroid_Orbits != null) 
			{
				float distance = random.RandfRange(size, size - width);
				new_entity.GlobalPosition = this.GlobalPosition + direction * distance;
				new_entity.Rotation = direction.Angle();
				Asteroid_Orbits.CallDeferred("add_child", new_entity);
				Asteroid_Orbits.CallDeferred("AddAsteroid", new_entity);
			}
			else if (player_body != null)
			{
				new_entity.GlobalPosition = player_body.GlobalPosition + direction * 400;
				GetTree().Root.CallDeferred("add_child", new_entity);
			}
			
			// Stops the timer when at spawn cap
			if (created >= spawn_cap) Spawn_Timer.Stop();
		}
	}
}
