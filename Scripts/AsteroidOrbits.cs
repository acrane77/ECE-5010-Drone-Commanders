using Godot;
using System;
using System.Collections.Generic;

public partial class AsteroidOrbits : Node2D
{
	[Export] public float orbit_speed = 0.0f;
	[Export] public Texture2D Sprite1, Sprite2, Sprite3, Sprite4, Sprite5;
	
	public Dictionary<int, Texture2D> sprite_dict;
	
	public override void _Ready()
	{
		sprite_dict = new Dictionary<int, Texture2D>();
		
		// Add sprites to dict
		sprite_dict.Add(1, Sprite1);
		sprite_dict.Add(2, Sprite2);
		sprite_dict.Add(3, Sprite3);
		sprite_dict.Add(4, Sprite4);
		sprite_dict.Add(5, Sprite5);
	}
	
	public void AddAsteroid(Node2D obj)
	{
		int key = (int)(GD.Randi() % 5) + 1;
		if (obj is Asteroid asteroid) asteroid.Asteroid_Sprite.Texture = sprite_dict[key];
	}
	
	// Called every frame. 'delta' is the elapsed time since the previous frame.
	public override void _Process(double delta)
	{
		Rotation += orbit_speed * (float)delta;
	}
}
