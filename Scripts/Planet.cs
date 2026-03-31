using Godot;
using System;

public partial class Planet : Area2D
{	
	public int resource = 0;
	
	public override void _Ready()
	{	
		AddToGroup("planets");
		this.BodyEntered += on_body_entered;
		this.BodyExited += on_body_exited;
	}
	
	private void on_body_entered(Node2D body) 
	{
		if (body is Player player) {
			player.planet = this;
			player.mine_target = this;
		} else if (body is Drone drone) {
			drone.planet = this;
		}
	}
	
	private void on_body_exited(Node2D body) 
	{
		if (body is Player player) 
		{
			GD.Print("Player Exited\n");
			if (player.planet == this) {
				player.planet = null;
			}
			if (player.mine_target == this) {
				player.mine_target = null;
			}
		} 
		else if (body is Drone drone) 
		{
			if (drone.planet == this) drone.planet = null;
		}
	}
}
