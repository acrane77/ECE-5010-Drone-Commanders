using Godot;
using System;

public partial class Player : MoveableBody
{
	[Export] public PackedScene rocket {get; set;}
	
	public Asteroid asteroid;
	public Planet planet;
	
	public Area2D mine_target;
	private float _mine_timer = 0.0f;
	public float time_to_mine = 5.0f;
	private float _mine_range = 100.0f;
	private bool _is_mining = false;
	
	private MiningProgressBar _mining_progress_bar;
	
	[Export]
	public Inventory inventory;
	
	private bool free_cam = false;
	private Vector2 spawnpoint;
	private Timer Rocket_Timer;
	public bool _is_input_available = true;
	
	private void ExecuteHarvest() {
		if (!IsInstanceValid(mine_target)) return;
		
		InventoryItem item = null;
		
		if (mine_target is Planet) {
			PlanetOrbits planet_orbit = (PlanetOrbits)mine_target.GetParent();
			item = planet_orbit.GetRandomDrop();
		} else if (mine_target is Asteroid) {
			item = ((Asteroid)mine_target).GetRandomDrop();
		}
		
		if (IsInstanceValid(item)) {
			sendItemToInventory(item);
		}
	}
	
	public override void _Ready()
	{
		base._Ready();
		
		AddToGroup("player");
		
		Scanner.AreaEntered += OnAreaEntered;
		Scanner.AreaExited += OnAreaExited;
		
		Rocket_Timer = GetNode<Timer>("Rocket_Timer");
		spawnpoint = GlobalPosition;
		
		GlobalHand.Instance.player_inventory = inventory;
		
		_mining_progress_bar = GetNode<MiningProgressBar>("MiningProgressBar");
		
		GlobalEvents.Instance.player = this;
	}
	
	protected override void OnAreaEntered(Area2D area) 
	{
		if (area.IsInGroup("planets") || area.IsInGroup("asteroids")) scanned.Add(area);
	}
	
	protected override void OnAreaExited(Area2D area) 
	{
		if (area.IsInGroup("planets") || area.IsInGroup("asteroids")) scanned.Remove(area);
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
	
	public void sendItemToInventory(InventoryItem inv_item) {
		inventory.insert(inv_item);
	}
	
	public override void _UnhandledInput(InputEvent @event) {
		if (@event.IsEcho()) {
			// Key is counted on release
			return;
		}
		
		if (@event.IsActionPressed("mine") && IsInstanceValid(mine_target)) {
			_mining_progress_bar.Visible = true;
			_is_mining = true;
		} else if (@event.IsActionReleased("mine") && IsInstanceValid(mine_target)) {
			_mining_progress_bar.Visible = false;
			_is_mining = false;
			_mine_timer = 0.0f;
		}
		if (@event.IsActionPressed("test_add_iron")) {
			InventoryItem test_item = GD.Load<InventoryItem>("res://ui/Inventory/Items/Solids/Iron.tres");
			for (int i = 0; i < 10; i++) {
				sendItemToInventory(test_item);
			}
		} else if (@event.IsActionPressed("test_add_copper")) {
			InventoryItem test_item = GD.Load<InventoryItem>("res://ui/Inventory/Items/Solids/Copper.tres");
			for (int i = 0; i < 10; i++) {
				sendItemToInventory(test_item);
			}
		} else if (@event.IsActionPressed("test_add_nitrogen")) {
			InventoryItem test_item = GD.Load<InventoryItem>("res://ui/Inventory/Items/Gases/Nitrogen.tres");
			for (int i = 0; i < 10; i++) {
				sendItemToInventory(test_item);
			}
		}
	}
	
	public override void _PhysicsProcess(double delta)
	{
		base._PhysicsProcess(delta);
		if (_is_mining && mine_target != null) {
			if (GlobalPosition.DistanceTo(mine_target.GlobalPosition) <= _mine_range) {
				_mine_timer += (float)delta;
				_mining_progress_bar.setValue((_mine_timer/time_to_mine) * 100.0f);
				
				if (_mine_timer >= time_to_mine) {
					_mine_timer = 0.0f;
					ExecuteHarvest();
				}
			}
			else {
				_is_mining = false;
				_mine_timer = 0.0f;
			}
		} else if (mine_target == null) {
			_mining_progress_bar.Visible = false;
			_is_mining = false;
			_mine_timer = 0.0f;
		}
		// Is input available
		_is_input_available = (GetViewport().GuiGetFocusOwner() == null)
			&& GlobalEvents.Instance.objects_blocking_player_input == 0;
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		if (Input.IsActionJustPressed("free_cam") && _is_input_available) free_cam = !free_cam;
		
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
