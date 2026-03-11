using Godot;
using System;

public partial class PlanetOrbits : Node2D
{
	[Export] public float orbit_speed = 0.0f;
	
	private Area2D planet;
	
	public override void _Ready()
	{
		planet = GetNode<Area2D>("Planet_Area");
	}

	public override void _Process(double delta)
	{
		Rotation += orbit_speed * (float)delta;
		planet.Rotation -= 0.1f *(float)delta;
	}
}
