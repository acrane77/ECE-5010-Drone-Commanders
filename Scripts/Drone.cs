using Godot;
using System;

public partial class Drone : CharacterBody2D
{
	public int health = 5;
	
	public override void _Ready()
	{
		AddToGroup("drones");
	}
	public override void _PhysicsProcess(double delta)
	{
		Vector2 velocity = Velocity;
		float Delta = (float)delta;
		
		Velocity = velocity;
		MoveAndSlide();
	}
}
