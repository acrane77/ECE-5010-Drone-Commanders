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
	private Sprite2D Scan_Sprite;
	public Asteroid asteroid;
	public Planet planet;
	public Minimap minimap;
	private bool move = false;
	private bool scan_scale = false;
	private float target_scale = 0.0f;

	public bool IsSelected = false;
	public DroneState CurrentState = DroneState.Idle;
	public Node2D CurrentTarget = null;
	public float MineRange = 100.0f;
	public int drone_id;

	private bool _low_power = false;
	private float _battery = 100.0f;
	private const float BATTERY_MAX = 100.0f;
	private const float MOVE_DRAIN = 0.25f;
	private const float CANNON_DRAIN = 0.01f;
	private const float MISSILE_DRAIN = 0.01f;
	private const float CHARGE_RATE = 5.0f;

	private float _current_draw = 0.0f;
	private bool _near_station = false;
	private Node2D _follow_target = null;
	private SpaceStation _current_station = null;
	
	[Export]
	public Inventory inventory_template;
	public Inventory inventory;

	private float _mine_timer = 0.0f;
	public float time_to_mine = 10.0f;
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
			}
		}
	}
	
	public override void _Ready()
	{
		base._Ready();
		
		Scan_Sprite = GetNode<Sprite2D>("Scan_Sprite");
		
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
		if (area.IsInGroup("station")) 
		{
			_near_station = true;
			_current_station = area as SpaceStation;
		}
	}
	
	protected override void OnAreaExited(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Remove(area);
		if (area.IsInGroup("station"))
		{
			_near_station = false;
			_current_station = null;
		}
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
				_mining_progress_bar.setValue((_mine_timer/time_to_mine) * 100.0f);
				
				if (_mine_timer >= time_to_mine) {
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
		
		if (scan_scale) ScanScale(Delta);

		if (move && _hasTarget) _current_draw += MOVE_DRAIN;

		_battery -= _current_draw * Delta;
		_battery = Mathf.Clamp(_battery, 0.0f, BATTERY_MAX);

		if (_near_station)
		{
			_battery = Mathf.Min(_battery + CHARGE_RATE * Delta, BATTERY_MAX);
			if (_low_power && _battery > 1.0f)
			{
				_low_power = false;
			}
		}

		if (_battery < 1.0f && !_low_power)
		{
			_low_power = true;
			HostPrint($"[Drone {drone_id}] Low power mode activated.\n");
		}
		else if (_battery > 1.0f && _low_power)
		{
			_low_power = false;
			HostPrint($"[Drone {drone_id}] Power restored.\n");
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

		if (_follow_target != null && IsInstanceValid(_follow_target))
		{
			_moveTarget = _follow_target.GlobalPosition;
			_hasTarget = true;
			move = true;
		}

		else if (_follow_target != null)
		{
			_follow_target = null;
			move = false;
		}

		// Movement
		_current_draw = 0.0f;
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

				float speed = _low_power ? movement_speed * 0.25f : movement_speed;
				velocity = Booster(velocity, speed * direction, Delta);
			}
		}
		else
		{
			velocity = Idle(velocity, Vector2.Zero, Delta);
		}

		Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}
	
	private void ScanScale(float delta)
	{
		float current_scale = Scan_Sprite.Scale.X;
		float new_scale = Mathf.MoveToward(current_scale, target_scale, 10.0f * delta);
		Scan_Sprite.Scale = new Vector2(new_scale, new_scale);
		Scan_Sprite.Rotation += 1.0f;
		Color color = Scan_Sprite.Modulate;
		color.A = 0.5f - (new_scale / target_scale * 0.5f);
		Scan_Sprite.Modulate = color;
		if (new_scale >= target_scale)
		{
			scan_scale = false;
			Scan_Sprite.Hide(); 
		}
	}
	
	private void ScanVisual(float radius)
	{
		target_scale = radius / 32.0f;
		Scan_Sprite.Scale = Vector2.Zero;
		Color color = Scan_Sprite.Modulate;
		color.A = 0.5f;
		Scan_Sprite.Modulate = color;
		Scan_Sprite.Show(); 
		scan_scale = true;
	}
	
	public int Scan(float radius)
	{
		ScanVisual(radius);
		
		float scan_draw = 0.001f * radius;
		_battery -= scan_draw;
		CalculatePowerDraw(scan_draw);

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
				collider.IsInGroup("station") ||
				collider.IsInGroup("enemies") ||
				collider.IsInGroup("planets") ||
				collider.IsInGroup("drones") ||
				collider.IsInGroup("player") ||
				collider.IsInGroup("sun")))
			{
				LastScanResults.Add(collider);
			}
		}
		
		return LastScanResults.Count;
	}

	public int MineTarget(int index)
	{
		_battery -= 0.01f;
		CalculatePowerDraw(2.0f);
		
		if (index >= 0 && index < LastScanResults.Count)
		{
			Node2D target = LastScanResults[index];
			
			CurrentState = DroneState.Mining;
			CurrentTarget = target;
			return 1;
		}
		else
		{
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

		if (drone_inv_ui == null) {
			return;
		}
		drone_inv_ui.setInventory(this.inventory);
		GlobalHand.Instance.second_active_inventory = this.inventory;

		Label drone_inv_label = drone_inv_ui.GetNode<Label>("CenterContainer/VBoxContainer/Label");
		CanvasLayer drone_hud_layer = GetTree().Root.FindChild("DroneHUDCanvasLayer", true, false) as CanvasLayer;

		if (drone_hud_layer == null) {
			return;
		}

		Label drone_options_label = drone_hud_layer.GetNode<Label>("DroneHUD/DroneOptionsContainer/DroneOptionsElements/Label");
		drone_inv_label.Text = $"Drone {drone_id} Cargo Hold";
		drone_options_label.Text = $"Drone {drone_id} Options";
	}

	public void CalculatePowerDraw(float amt)
	{
		_current_draw += amt;
	}
}
