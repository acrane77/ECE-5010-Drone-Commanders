using Godot;
using System;

public partial class PlanetOrbits : Node2D
{
	[Export] public float orbit_speed = 0.0f;
	[Export] public float orbit_radius = 0.0f;
	[Export] public float size = 0;
	[Export] public Texture2D sprite;
	
	private Area2D planet;
	
	public override void _Ready()
	{
		planet = GetNodeOrNull<Area2D>("Planet_Area");
		if (planet != null) 
		{
			planet.GlobalPosition = new Vector2(orbit_radius, planet.GlobalPosition.Y);
			Sprite2D Planet_Sprite = planet.GetNode<Sprite2D>("Planet_Sprite");
			CollisionShape2D Planet_Collision = planet.GetNode<CollisionShape2D>("Planet_Collision");
			Planet_Sprite.Texture = sprite;
			if (Planet_Collision.Shape is CircleShape2D circle) circle.Radius = size;
		}
	}

	public override void _Process(double delta)
	{
		Rotation += orbit_speed * (float)delta;
		if (planet != null) planet.Rotation -= 0.1f *(float)delta;
	}
}
