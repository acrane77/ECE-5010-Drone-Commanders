using Godot;
using System;

public partial class SpaceStation : Area2D
{
	// Hard coded to 1, since the ClickHitbox is the second CollsionShape2D
	// in the scene tree. I'm not sure of a better way to do this.
	private const int _click_hitbox_idx = 1;
	
	private SpaceStationUi _space_station_ui;
	
	[Export] public PackedScene drone {get; set;}
	
	[Export] public int player_health;
	[Export] public float player_speed;
	[Export] public int drone_health;
	[Export] public float drone_speed;
	[Export] public Inventory station_inventory { get; set; }
	
	private void _onCloseButtonPressed() {
		_space_station_ui.Visible = false;
	}
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		AddToGroup("station");
		
		this.BodyEntered += OnBodyEntered;
		_space_station_ui = GetNode<SpaceStationUi>("%SpaceStationUI");
		_space_station_ui.CloseButtonPressed += _onCloseButtonPressed;
		
		GlobalEvents.Instance.drone_spawn_location = this.GlobalPosition + new Vector2(225, 0);
	}
	
	public void AddDrone()
	{
		// Creates new drone instance
		Node2D new_drone = drone.Instantiate<Drone>();
		
		// Sets initial values for the new drone
		new_drone.Set("movement_Speed", drone_speed);
		new_drone.Set("max_health", drone_health);
		new_drone.Rotation = Mathf.Pi / 2;
		new_drone.GlobalPosition = GlobalPosition;
		
		// Adds the new drone to the scene
		GetTree().Root.CallDeferred("add_child", new_drone);
	}
	
	private void OnBodyEntered(Node2D body)
	{
		if (body is Player player)
		{
			player.movement_speed = player_speed;
			player.max_health = player_health;
		}
		else if (body is Drone cur_drone)
		{
			cur_drone.movement_speed = drone_speed;
			cur_drone.max_health = drone_health;
		}
	}
	
	public override void _InputEvent(Viewport viewport, InputEvent @event, int shapeIdx) {
		if (@event is InputEventMouseButton mouseEvent && (shapeIdx == _click_hitbox_idx)) {
			if (mouseEvent.ButtonIndex == MouseButton.Left && mouseEvent.Pressed) {
				_space_station_ui.Visible = true;
			}
		}
	}
	
}
