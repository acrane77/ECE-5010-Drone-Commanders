using Godot;
using System;

public partial class Planets : Area2D
{	
	[Export] public int resource = 0;
	
	public override void _Ready()
	{
		this.BodyEntered += on_body_entered;
		this.BodyExited += on_body_exited;
	}
	
	private void on_body_entered(Node2D body) 
	{
		if (body is Player player) player.mineable = resource; 
		else if (body is Drone drone) drone.mineable = resource;
	}
	
	private void on_body_exited(Node2D body) 
	{
		if (body is Player player) player.mineable = 0; 
		else if (body is Drone drone) drone.mineable = 0;
	}
}
