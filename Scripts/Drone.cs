using Godot;
using System;

public partial class Drone : MoveableBody
{
	public Asteroid asteroid;
	public Planet planet;
	public Minimap minimap;
	private bool move = false;
	
	public override void _Ready()
	{
		base._Ready();
		
		AddToGroup("drones");
		
		Scanner.AreaEntered += OnAreaEntered;
		Scanner.AreaExited += OnAreaExited;
		
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, true) as Minimap;

		InputPickable = true;
	}
	
	protected override void OnAreaEntered(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Add(area);
	}
	
	protected override void OnAreaExited(Area2D area) 
	{
		if (area.IsInGroup("planet") || area.IsInGroup("asteroid")) scanned.Remove(area);
	}
	
	protected override void Die()
	{
		if (minimap != null) minimap.Delete_Body(this);
		QueueFree();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		base._PhysicsProcess(delta);
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		if (!move) velocity = Vector2.Zero;
		
		Velocity = Velocity = MaxVelocity(velocity);
		MoveAndSlide();
	}
	
	public override void _InputEvent(Viewport viewport, InputEvent @event, int shapeIdx) {
		if (@event is InputEventMouseButton mouseEvent) {
			if (mouseEvent.ButtonIndex == MouseButton.Left && mouseEvent.Pressed) {
				GlobalEvents.Instance.EmitSignal(GlobalEvents.SignalName.DroneClicked);
			}
		}
	}
}
