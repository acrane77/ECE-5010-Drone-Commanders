using Godot;
using System;

public partial class Player : MoveableBody
{
	[Export] public PackedScene rocket {get; set;}
	
	public Asteroid asteroid;
	public Planet planet;
	private bool free_cam = false;
	private Vector2 spawnpoint;
	private Timer Rocket_Timer;
	private bool _is_input_available = true;
	
	public override void _Ready()
	{
		base._Ready();
		
		AddToGroup("player");
		
		Scanner.AreaEntered += OnAreaEntered;
		Scanner.AreaExited += OnAreaExited;
		
		Rocket_Timer = GetNode<Timer>("Rocket_Timer");
		spawnpoint = GlobalPosition;
	}
	
	protected override void OnAreaEntered(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Add(area);
	}
	
	protected override void OnAreaExited(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Remove(area);
	}
	
	public void Respawn()
	{
		GlobalPosition = spawnpoint;
		Rotation = Mathf.Pi / -2;
		health = max_health;
		Velocity = Vector2.Zero;
	}
	
	protected override void Die()
	{
		Respawn();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		base._PhysicsProcess(delta);

		// Is input available
		_is_input_available = (GetViewport().GuiGetFocusOwner() == null)
			&& GlobalEvents.Instance.is_player_input_available;
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		if (Input.IsActionJustPressed("free_cam")) free_cam = !free_cam;
		
		// Handles rotation of player
		if (!free_cam && _is_input_available)
		{
			float rotate_inputs = Input.GetAxis("rotate_left", "rotate_right");
			Rotation += rotate_inputs * turning_speed * Delta;
		}
		
		// Creates normalized direction vector
		direction = Vector2.FromAngle(Rotation);
		
		// Handles deceleration and movement based on direction map
		float move_inputs = Input.GetAxis("move_backwards", "move_forwards");

		if (move_inputs != 0 && !free_cam && _is_input_available)
		{
			if (move_inputs == 1) velocity = Booster(velocity, direction * movement_speed, Delta);
			else velocity = Idle(velocity, direction * -movement_speed / 2, Delta);
		}
		else velocity = Idle(velocity, Vector2.Zero, Delta);
		
		// Handles the creation and initial position/rotation of bullets
		if (Attack_Timer.IsStopped())
		{
			Node2D new_attack = null;
			
			if (Input.IsActionPressed("player_attack") && _is_input_available)
			{
				// Creates a new instance of the bullet on timer
				new_attack = bullet.Instantiate<Bullet>();
			}
			else if (Input.IsActionPressed("rocket_attack") && Rocket_Timer.IsStopped() && _is_input_available)
			{
				// Creates a new instance of the rocket on timer
				new_attack = rocket.Instantiate<Rocket>();
				Rocket_Timer.Start();
			}
			
			if (new_attack != null) Attack(new_attack);
		}
		
		Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}
}
