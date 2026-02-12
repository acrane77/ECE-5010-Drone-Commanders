using Godot;
using System;

public partial class Drone : CharacterBody2D
{
	public int max_health = 5;
	public int health = 5;
	private Timer Heal_Timer;
	
	private void _OnDroneInputEvent(Node viewport, InputEvent event, int shape_idx) {
		
	}
	
	public override void _Ready()
	{
		AddToGroup("drones");
		Heal_Timer = GetNode<Timer>("Heal_Timer");
	}
	
	public void damage(int dmg)
	{
		health -= dmg;
		if (health <= 0) QueueFree();
		Heal_Timer.Start();
	}
	
	public override void _PhysicsProcess(double delta)
	{
		// Handles health regeneration
		if (Heal_Timer.IsStopped() && health < max_health)
		{
			health += 1;
			Heal_Timer.Start();
		}
		
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		if (velocity.Length() > 200.0f)
		{
			velocity = velocity.Normalized() * 200.0f;
		}
		
		Velocity = velocity;
		MoveAndSlide();
	}
	
	public override void _InputEvent(Viewport viewport, InputEvent @event, int shapeIdx) {
		if (@event is InputEventMouseButton mouseEvent) {
			if (mouseEvent.ButtonIndex == MouseButton.Left && mouseEvent.Pressed) {
				GD.Print("Drone Clicked\n");
			}
		}
	}
}
