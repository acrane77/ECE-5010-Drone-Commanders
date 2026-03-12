using Godot;
using System;

public partial class Player : CharacterBody2D
{
	[Export] public PackedScene bullet {get; set;}
	[Export] public PackedScene rocket {get; set;}
	
	[Export]
	public Inventory inventory;
	
	private Texture2D Booster_Texture = GD.Load<Texture2D>("res://Sprites/Player-Ship-Booster.svg");
	private Texture2D Idle_Texture = GD.Load<Texture2D>("res://Sprites/Player-Ship.svg");
	private GpuParticles2D Particles;
	
	public int max_health = 5;
	public int health = 5;
	public Vector2 direction;
	public Vector2 spawnpoint;
	private Timer Attack_Timer;
	private Timer Rocket_Timer;
	private Timer Heal_Timer;
	private Sprite2D Player_Sprite;
	private bool _is_input_available = true;
	
	public override void _Ready()
	{
		AddToGroup("player");
		Rotation = Mathf.Pi / -2;
		spawnpoint = GlobalPosition;
		Particles = GetNode<GpuParticles2D>("Particles");
		Particles.Emitting = false;
		Attack_Timer = GetNode<Timer>("Attack_Timer");
		Rocket_Timer = GetNode<Timer>("Rocket_Timer");
		Heal_Timer = GetNode<Timer>("Heal_Timer");
		Player_Sprite = GetNode<Sprite2D>("Player_Sprite");
		Player_Sprite.Texture = Idle_Texture;
	}
	
	public void respawn()
	{
		GlobalPosition = spawnpoint;
		Rotation = Mathf.Pi / -2;
		health = 5;
		Velocity = Vector2.Zero;
	}
	
	public void damage(int dmg)
	{
		health -= dmg;
		if (health <= 0) respawn();
		Heal_Timer.Start();
	}
	
	public void sendItemToInventory(InventoryItem inv_item) {
		inventory.insert(inv_item);
	}
	
	// DELETE THIS FUNCTION!
	public override void _UnhandledInput(InputEvent @event) {
		if (@event.IsEcho()) {
			// Key is counted twice, return.
			return;
		}
		
		if (@event.IsActionPressed("test_add_item")) {
			var test_item = GD.Load<InventoryItem>("res://ui/Inventory/Items/DummyItem.tres");
			sendItemToInventory(test_item);
		}
		
	}
	
	public override void _PhysicsProcess(double delta)
	{
		// Is input available
		_is_input_available = (GetViewport().GuiGetFocusOwner() == null)
			&& GlobalEvents.Instance.is_player_input_available;
		
		// Handles health regeneration
		if (Heal_Timer.IsStopped() && health < max_health)
		{
			health += 1;
			Heal_Timer.Start();
		}
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		// Handles rotation of player
		float rotate_inputs = Input.GetAxis("rotate_left", "rotate_right");
		if (_is_input_available) {
			Rotation += rotate_inputs * Mathf.Pi * Delta;
		}

		
		// Creates normalized direction vector
		direction = Vector2.FromAngle(Rotation);
		
		// Handles deceleration and movement based on direction map
		float move_inputs = Input.GetAxis("move_backwards", "move_forwards");
		if (move_inputs != 0 && _is_input_available)
		{
			if (move_inputs == 1) 
			{
				Player_Sprite.Texture = Booster_Texture;
				Particles.Emitting = true;
				velocity = velocity.MoveToward(direction * 200.0f, Delta * 100);
			}
			else 
			{
				Player_Sprite.Texture = Idle_Texture;
				Particles.Emitting = false;
				velocity = velocity.MoveToward(direction * -100.0f, Delta * 100);
			}
		}
		else
		{
			Player_Sprite.Texture = Idle_Texture;
			Particles.Emitting = false;
			velocity = velocity.MoveToward(Vector2.Zero, Delta * 100);
		}
		
		// Handles the creation and initial position/rotation of bullets
		if (Attack_Timer.IsStopped())
		{
			Node2D new_attack = null;
			
			if (Input.IsActionPressed("player_attack") && _is_input_available)
			{
				// Creates a new instance of the bullet on timer
				new_attack = bullet.Instantiate<Bullet>();
				new_attack.Set("origin", this);
			}
			else if (Input.IsActionPressed("rocket_attack") && Rocket_Timer.IsStopped() && _is_input_available)
			{
				// Creates a new instance of the rocket on timer
				new_attack = rocket.Instantiate<Rocket>();
				Rocket_Timer.Start();
			}
			if (new_attack != null)
			{
				// Sets position and orientation of the bullet
				new_attack.Set("direction", direction);
				new_attack.Rotation = direction.Angle() + Mathf.Pi / 2;
				new_attack.GlobalPosition = GlobalPosition + direction * 30;
				
				// Adds the new bullet to the scene
				GetTree().Root.CallDeferred("add_child", new_attack);
				
				Attack_Timer.Start();
			}
		}
		
		if (velocity.Length() > 200.0f)
		{
			velocity = velocity.Normalized() * 200.0f;
		}
		
		Velocity = velocity;
		MoveAndSlide();
	}
}
