using Godot;
using System;

public partial class Spawn_Area : Area2D
{
	[Export] public PackedScene enemy {get; set;}
	[Export] public int spawn_cap = 0;
	
	public Node2D player_body = null;
	public bool spawn = false;
	public RandomNumberGenerator random = new RandomNumberGenerator();
	
	public override void _Ready()
	{
		this.BodyEntered += on_body_entered;
		this.BodyExited += on_body_exited;
	}
	
	private void on_body_entered(Node2D body)
	{
		if (body.Name == "Player_Body")
		{
			player_body = body;
			spawn = true;
		}
	}
	
	private void on_body_exited(Node2D body)
	{
		if (body.Name == "Player_Body")
		{
			player_body = null;
			spawn = false;
		}
	}
	
	private void on_timer_timeout()
	{
		if (player_body != null && spawn && GetTree().GetNodesInGroup("enemies").Count < spawn_cap)
		{
			// Creates a new instance of the enemy on spawn timer
			Enemy new_enemy = enemy.Instantiate<Enemy>();
			
			// Sets the position of the new enemy randomly
			random.Randomize();
			float angle = random.RandfRange(0, Mathf.Tau);
			Vector2 direction = Vector2.FromAngle(angle);
			new_enemy.GlobalPosition = player_body.GlobalPosition + direction * 400;
			
			// Adds the new enemy to the scene
			GetTree().Root.CallDeferred("add_child", new_enemy);
		}
	}
}
