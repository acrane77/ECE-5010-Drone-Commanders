using Godot;
using System;

public partial class Enemy_Spawner : Node2D
{
	[Export] public PackedScene Enemy {get; set;}
	[Export] public CharacterBody2D Player {get; set;}
	
	public RandomNumberGenerator random = new RandomNumberGenerator();
	
	private void on_timer_timeout()
	{
		if (Player != null)
		{
			// Creates a new instance of the enemy on spawn timer
			CharacterBody2D new_enemy = Enemy.Instantiate<CharacterBody2D>();
			AddChild(new_enemy);
			
			// Sets the position of the new enemy
			random.Randomize();
			float angle = random.RandfRange(0, Mathf.Tau);
			Vector2 direction = Vector2.FromAngle(angle);
			new_enemy.GlobalPosition = Player.GlobalPosition + direction * 200;
		}
	}
}
