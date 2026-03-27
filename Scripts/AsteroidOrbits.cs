using Godot;
using System;

public partial class AsteroidOrbits : Node2D
{
	[Export] public float orbit_speed = 0.0f;
	
	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
		Rotation += orbit_speed * (float)delta;
	}
}
