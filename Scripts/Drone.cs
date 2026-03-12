using Godot;
using System;

public partial class Drone : MoveableBody
{
	public Planet planet;
	public Minimap minimap;
	private bool move = false;
	
	public override void _Ready()
	{
		base._Ready();
		
		AddToGroup("drones");
		
		minimap = GetTree().GetFirstNodeInGroup("minimap_camera") as Minimap;
		if (minimap != null) minimap = minimap.Add_Body(this, true) as Minimap;

		InputPickable = true;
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
		
		if (velocity.Length() > 200.0f) velocity = velocity.Normalized() * 200.0f;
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
