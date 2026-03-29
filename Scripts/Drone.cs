// This file is for defining Drone related methods
// For adding scripts go to DroneScripts.cs

using Godot;
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Reflection;

public enum DroneState { Idle, Mining, Moving }

public partial class Drone : MoveableBody
{
	public Asteroid asteroid;
	public Planet planet;
	public Minimap minimap;
	private bool move = false;

	public bool IsSelected = false;
	public DroneState CurrentState = DroneState.Idle;
	public Node2D CurrentTarget = null;
	public float MineRange = 100.0f;
	public int drone_id;

	private float _battery = 100.0f;
	private const float BATTERY_MAX = 100.0f;
	private const float MOVE_DRAIN = 0.5f;
	private const float CANNON_DRAIN = 1.0f;
	private const float MISSILE_DRAIN = 3.0f;
	private const float CHARGE_RATE = 10.0f;

	private float _current_draw = 0.0f;
	private bool _near_station = false;
	// TODO connect to space station
	// private Station _current_station = null;
	
	[Export]
	public Inventory inventory_template;
	public Inventory inventory;

	private float _mine_timer = 0.0f;
	private float _mine_speed = 2.0f;
	private MiningProgressBar _mining_progress_bar;
	
	[Export] 
	public PackedScene rocket { get; set; }
	
	private void ExecuteHarvest() {
		if (!IsInstanceValid(CurrentTarget)) return;

		Node targetScript = null;
		if (CurrentTarget.HasMeta("master_script")) {
			targetScript = CurrentTarget.GetMeta("master_script").As<Node>();
		} else if (CurrentTarget.HasMethod("GetRandomDrop")) {
			targetScript = CurrentTarget;
		}

		if (targetScript != null && targetScript.HasMethod("GetRandomDrop")) {
			
			InventoryItem item = (InventoryItem)targetScript.Call("GetRandomDrop");
			if (item != null) {
				sendItemToInventory(item);
				HostPrint($"[{Name}] SUCCESS: Mined {item.name}!\n");
				OpenDroneInventory(); 
			}
		}
	}
	
	public override void _Ready()
	{
		base._Ready();
		
		// Duplicate inventory resourcerather than using the .tres file itself 
		// since there can be multiple drones.
		if (inventory_template != null) {
			inventory = inventory_template.clone();
		}
		
		AddToGroup("drones");
		
		Scanner.AreaEntered += OnAreaEntered;
		Scanner.AreaExited += OnAreaExited;
		
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, true) as Minimap;

		InputPickable = true;
		
		_mining_progress_bar = GetNode<MiningProgressBar>("MiningProgressBar");

		// Sync drone state and start player's script.
		InitScripts();
	}

	protected override void OnAreaEntered(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Add(area);
		if (area.IsInGroup("station")) _near_station = true;
	}
	
	protected override void OnAreaExited(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Remove(area);
		if (area.IsInGroup("station")) _near_station = false;
	}
	
	protected override void Die() 
	{	
		if (_isScriptLoaded) destroy(drone_id); // This frees the interpreter
		if (minimap != null) minimap.Delete_Body(this);
		QueueFree();
	}

	public override void _PhysicsProcess(double delta) {
		TickScripts((float)delta);

		if (CurrentState == DroneState.Mining && CurrentTarget != null) 
		{
			_mining_progress_bar.Visible = true;
			if (GlobalPosition.DistanceTo(CurrentTarget.GlobalPosition) <= MineRange) {
				_mine_timer += (float)delta;
				_mining_progress_bar.setValue((_mine_timer/_mine_speed) * 100.0f);
				
				if (_mine_timer >= _mine_speed) {
					_mine_timer = 0.0f;
					ExecuteHarvest();
				}
			} else {
				_mine_timer = 0.0f;
				_mining_progress_bar.setValue(0.0f);
				_mining_progress_bar.Visible = false;
			}
		} else {
			_mine_timer = 0.0f;
			_mining_progress_bar.setValue(0.0f);
			_mining_progress_bar.Visible = false;
		}

		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		_current_draw = 0.0f;

		if (move && _hasTarget) _current_draw += MOVE_DRAIN;

		_battery -= _current_draw * Delta;
		_battery = Mathf.Clamp(_battery, 0.0f, BATTERY_MAX);

		// TODO allow charge() fnc
		// if (_near_station)

		if (_battery <= 0.0f && _isScriptLoaded)
		{
			HostStop();
			HostPrint($"[Drone {drone_id}] Battery depleted. All systems offline.\n");
			_isScriptLoaded = false;
			destroy(drone_id);
		}

		// Cannon rotation, rotate toward target then fire (auto aim)
		if (_hasCannonTarget)
		{
			if (_cannonTarget >= 0 && _cannonTarget < LastScanResults.Count)
			{
				Node2D target = LastScanResults[_cannonTarget];
				Vector2 cannonDirection = (target.GlobalPosition - GlobalPosition).Normalized();
				float targetAngle = cannonDirection.Angle();
				Rotation = Mathf.RotateToward(Rotation, targetAngle, turning_speed * Delta);

				if (Mathf.Abs(Mathf.AngleDifference(Rotation, targetAngle)) < 0.05f)
				{
					if (Attack_Timer.IsStopped())
					{
						direction = cannonDirection;
						Attack(bullet.Instantiate<Bullet>());
						_hasCannonTarget = false;
						_cannonTarget = -1;
					}
				}
			}
			else
			{
				// Target left scan range
				_hasCannonTarget = false;
				_cannonTarget = -1;
			}
		}

		// Missile rotation, rotate toward manual target then fire
		if (_hasMissileTarget)
		{
			Vector2 missileDirection = (_missileTarget - GlobalPosition).Normalized();
			float targetAngle = missileDirection.Angle();
			Rotation = Mathf.RotateToward(Rotation, targetAngle, turning_speed * Delta);

			if (Mathf.Abs(Mathf.AngleDifference(Rotation, targetAngle)) < 0.05f)
			{
				if (Attack_Timer.IsStopped())
				{
					direction = missileDirection;
					Attack(rocket.Instantiate<Rocket>());
					_hasMissileTarget = false;
				}
			}
		}

		// Movement
		if (move && _hasTarget)
		{
			Vector2 distance_to_target = _moveTarget - GlobalPosition;

			if (distance_to_target.Length() <= 10.0f)
			{
				_hasTarget = false;
				move = false;
				Velocity = Vector2.Zero;
				velocity = Vector2.Zero;
				velocity = Idle(velocity, Vector2.Zero, Delta);
			}
			else
			{
				direction = distance_to_target.Normalized();

				// Only rotate toward movement if no weapon is currently aiming
				if (!_hasCannonTarget && !_hasMissileTarget)
					Rotation = Mathf.RotateToward(Rotation, direction.Angle(), turning_speed * Delta);

				velocity = Booster(velocity, movement_speed * direction, Delta);
			}
		}
		else
		{
			velocity = Idle(velocity, Vector2.Zero, Delta);
		}

		Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}


	public int Scan(float radius)
	{	
		LastScanResults.Clear();
		var space = GetWorld2D().DirectSpaceState;
		var circle = new CircleShape2D { Radius = radius };
		var query = new PhysicsShapeQueryParameters2D
		{
			Shape = circle,
			Transform = new Transform2D(0, GlobalPosition),
			CollideWithAreas = true,
			CollideWithBodies = true,
			Exclude = new Godot.Collections.Array<Rid> { GetRid() }
		};

		var hits = space.IntersectShape(query, 256);

		foreach (var hit in hits)
		{
			Node2D collider = hit["collider"].As<Node2D>();

			if (collider != null && (
				collider.IsInGroup("asteroids") ||
				collider.IsInGroup("enemies") ||
				collider.IsInGroup("planets") ||
				collider.IsInGroup("drones") ||
				collider.IsInGroup("player")))
			{
				LastScanResults.Add(collider);
			}
		}
		
		return LastScanResults.Count;
	}

	

	public int MineTarget(int index)
	{
		if (index >= 0 && index < LastScanResults.Count)
		{
			Node2D target = LastScanResults[index];
			GD.Print($"[{Name}] MINE: Accepted command to mine {target.Name}!");
			
			CurrentState = DroneState.Mining;
			CurrentTarget = target;
			return 1;
		}
		else
		{
			GD.PrintErr($"[{Name}] MINE: Invalid target index {index}.");
			return 0;
		}
	}

	public override void _InputEvent(Viewport viewport, InputEvent @event, int shapeIdx) 
	{
		if (@event is InputEventMouseButton mouseEvent) {
			if (mouseEvent.ButtonIndex == MouseButton.Left && mouseEvent.Pressed) {
				GetTree().CallGroup("drones", "Deselect");
				IsSelected = true;
				GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.DroneClicked);
				GlobalEvents.Instance.selected_drone = this;
				OpenDroneInventory();
			}
		}
	}
	
	public void Deselect() 
	{
		IsSelected = false;
	}
	
	public override void _ExitTree()
	{
		base._ExitTree();
	}
	
	public void sendItemToInventory(InventoryItem inv_item) {
		inventory.insert(inv_item);
	}
	
	public void OpenDroneInventory() {
		InventoryUI drone_inv_ui = GetTree().Root.FindChild("DroneInventoryUI", true, false) as InventoryUI;

		if (drone_inv_ui == null) 
		{
			GD.PrintErr($"[{Name}] Could not find DroneInventoryUI node.");
			return;
		}
		drone_inv_ui.setInventory(this.inventory);
		GlobalHand.Instance.second_active_inventory = this.inventory;

		Label drone_inv_label = drone_inv_ui.GetNode<Label>("CenterContainer/VBoxContainer/Label");
		CanvasLayer drone_hud_layer = GetTree().Root.FindChild("DroneHUDCanvasLayer", true, false) as CanvasLayer;

		if (drone_hud_layer == null)
		{
			GD.PrintErr($"[{Name}] Could not find DroneHUDCanvasLayer node");
			return;
		}

		Label drone_options_label = drone_hud_layer.GetNode<Label>("DroneHUD/DroneOptionsContainer/DroneOptionsElements/Label");
		drone_inv_label.Text = $"Drone {drone_id} Cargo Hold";
		drone_options_label.Text = $"Drone {drone_id} Options";

	}
}
