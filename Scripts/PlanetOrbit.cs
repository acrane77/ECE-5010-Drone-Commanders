using Godot;
using System;

public partial class PlanetOrbit : Node2D
{
	private Sprite2D planet;
	
	// Called when the node enters the scene tree for the first time.
	public override void _Ready()
	{
		planet = GetNode<Sprite2D>("Planet_Sprite");
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
		Rotation += 0.025f * (float)delta;
		planet.Rotation -= 0.1f *(float)delta;
	}
}
